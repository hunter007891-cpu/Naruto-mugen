#include "stage.h"
#include "air_color.h"
static Foreground frontBg;
static int read_front(gzFile f) {
    int h[3];
    frontBg.count=0;
    if(!read_all(f,h,sizeof h) || h[0]!=0x42473131 || h[1]<1 || h[1]>MAX_FRONT ||
       h[2]<=0 || h[2]>FRONT_PIXELS) return 0;
    for(int j=0;j<h[1];j++) {
        BgLayer *p=frontBg.layers+j;
        if(!read_all(f,p,13*4) || p->count<1 || p->count>MAX_STEPS ||
           p->loop<0 || p->loop>=p->count) return 0;
        for(int k=0;k<2;k++) {
            for(int l=0;l<3;l++) if(p->curve[k][l]<-1000000 || p->curve[k][l]>1000000) return 0;
        }
        if(p->vx < -1000000 || p->vx>1000000 || p->vy < -1000000 || p->vy>1000000 ||
           p->dx < -100000 || p->dx>100000 || p->dy < -100000 || p->dy>100000) return 0;
        p->length=p->repeat=0;
        for(int i=0;i<p->count;i++) {
            BgFrame *a=p->frames+i;
            if(!read_all(f,a,sizeof *a) || a->time<1 || a->time>32767 ||
               a->offset<0 || a->offset>=h[2] || a->w<=0 || a->h<=0 || a->w>(h[2]-a->offset)/a->h ||
               a->width<=0 || a->height<=0 || a->width>65536 || a->height>65536 ||
               a->tileX<0 || a->tileY<0 || a->tileX>65536 || a->tileY>65536 ||
               a->x < -1000000 || a->x>1000000 || a->y < -1000000 || a->y>1000000 ||
               a->alpha<0 || a->alpha>256) return 0;
            p->length+=a->time;
            if(i>=p->loop) p->repeat+=a->time;
        }
    }
    if(!read_all(f,frontBg.atlas,h[2]*4)) return 0;
    frontBg.count=h[1];
    return 1;
}
static int bg_axis(int pos,int speed,int delta,int shift,const int *curve,int t,int scale,int tile,int origin) {
    int64_t v=(int64_t)pos*1000+(int64_t)t*speed-(int64_t)shift*delta;
    if(curve[0] && curve[1]>0)
        v+=(int64_t)(curve[0]*1000*sin(6.28318530718*((double)t/curve[1]+curve[2]/360.0)));
    if(tile) v%=tile*1000;
    if(v>1000000000) return 10000000;
    if(v< -1000000000) return -10000000;
    return origin+(int)(v*scale/1000000);
}
static int bg_sample(int x,int period,int size,int n) {
    if(period) {x%=period;if(x<0) x+=period;}
    if(x<0 || x>=size) return -1;
    return (int)((int64_t)x*n/size);
}
static void draw_front(int tick,int scale,int cx,int floorY,int baseY) {
    if(scale<1 || scale>10000 || tick<0) return;
    for(int n=0;n<frontBg.count;n++) {
        const BgLayer *p=frontBg.layers+n;
        int t=tick;
        if(t>=p->length) t=p->length-p->repeat+(t-p->length)%p->repeat;
        int i=0;
        while(t>=p->frames[i].time) t-=p->frames[i++].time;
        const BgFrame *a=p->frames+i;
        int alpha=a->alpha;
        if(p->interpolate) {
            int next=i+1<p->count?i+1:p->loop;
            alpha+=t*(p->frames[next].alpha-alpha)/a->time;
        }
        int x0=bg_axis(a->x,p->vx,p->dx,cx-640,p->curve[0],tick,scale,a->tileX,640);
        int y0=bg_axis(a->y,p->vy,p->dy-1000,(baseY-floorY)*1000/scale,p->curve[1],tick,scale,a->tileY,floorY);
        int tx=a->tileX*scale/1000,ty=a->tileY*scale/1000;
        int w=a->width*scale/1000,h=a->height*scale/1000;
        if(!w || !h || !alpha) continue;
        // Clip non-tiled layers before sampling. Adjacent destination rows
        // often share a source row. Compute transparent spans and alpha once
        // per source row, while blending against each distinct destination.
        int left=tx || x0<0?0:x0,right=tx || x0+w>W?W:x0+w;
        int top=ty || y0<0?0:y0,bottom=ty || y0+h>H?H:y0+h;
        if(left>=right || top>=bottom) continue;
        int col[W],end[W];
        for(int x=right-1;x>=left;x--) {
            col[x]=bg_sample(x-x0,tx,w,a->w);
            end[x]=x+1<right && col[x]==col[x+1]?end[x+1]:x+1;
        }
        for(int y=top;y<bottom;) {
            int v=bg_sample(y-y0,ty,h,a->h),next=y+1;
            while(next<bottom && bg_sample(next-y0,ty,h,a->h)==v) next++;
            if(v>=0) {
                const Pixel *row=frontBg.atlas+a->offset+v*a->w;
                for(int x=left;x<right;x=end[x]) {
                    if(col[x]<0) continue;
                    Pixel src=row[col[x]];
                    unsigned weight=((src>>24)*alpha)>>8;
                    if(!weight) continue;
                    if(a->add) {
                        // Scale once per run, then saturate all RGB lanes in parallel.
                        unsigned rgb=((((src&0xff00ff)*weight)>>8)&0xff00ff) |
                                     ((((src&0x00ff00)*weight)>>8)&0x00ff00);
                        if(!rgb) continue;
                        for(int j=y;j<next;j++) for(int k=x;k<end[x];k++)
                            screen[j][k]=air_add_rgb(screen[j][k],rgb);
                    } else {
                        for(int j=y;j<next;j++) for(int k=x;k<end[x];k++)
                            screen[j][k]=blend(screen[j][k],src,weight);
                    }
                }
            }
            y=next;
        }
    }
}
