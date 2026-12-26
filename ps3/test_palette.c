#include "sff.h"
#include <assert.h>
int main(void) {
    // Synthetic SFF 2.01, indexed raw pixels. Entry 246 is transparent.
    U8 bytes[128+1024+4]={0};
    memcpy(bytes,"ElecbyteSpr",11);
    bytes[15]=2;bytes[13]=1;
    bytes[36]=80;bytes[40]=1;bytes[44]=108;bytes[48]=1;bytes[52]=128;
    bytes[84]=4;bytes[86]=1;bytes[95]=8;
    bytes[97]=4;bytes[100]=4;bytes[121]=4;
    bytes[128+4]=255;bytes[128+7]=255;
    bytes[128+9]=255;bytes[128+11]=100;
    bytes[128+246*4+1]=64;bytes[128+246*4+2]=128;
    bytes[1152]=246;bytes[1153]=1;bytes[1154]=2;bytes[1155]=0;
    for(int iteration=0;iteration<3;iteration++) {
        if(iteration==1) bytes[13]=0;
        if(iteration==2) {bytes[13]=1;bytes[135]=bytes[139]=0;}
        FILE *fp=tmpfile();
        assert(fp && fwrite(bytes,1,sizeof bytes,fp)==sizeof bytes);
        assert(sff_index(fp));
        sprites.file=fp;
        int w,h;
        assert(decode_sprite(0,&w,&h) && w==4 && h==1);
        assert(rgba[0]==(iteration?0x004080ffu:0));
        assert(rgba[1]==0xff0000ffu && rgba[2]==(iteration?0x00ff00ffu:0x00ff0064u) && !rgba[3]);
        sff_close();
    }
    // Two hops, one shared bitmap, two palettes. The same index is
    // red on the base frame and green on the linked frame.
    {
        U8 file[64]={0};
        file[0]=1;
        file[16+8]=48;file[16+12]=8;
        file[32+8]=56;file[32+12]=8;
        file[52]=file[55]=255;
        file[61]=file[63]=255;
        FILE *fp=tmpfile();assert(fp && fwrite(file,1,sizeof file,fp)==sizeof file);
        sprites.file=fp;sprites.count=3;sprites.version=2;sprites.palette=16;
        sprites.countPal=2;sprites.data=0;sprites.alpha=1;
        sprites.rec[0]=(SpriteRec){.len=1,.w=1,.h=1};
        sprites.rec[1]=(SpriteRec){.link=0};
        sprites.rec[2]=(SpriteRec){.link=1,.pal=1};
        int w,h;
        assert(decode_sprite(2,&w,&h) && rgba[0]==0x00ff00ffu);
        assert(decode_sprite(0,&w,&h) && rgba[0]==0xff0000ffu);
        sprites.rec[2].pal=2;assert(!decode_sprite(2,&w,&h));
        sprites.rec[2].link=2;assert(!decode_sprite(2,&w,&h));
        sff_close();
        puts("SFF2 linked palette, two hops, cycle and index checks OK");
    }
    // A 4096 x 2700 SFF1 image crosses both the 64 KiB input boundary
    // and the 10 MiB index buffer. The first split leaves an RLE marker
    // at the very end of a block. A truncated pair must fail closed.
    FILE *fp=tmpfile();assert(fp);
    unsigned char header[128]={10,5,1,8};
    header[8]=255;header[9]=15;header[10]=139;header[11]=10;
    header[65]=1;header[67]=16;
    assert(fwrite(header,1,128,fp)==128);
    for(int i=0;i<65535;i++) fputc(1,fp);
    for(int n=4096*2700-65535;n>0;n-=63) {fputc(192+(n<63?n:63),fp);fputc(2,fp);}
    long len=ftell(fp);
    unsigned char pal[768]={0,0,0,0,33,0,44,0,0};
    fputc(12,fp);assert(fwrite(pal,1,sizeof pal,fp)==sizeof pal);
    sprites.file=fp;sprites.version=1;sprites.count=1;sprites.alpha=0;
    SpriteRec *r=sprites.rec;
    *r=(SpriteRec){.len=len+769,.pal=len+1};
    int w,h;assert(decode_sprite(0,&w,&h) && w==4096 && h==2700);
    assert(stage_pixel(65534)==0x002100ff && stage_pixel(65535)==0x2c0000ff);
    assert(stage_pixel(w*h-1)==0x2c0000ff && stage_pixel(sizeof plane)==0x2c0000ff);
    r->len=128+65536;assert(!decode_sprite(0,&w,&h));
    sff_close();
    puts("Streaming SFF1 PCX input, index spill and truncated pair OK");
    puts("SFF 2.01 transparent index 246, partial alpha and legacy reserved byte OK");
}
