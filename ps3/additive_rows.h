#pragma once
#include "air_color.h"
#include <stdint.h>
#include <string.h>

// Expand one texture row and classify aligned four-pixel runs just once,
// even when the camera or AngleDraw stretches it over many screen rows.
// Negative run lengths skip empty spans. Zero selects exact edge coverage.
static inline void additive_rows(uint32_t (*dst)[W],const unsigned char *pixels,
        int pitch,int height,int top,int h,int x0,int x1,const int *map,unsigned gain) {
    uint32_t rgb[W] __attribute__((aligned(16)));
    int16_t run[W/4];
    int prev=-1,lo=x0,hi=x1;
    for(int y=top<0?0:top;y<H && y<top+h;y++) {
        int v=(y-top)*height/h;
        if(v!=prev) {
            const unsigned char *row=pixels+v*pitch*4;
            int last=-1;
            unsigned pixel=0;
            for(int x=x0;x<x1;x++) {
                if(last!=map[x]) {
                    last=map[x];
                    pixel=air_source(row+4*last,gain);
                }
                rgb[x]=pixel;
            }
            lo=x0;hi=x1;
            while(lo<hi && !(rgb[lo]&0xffffffu)) lo++;
            while(hi>lo && !(rgb[hi-1]&0xffffffu)) hi--;
            int next=0;
            for(int x=(hi&~3)-4;x>=lo;x-=4) {
                unsigned group=rgb[x]|rgb[x+1]|rgb[x+2]|rgb[x+3];
                if(!(group&0xffffffu)) next=next<0?next-4:-4;
                else if(!(group>>24)) next=next>0?next+4:4;
                else next=0;
                run[x/4]=next;
            }
            prev=v;
        }
        for(int x=lo;x<hi;) {
            if(!(x&3) && x+4<=hi) {
                int n=run[x/4];
                if(n<0) {x-=n;continue;}
                if(n>0) {
                    int end=x+n;
#ifdef __ALTIVEC__
                    typedef unsigned char Bytes __attribute__((vector_size(16),may_alias));
                    for(;x<end;x+=4) {
                        Bytes a,b;
                        memcpy(&a,dst[y]+x,16);
                        memcpy(&b,rgb+x,16);
                        a=__builtin_altivec_vaddubs(a,b);
                        memcpy(dst[y]+x,&a,16);
                    }
#else
                    for(;x<end;x++) dst[y][x]=air_add_rgb(dst[y][x],rgb[x]);
#endif
                    continue;
                }
            }
            unsigned src=rgb[x];
            if(src>>24) dst[y][x]=air_add_coverage(dst[y][x],src&0xffffffu,255-(src>>24));
            else if(src) dst[y][x]=air_add_rgb(dst[y][x],src);
            x++;
        }
    }
}
