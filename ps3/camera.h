#pragma once
#include "fight.h"
#include <stdlib.h>
static int camera_limit(int v,int lo,int hi) {
    // Odd-width viewports or oversized fighters can cross both stops.
    if(lo>hi) return lo+(hi-lo)/2;
    return v<lo?lo:v>hi?hi:v;
}
static int ease(int v,int target,int speed) {
    int delta=target-v;
    return v+camera_limit((delta+(delta>0?4:-4))/5,-speed,speed);
}
static void follow_fighters(const Fight *g,int reset,int *scale,int *cx,int *floorY) {
    const Actor *a=g->p,*b=a+1;
    if(a->x>b->x) {const Actor *tmp=a;a=b;b=tmp;}
    int left=a->x-(a->dir<0?a->motion.front:a->motion.rear);
    int right=b->x+(b->dir>0?b->motion.front:b->motion.rear);
    int width=g->stage.width,height=g->stage.height;
    int fit=(1280000+width-1)/width,fitY=(720000+height-1)/height;
    if(fitY>fit) fit=fitY;
    int topA=a->y-a->motion.height,topB=b->y-b->motion.height;
    int top=topA<topB?topA:topB;
    // Huge sprites extend well beyond their push boxes. Fit the current
    // artwork and idle silhouette, keeping zoom steady between walk frames.
    int giant=0,bottom=0;
    for(int i=0;i<2;i++) {
        const Actor *p=g->p+i;
        if(p->motion.attack[0]!=3430) continue;
        giant=1;
        for(int j=0;j<=1;j++) {
            const Frame *f=p->frames+(j?p->index:p->first[IDLE]);
            int x=p->x+(p->dir>0?f->x:-f->x-f->w)*p->motion.sx/1000;
            int y=p->y+f->y*p->motion.sy/1000;
            if(x<left) left=x;
            if(x+f->w*p->motion.sx/1000>right) right=x+f->w*p->motion.sx/1000;
            if(y<top) top=y;
            if(y+f->h*p->motion.sy/1000>bottom) bottom=y+f->h*p->motion.sy/1000;
        }
    }
    int rise=-(a->y<b->y?a->y:b->y);
    int spread=camera_limit(b->x-a->x-160+rise/2,0,800);
    int close=camera_limit(g->stage.maxZoom+180,900,1100);
    int far=camera_limit(g->stage.minZoom,fit,close-80);
    int target=close-(close-far)*spread/800;
    int ceiling=1160000/(right-left+1);
    int vertical=(giant?536000:544000)/(1+bottom-top);
    // Panorama zoom is independent, so actor framing may go wider.
    if(giant) fit=1;
    else if(ceiling<fit) fit=ceiling;
    if(fit>vertical) fit=vertical;
    if(vertical<ceiling) ceiling=vertical;
    int z=reset?target:ease(*scale,target,22);
    z=camera_limit(z,fit,ceiling<fit?fit:ceiling);
    if(z<1) z=1;
    int half=640000/z;
    int mid=(a->x+b->x)/2;
    int focus=640+camera_limit(mid-640,g->stage.minX,g->stage.maxX);
    // Relax the stage's original pan stops as the field of view narrows.
    focus+=(mid-focus)*3/4;
    int x=reset?focus:ease(*cx,focus,18);
    x=camera_limit(x,right-half+32,left+half-32);
    *cx=giant || 2*half>width?x:camera_limit(x,640+g->stage.left+half,640+g->stage.left+width-half);
    int lift=camera_limit(rise-g->stage.threshold/2,0,720);
    int base=camera_limit(g->floor,580,628)+lift*camera_limit(g->stage.follow,350,900)/2000;
    int y=reset?base:ease(*floorY,base,12);
    y=camera_limit(y,148-top*z/1000,694);
    // Short backdrops extend behind the HUD instead of pushing a jumper under it.
    int headroom=148-top*z/1000;
    int high=-g->stage.top*z/1000;
    if(high<headroom) high=headroom;
    *floorY=camera_limit(y,720-(g->stage.top+height)*z/1000,high);
    if(giant) *floorY=camera_limit(y,148-top*z/1000,696-bottom*z/1000);
    if(g->panoHi>g->panoLo) {
        // A shallow strip of floor below the DEF anchor must not force
        // extreme panorama magnification. Move the horizon within the HUD.
        int depth=g->stage.top+g->panoHi*height/1080;
        if(depth>0) {
            int targetY=720-(int)((int64_t)depth*z/1000);
            if(targetY>*floorY) *floorY=camera_limit(targetY,*floorY,694);
        }
    }
    *scale=z;
}

// Keep the floor anchored while zooming out. Incomplete layers at the edge
// of a few source panoramas must never enter the visible rectangle.
typedef struct { int zoom,x,lo,hi; } Backdrop;
static inline Backdrop backdrop(const Fight *g,int stage,int z,int x,int y) {
    int lo=48,hi=1068;
    switch(stage) {
        case 0: lo=234; break;
        case 6: lo=112; break;
        case 1: hi=1008; break;
        case 2: hi=1044; break;
        case 13: hi=938; break;
        case 27: lo=56; break;
    }
    if(stage>=BASE_MAPS && g->panoHi>g->panoLo) {
        lo=g->panoLo;hi=g->panoHi;
    }
    int h=g->stage.height;
    int above=-g->stage.top-(lo*h+1079)/1080;
    int below=g->stage.top+hi*h/1080;
    if(above<1) above=1;
    if(below<1) below=1;
    int needTop=(y*1000+above-1)/above;
    int needBottom=((720-y)*1000+below-1)/below;
    if(z<needTop) z=needTop;
    if(z<needBottom) z=needBottom;
    int fit=(1280000+g->stage.width-1)/g->stage.width;
    if(z<fit) z=fit;
    int half=(640000+z-1)/z;
    int start=640+g->stage.left;
    return (Backdrop){z,camera_limit(x,start+half,start+g->stage.width-half),lo,hi};
}
static inline int backdrop_row(const Fight *g,Backdrop b,int groundY,int y) {
    int64_t v=(int64_t)(y-groundY)*1000000/b.zoom-(int64_t)g->stage.top*1000;
    return camera_limit((int)(v*1080/((int64_t)g->stage.height*1000)),b.lo,b.hi-1);
}
