#pragma once
#include "stage.h"
// Load one loose arena into the same panorama and moving foreground as the PKG.
typedef struct {int w,h,z,hi;} Local;
typedef struct {
    int g,i,anim,dx,dy,vx,vy,x,y,tileX,tileY,layer,alpha,add,subtract;
} Background;
static int raw_camera(const char *path,Local *coords) {
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    char line[512];int w=320,h=240,z=-1,hi=0,left=-160,right=160,min=1000,max=1000;
    int x1=-80,x2=80,section=0;
    while(fgets(line,sizeof line,f)) {
        char *k=clean(line);
        if(*k=='[') {section=!strcasecmp(k,"[camera]")?1:!strcasecmp(k,"[stageinfo]")?2:0;continue;}
        char *v=assignment(k);
        if(!v) continue;
        compact_line(k);
        if(!strcmp(k,"bgmusic")) {
            if(!strncasecmp(v,"sound/",6) || !strncasecmp(v,"sound\\",6))
                resolve_def(game.music,ROOT "stage.def",v);
            else resolve_def(game.music,path,v);
        }
        if(section==1) {
            if(!strcmp(k,"boundleft")) left=raw_int(v,-50000,0,left);
            if(!strcmp(k,"boundright")) right=raw_int(v,0,50000,right);
            if(!strcmp(k,"zoomout")) min=fixed_num(v,1000,1000);
            if(!strcmp(k,"zoomin")) max=fixed_num(v,1000,1000);
        }
        if(section==2) {
            if(!strcmp(k,"zoffset")) z=(int)strtod(v,NULL);
            if(!strcmp(k,"localcoord")) sscanf(v,"%5d , %5d",&w,&h);
            if(!strcmp(k,"hires")) hi=raw_int(v,0,1,0);
            if(!strcmp(k,"xscale")) hi=0;
        }
        if(!strcmp(k,"p1startx")) x1=raw_int(v,-5000,5000,x1);
        if(!strcmp(k,"p2startx")) x2=raw_int(v,-5000,5000,x2);
    }
    fclose(f);
    if(w<100 || w>8192 || h<100 || h>8192) return 0;
    if(z<0) z=h*85/100;
    if(z>h*2) return 0;
    *coords=(Local){w,h,z,hi?2:1};
    game.stage.width=2560;game.stage.left=-1280;
    game.stage.height=1440;game.stage.top=-360-z*720/h;
    game.stage.floor=bound_position(z*720/h,360,666);
    game.stage.minX=bound_position(left*1280/w,-640,0);
    game.stage.maxX=bound_position(right*1280/w,0,640);
    game.stage.minZoom=bound_position(min,500,1000);
    game.stage.maxZoom=bound_position(max,game.stage.minZoom,1500);
    game.stage.start[0]=bound_position(x1*1280/w,-600,-20);
    game.stage.start[1]=bound_position(x2*1280/w,20,600);
    return 1;
}
static int raw_bgframe(Local c,const Background *a,BgLayer *l,Foreground *fg,int *pos,
                       int g,int i,int dx,int dy,int ticks) {
    int id=sprite_id(g,i),w,h;
    if(!decode_sprite(id,&w,&h) || ticks<1 || ticks>32767 || l->count>=64) return 0;
    int width=w*1280/c.w/c.hi,height=h*720/c.h/c.hi;
    int tw=width/7+1,th=height/7+1;
    if(tw*th>FRONT_PIXELS-*pos || width<1 || height<1) return 0;
    int x=(a->x+dx-sprites.rec[id].x)*1280/c.w/c.hi;
    int y=(a->y+dy-sprites.rec[id].y)*720/c.h/c.hi-c.z*720/c.h;
    l->frames[l->count++]=(BgFrame){ticks,*pos,tw,th,width,height,x,y,
                                  a->tileX?width:0,a->tileY?height:0,a->alpha,a->add};
    l->length+=ticks;
    for(int v=0;v<th;v++) for(int u=0;u<tw;u++) {
        unsigned pixel=stage_pixel((v*h/th)*w+u*w/tw);
        fg->atlas[(*pos)++]=(pixel<<24)|(pixel>>8);
    }
    return 1;
}
// AIR field seven applies to this element only. It can override the BG
// defaults even when the sprite itself is an opaque RGB rectangle.
static Background frame_blend(Background a,const char *line) {
    for(int i=0;i<6;i++) {
        line=strchr(line,',');
        if(!line) return a;
        line++;
    }
    int source,dest;
    if(!strcmp(line,"a")) {a.add=1;a.subtract=0;a.alpha=256;}
    else if(!strcmp(line,"s")) {a.add=0;a.subtract=1;}
    else if(sscanf(line,"as%3dd%3d",&source,&dest)==2 && dest==256) {
        a.add=1;a.subtract=0;a.alpha=bound_position(source,0,256);
    }
    return a;
}
static int raw_background(const char *path,Local c,Background a,unsigned *dst,Foreground *fg,int *pos) {
    int start=*pos,g=a.g,i=a.i,keep=a.layer && fg->count<MAX_FRONT;
    BgLayer l={.dx=a.dx,.dy=a.dy,.vx=a.vx*1280/c.w/c.hi,.vy=a.vy*720/c.h/c.hi};
    if(a.anim>=0) {
        FILE *f=fopen(path,"rb");
        if(!f) return 0;
        int found=0;char line[512];int lastG=-1,lastI=-1;
        while(fgets(line,sizeof line,f)) {
            char *s=clean(line);compact_line(s);
            if(*s=='[') {
                if(found) break;
                int n;
                found=sscanf(s,"[beginaction%6d",&n)==1 && n==a.anim;
            } else if(found) {
                int u,v,x,y,t;
                if(!strcmp(s,"loopstart")) l.loop=l.count;
                if(sscanf(s,"%6d,%6d,%6d,%6d,%6d",&u,&v,&x,&y,&t)!=5) continue;
                Background frame=frame_blend(a,s);
                if(g<0) {g=u;i=v;if(!keep) {a=frame;a.x+=x;a.y+=y;}}
                if(keep && u==lastG && v==lastI && l.count && l.count<64 && t>0 && t<=32767 && !x && !y) {
                    l.frames[l.count]=l.frames[l.count-1];
                    l.frames[l.count].alpha=frame.alpha;
                    l.frames[l.count].add=frame.add;
                    l.frames[l.count++].time=t;l.length+=t;
                    continue;
                }
                lastG=u;lastI=v;
                if(!keep || !raw_bgframe(c,&frame,&l,fg,pos,u,v,x,y,t)) {keep=0;break;}
            }
        }
        fclose(f);
    } else if(keep) keep=raw_bgframe(c,&a,&l,fg,pos,g,i,0,0,1);
    if(keep && l.count && l.loop<l.count) {
        for(int k=l.loop;k<l.count;k++) l.repeat+=l.frames[k].time;
        fg->layers[fg->count++]=l;return 1;
    }
    *pos=start;
    int id=sprite_id(g,i),w,h;
    if(!decode_sprite(id,&w,&h)) return 0;
    int x0=960+(a.x-sprites.rec[id].x)*960/c.w/c.hi;
    int y0=270+(a.y-sprites.rec[id].y)*540/c.h/c.hi;
    int width=w*960/c.w/c.hi,height=h*540/c.h/c.hi;
    if(!width || !height) return 0;
    for(int y=0;y<1080;y++) {
        int row=y-y0;
        if(a.tileY) row=(row%height+height)%height;
        if(row<0 || row>=height) continue;
        for(int x=0;x<1920;x++) {
            int col=x-x0;
            if(a.tileX) col=(col%width+width)%width;
            if(col<0 || col>=width) continue;
            unsigned p=stage_pixel(row*h/height*w+col*w/width);
            int alpha=(p&255)*a.alpha/256;
            if(!alpha) continue;
            unsigned *out=dst+y*1920+x;
            if(a.subtract) {
                unsigned rgb=0;
                for(int k=0;k<=16;k+=8) {
                    int value=(int)(*out>>k&255)-(int)(p>>(k+8)&255)*alpha/255;
                    if(value>0) rgb|=(unsigned)value<<k;
                }
                *out=rgb;
                continue;
            }
            if(!a.add && alpha==255) {*out=p>>8;continue;}
            unsigned rgb=0;
            for(int k=0;k<=16;k+=8) {
                unsigned v=((p>>(8+k)&255)*alpha+(*out>>k&255)*(a.add?255:255-alpha))/255;
                rgb|=(v>255?255:v)<<k;
            }
            *out=rgb;
        }
    }
    return 1;
}
int raw_scene(const char *path,uint32_t *dst,Foreground *fg) {
    Def d;char file[384],line[512];Local c;
    if(!path || !dst || !fg || !read_def(path,&d,1) || !raw_camera(path,&c) ||
       !resolve_def(file,path,d.sprite) || !sff_open(file)) return 0;
    FILE *f=fopen(path,"rb");
    if(!f) {sff_close();return 0;}
    int found=0,n=0,pos=0;
    Background a={0};
    memset(dst,0,1920*1080*4);memset(fg,0,sizeof *fg);
    while(n<256 && fgets(line,sizeof line,f)) {
        char *k=clean(line);compact_line(k);
        if(*k=='[') {
            if(found) n+=raw_background(path,c,a,dst,fg,&pos);
            found=!strncmp(k,"[bg",3) && strncmp(k,"[bgdef",6) && strncmp(k,"[bgctrl",7);
            a=(Background){.g=-1,.anim=-1,.alpha=256,.dx=1000,.dy=1000};
            continue;
        }
        if(!found) continue;
        char *v=assignment(k);
        if(!v) continue;
        if(!strcmp(k,"spriteno")) sscanf(v,"%6d,%6d",&a.g,&a.i);
        if(!strcmp(k,"actionno")) a.anim=raw_int(v,0,999999,-1);
        if(!strcmp(k,"start")) sscanf(v,"%6d,%6d",&a.x,&a.y);
        if(!strcmp(k,"tile")) sscanf(v,"%2d,%2d",&a.tileX,&a.tileY);
        if(!strcmp(k,"layerno")) a.layer=raw_int(v,0,1,0);
        if(!strcmp(k,"alpha")) a.alpha=raw_int(v,0,256,256);
        if(!strcmp(k,"trans")) {a.add=!strncmp(v,"add",3);a.subtract=!strcmp(v,"sub");}
        if(!strcmp(k,"delta") && strchr(v,',')) {
            a.dx=fixed_num(v,1000,1000);a.dy=fixed_num(strchr(v,',')+1,1000,1000);
        }
        if(!strcmp(k,"velocity") && strchr(v,',')) {
            a.vx=fixed_num(v,1000,0);a.vy=fixed_num(strchr(v,',')+1,1000,0);
        }
    }
    if(found) n+=raw_background(path,c,a,dst,fg,&pos);
    fclose(f);sff_close();
    // Only exclude empty exterior rows of the composite. Never key out
    // black outlines, dark costumes or pixels inside the playable region.
    int lo=0,hi=1080;
    while(lo<hi) {
        int x=0;while(x<1920 && !dst[lo*1920+x]) x++;
        if(x<1920)break;
        lo++;
    }
    while(hi>lo) {
        int x=0;while(x<1920 && !dst[(hi-1)*1920+x]) x++;
        if(x<1920)break;
        hi--;
    }
    game.panoLo=lo;game.panoHi=hi;
    return hi>lo?n:0;
}
