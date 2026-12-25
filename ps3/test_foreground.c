// Compare the optimized renderer against the scalar sampling equation.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <math.h>
#include <zlib.h>
enum {W=1280,H=720};
typedef uint32_t Pixel;
static Pixel screen[H][W],reference[H][W];
static int read_all(gzFile f,void *p,size_t n) {return gzread(f,p,n)==(int)n;}
static Pixel blend(Pixel x,Pixel y,unsigned a) {
    return (x*(256-a)+y*a)&0xffffff; // deterministic, sensitive to every write and weight
}
static Pixel additive(Pixel dst,Pixel src,unsigned a) {
    unsigned rgb=0;
    for(int i=0;i<=16;i+=8) {
        unsigned c=((dst>>i)&255)+((((src>>i)&255)*a)>>8);
        rgb|=(c>255?255:c)<<i;
    }
    return rgb;
}
#include "foreground.h"
int main(void) {
    (void)read_front;
    BgLayer *layer=frontBg.layers;
    layer->count=layer->length=layer->repeat=frontBg.count=1;
    layer->dx=layer->dy=1000;
    unsigned seed=5;
    for(int j=0;j<FRONT_PIXELS;j++) {
        seed=1664525*seed+1013904223;
        frontBg.atlas[j]=j%3?seed:0;
    }
    for(int test=0;test<48;test++) {
        int scale=450+(test*263)%1200;
        int w=400+test*45,h=100+test*27;
        int x=-1800+test*51,y=-800+test*21;
        BgFrame *f=layer->frames;
        *f=(BgFrame){1,0,127,61,w,h,x,y,test&1?w+70:0,test&2?h+20:0,64+test*4,test&4};
        draw_front(0,scale,640,500,500);
        int x0=bg_axis(x,0,1000,0,layer->curve[0],0,scale,f->tileX,640);
        int y0=bg_axis(y,0,0,0,layer->curve[1],0,scale,f->tileY,500);
        for(int j=0;j<H;j++) {
            int v=bg_sample(j-y0,f->tileY*scale/1000,h*scale/1000,f->h);
            if(v<0) continue;
            for(int i=0;i<W;i++) {
                int u=bg_sample(i-x0,f->tileX*scale/1000,w*scale/1000,f->w);
                if(u<0) continue;
                Pixel src=frontBg.atlas[v*f->w+u],dst=reference[j][i];
                unsigned a=((src>>24)*f->alpha)>>8;
                if(a) reference[j][i]=f->add?additive(dst,src,a):blend(dst,src,a);
            }
        }
        assert(!memcmp(screen,reference,sizeof screen));
    }
    puts("48 foreground comparisons at 1280x720, clipped, tiled and additive OK");
}
