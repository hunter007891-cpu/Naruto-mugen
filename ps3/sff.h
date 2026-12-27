#pragma once
// Small read-only SFF reader. Scratch storage is shared only during loading.
// Decoded frames are copied into the requesting fighter's atlas.
#include <stdint.h>
#include <zlib.h>
#include "def.h"
typedef unsigned char U8;
static unsigned le16(const U8 *p) {return p[0]+256u*p[1];}
static unsigned le32(const U8 *p) {return le16(p)+(le16(p+2)<<16);}
static unsigned network32(const U8 *p) {return (unsigned)p[0]<<24|p[1]<<16|p[2]<<8|p[3];}
static int get_at(FILE *f,uint64_t offset,void *buf,size_t n) {
    return f && offset<0x7fffffff && !fseek(f,(long)offset,SEEK_SET) && fread(buf,1,n,f)==n;
}
enum { SFF_MAX=8192, IMAGE_MAX=1048576 };
typedef struct {unsigned g,i,off,len,pal,fmt,link;int x,y,w,h;} SpriteRec;
static struct {
    FILE *file;
    unsigned count,version,palette,countPal,data,alpha;
    SpriteRec rec[SFF_MAX];
} sprites;
static U8 packed[5*1048576],plane[10*1048576];
static uint32_t rgba[IMAGE_MAX],bigColors[256];
static int bigIndexed;
// SFF1 PCX can exceed both the compressed and RGBA scratch buffers.
// Keep indices in plane followed by the unused tail of packed. Reserve
// the first 64 KiB of packed for streaming input, including split RLE pairs.
enum { PCX_CHUNK=65536 };
static unsigned stage_pixel(int i) {
    if(!bigIndexed) return rgba[i];
    unsigned ix=(unsigned)i;
    return bigColors[ix<sizeof plane?plane[ix]:packed[PCX_CHUNK+(ix-sizeof plane)]];
}
static int decode_pcx(SpriteRec s,int *w,int *h) {
    if(s.len<128 || !s.pal || !get_at(sprites.file,s.off,packed,128) ||
       packed[0]!=10 || packed[2]>1 || packed[3]!=8 || packed[65]!=1) return 0;
    *w=(int)le16(packed+8)-le16(packed+4)+1;
    *h=(int)le16(packed+10)-le16(packed+6)+1;
    int pitch=le16(packed+66),rle=packed[2];
    if(*w<1 || *h<1 || *w>pitch || pitch>8192 || *h>4096 ||
       (unsigned)(*w * *h)>sizeof plane+sizeof packed-PCX_CHUNK) return 0;
    unsigned left=s.len-128;
    // An embedded palette is not part of the pixel stream.
    if(s.pal==s.off+s.len-768 && left>=769) left-=769;
    if(left>(unsigned)(2*pitch*(*h))) left=2*pitch*(*h);
    unsigned pos=0,n=0,out=0;
    int run=0,col=0,row=0;
    while(row<*h) {
        if(pos==n) {
            n=left>PCX_CHUNK?PCX_CHUNK:left;
            if(!n || fread(packed,1,n,sprites.file)!=n) return 0;
            left-=n;pos=0;
        }
        unsigned v=packed[pos++];
        if(!run && rle && v>=192) {
            run=v&63;
            if(!run) return 0;
            continue;
        }
        if(!run) run=1;
        while(run) {
            if(row==*h) return 0;
            int take=run<pitch-col?run:pitch-col;
            int emit=col>=*w?0:take<*w-col?take:*w-col;
            if(emit) {
                unsigned first=out<sizeof plane?sizeof plane-out:0;
                if(first>(unsigned)emit) first=emit;
                if(first) memset(plane+out,v,first);
                if(first<(unsigned)emit)
                    memset(packed+PCX_CHUNK+(out+first-sizeof plane),v,emit-first);
                out+=emit;
            }
            run-=take;col+=take;
            if(col==pitch) {col=0;row++;}
        }
    }
    return out==(unsigned)(*w * *h);
}
static void sff_close(void) {
    if(sprites.file) fclose(sprites.file);
    sprites.file=NULL;
}
static int sff_index(FILE *f) {
    U8 h[80],r[32];
    if(!get_at(f,0,h,sizeof h) || memcmp(h,"ElecbyteSpr\0",12)) return 0;
    int v=sprites.version=h[15];
    if(v!=1 && v!=2) return 0;
    // SFF 2.01 stores per-entry alpha. Earlier palettes use a reserved byte.
    sprites.alpha=v==2 && (h[14] || h[13]);
    unsigned table=le32(h+(v==1?24:36)),palette=0;
    sprites.count=le32(h+(v==1?20:40));
    if(!sprites.count || sprites.count>SFF_MAX) return 0;
    sprites.palette=le32(h+44);sprites.countPal=le32(h+48);sprites.data=le32(h+52);
    for(unsigned j=0;j<sprites.count;j++) {
        SpriteRec *s=sprites.rec+j;
        if(v==1) {
            if(!get_at(f,table,r,32)) return 0;
            *s=(SpriteRec){le16(r+12),le16(r+14),table+32,le32(r+4),0,0,le16(r+16),
                           (int16_t)le16(r+8),(int16_t)le16(r+10),0,0};
            if(!r[18] && s->len>=769 && s->len<0x7fffffff) palette=s->off+s->len-768;
            s->pal=palette;table=le32(r);
            if(!table) {sprites.count=j+1;break;}
        } else {
            if(!get_at(f,(uint64_t)table+28*j,r,28)) return 0;
            unsigned data=le32(h+((r[26]&1)?60:52));
            if(data>0x7fffffff || le32(r+16)>0x7fffffff) return 0;
            *s=(SpriteRec){le16(r),le16(r+2),data+le32(r+16),le32(r+20),le16(r+24),r[14],
                           le16(r+12),(int16_t)le16(r+8),(int16_t)le16(r+10),le16(r+4),le16(r+6)};
        }
    }
    return 1;
}
static unsigned char act[768];
static int has_act;
static int sff_open(const char *file) {
    sff_close();
    has_act=0;
    sprites.file=fopen(file,"rb");
    if(sff_index(sprites.file)) return 1;
    sff_close();return 0;
}
static void load_act(const char *path,const Def *d) {
    char file[384];
    if(sprites.version!=1 || !resolve_def(file,path,d->pal)) return;
    FILE *f=fopen(file,"rb");
    if(!f) return;
    unsigned char rgb[768];
    if(fread(rgb,1,768,f)==768) {
        for(int i=0;i<256;i++) memcpy(act+3*i,rgb+3*(255-i),3);
        has_act=1;
    }
    fclose(f);
}
static int sprite_id(unsigned g,unsigned i) {
    // Match assets.SFF on duplicate keys. This changes only named lookup,
    // not numeric links, which always refer to their original table rows.
    for(unsigned n=0;n<sprites.count;n++) {
        unsigned j=sprites.version==2?sprites.count-1-n:n;
        if(sprites.rec[j].g==g && sprites.rec[j].i==i) return (int)j;
    }
    return -1;
}
static int decode_lz5(const U8 *p,const U8 *end,int count) {
    int n=0,bits=0,acc=0;
    while(n<count && p<end) {
        int flags=*p++;
        for(int b=1;b<=128 && n<count;b*=2) {
            if(p==end) return 0;
            int token=*p++,len;
            if(flags&b) {
                int dist;
                if(token&63) {
                    len=(token&63)+1;acc=acc*4+(token>>6);bits+=2;
                    if(bits==8) {dist=acc+1;acc=bits=0;}
                    else {if(p==end) return 0;dist=(*p++)+1;}
                } else {
                    if(end-p<2) return 0;
                    dist=token*4+(*p++)+1;len=(*p++)+3;
                }
                if(dist>n || len>count-n) return 0;
                while(len--) {plane[n]=plane[n-dist];n++;}
            } else {
                len=token>>5;
                if(!len) {if(p==end) return 0;len=8+*p++;}
                if(len>count-n) return 0;
                memset(plane+n,token&31,len);n+=len;
            }
        }
    }
    return n==count;
}
// PNG8 stores SFF palette indices. Do not substitute the PNG palette.
static int decode_png(U8 *p,U8 *end,int w,int h) {
    if(end-p<33 || memcmp(p,"\211PNG\r\n\032\n",8) || network32(p+16)!=(unsigned)w ||
       network32(p+20)!=(unsigned)h || p[26] || p[27] || p[28]) return 0;
    int bits=p[24];
    if(bits!=8 && (p[25]!=3 || (bits!=1 && bits!=2 && bits!=4))) return 0;
    int step=p[25]==6?4:p[25]==2?3:p[25]==3 || !p[25]?1:0;
    if(!step) return 0;
    unsigned size=0;p+=8;
    while(end-p>=12) {
        unsigned n=network32(p);
        if(n>(unsigned)(end-p)-12) return 0;
        if(!memcmp(p+4,"IDAT",4)) {memmove(packed+size,p+8,n);size+=n;}
        p+=n+12;
    }
    int stride=(w*step*bits+7)/8;
    uLongf total=(stride+1)*h;
    if(total>sizeof plane || uncompress(plane,&total,packed,size)!=Z_OK || total!=(unsigned)(stride+1)*h) return 0;
    for(int j=0;j<h;j++) {
        int f=plane[j*(stride+1)];
        if(f>4) return 0;
        for(int i=0;i<stride;i++) {
            int k=j*stride+i;
            int a=i>=step?plane[k-step]:0,b=j?plane[k-stride]:0,c=j && i>=step?plane[k-stride-step]:0;
            int pa=abs(b-c),pb=abs(a-c),pc=abs(a+b-2*c);
            int pred=f==0?0:f==1?a:f==2?b:f==3?(a+b)/2:pa<=pb && pa<=pc?a:pb<=pc?b:c;
            plane[k]=plane[k+j+1]+pred;
        }
    }
    // PNG filters operate on packed bytes. Expand backwards only after
    // unfiltering, skipping each row's unused low bits. No second image.
    if(bits<8) {
        unsigned mask=(1u<<bits)-1;
        for(int y=h-1;y>=0;y--) for(int x=w-1;x>=0;x--) {
            unsigned bit=x*bits;
            plane[y*w+x]=(plane[y*stride+bit/8]>>(8-bits-bit%8))&mask;
        }
    }
    return step;
}
static int decode_sprite(int index,int *w,int *h) {
    if((unsigned)index>=sprites.count) return 0;
    bigIndexed=0;
    SpriteRec s=sprites.rec[index];
    for(int j=0;j<32 && !s.len && s.link<sprites.count;j++) s=sprites.rec[s.link];
    // SFF2 links inherit storage, never the source record's palette.
    // V1 shared PCX palettes still follow their source.
    if(sprites.version==2) s.pal=sprites.rec[index].pal;
    if(!s.len || s.off>0x7fffffff || s.len>0x7fffffff-s.off) return 0;
    U8 colors[1024]={0};
    int step=1;
    if(sprites.version==1) {
        if(!decode_pcx(s,w,h)) return 0;
        if(has_act && sprites.count && s.pal==sprites.rec[0].pal) memcpy(colors,act,768);
        else if(!get_at(sprites.file,s.pal,colors,768)) return 0;
    } else {
        if(s.len>sizeof packed || !get_at(sprites.file,s.off,packed,s.len)) return 0;
        U8 *end=packed+s.len;
        *w=s.w;*h=s.h;
        if(s.w<1 || s.h<1 || s.w>8192 || s.h>4096 || s.w*s.h>10*1048576) return 0;
        int count=s.w*s.h;
        if(s.fmt==0 && s.len==(unsigned)count) memcpy(plane,packed,count);
        else if(s.len<=4) return 0;
        else if(s.fmt==4) {if(!decode_lz5(packed+4,end,count)) return 0;}
        else if(s.fmt==2) {
            U8 *p=packed+4;
            for(int n=0;n<count;) {
                if(p==end) return 0;
                int v=*p++,len=1;
                if((v&192)==64) {if(p==end) return 0;len=v&63;v=*p++;}
                if(!len || len>count-n) return 0;
                memset(plane+n,v,len);n+=len;
            }
        } else if(s.fmt>=10 && s.fmt<=12) {
            if(!(step=decode_png(packed+4,end,s.w,s.h))) return 0;
        } else return 0;
        if(step==1) {
            U8 r[16];unsigned size=0;
            for(int j=0;j<32 && s.pal<sprites.countPal;j++) {
                if(!get_at(sprites.file,(uint64_t)sprites.palette+16*s.pal,r,16)) return 0;
                size=le32(r+12);
                if(size) break;
                s.pal=le16(r+6);
            }
            if(!size || size>1024 || (size&3) || !get_at(sprites.file,(uint64_t)sprites.data+le32(r+8),colors,size)) return 0;
        }
    }
    int alpha=0;
    if(step==1 && sprites.alpha) {
        // Some exporters leave the entire reserved channel zeroed.
        for(int j=0;j<256;j++) if(colors[4*j+3]) {alpha=1;break;}
    }
    if(*w * *h>IMAGE_MAX) {
        if(step!=1) return 0;
        for(int j=0;j<256;j++) {
            const U8 *rgb=colors+(sprites.version==1?3:4)*j;
            uint32_t c=(unsigned)rgb[0]<<24|rgb[1]<<16|rgb[2]<<8|(alpha?rgb[3]:255);
            bigColors[j]=alpha?((c&255)?c:0):(j?c|255:0);
        }
        bigIndexed=1;return 1;
    }
    for(int j=0;j<*w * *h;j++) {
        U8 *p=step==1?colors+plane[j]*(sprites.version==1?3:4):plane+step*j;
        unsigned opacity=step==4 || alpha?p[3]:step==1 && !plane[j]?0:255;
        rgba[j]=opacity?((unsigned)p[0]<<24|p[1]<<16|p[2]<<8|opacity):0;
    }
    return 1;
}
