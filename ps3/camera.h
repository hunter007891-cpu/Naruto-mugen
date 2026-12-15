#pragma once
#include "fight.h"
#include <stdlib.h>
static int camera_limit(int v,int lo,int hi) {return v<lo?lo:v>hi?hi:v;}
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
    int rise=-(a->y<b->y?a->y:b->y);
    int spread=camera_limit(b->x-a->x-160+rise/2,0,800);
    int close=camera_limit(g->stage.maxZoom+180,900,1100);
    int far=camera_limit(g->stage.minZoom,fit,close-80);
    int target=close-(close-far)*spread/800;
    int ceiling=1160000/(right-left+1);
    int vertical=544000/(1-top);
    if(fit>vertical) fit=vertical;
    if(vertical<ceiling) ceiling=vertical;
    int z=reset?target:ease(*scale,target,22);
    z=camera_limit(z,fit,ceiling<fit?fit:ceiling);
    int half=640000/z;
    int mid=(a->x+b->x)/2;
    int focus=640+camera_limit(mid-640,g->stage.minX,g->stage.maxX);
    // Relax the stage's original pan stops as the field of view narrows.
    focus+=(mid-focus)*3/4;
    int x=reset?focus:ease(*cx,focus,18);
    x=camera_limit(x,right-half+32,left+half-32);
    *cx=camera_limit(x,640+g->stage.left+half,640+g->stage.left+width-half);
    int lift=camera_limit(rise-g->stage.threshold/2,0,720);
    int base=camera_limit(g->floor,580,628)+lift*camera_limit(g->stage.follow,350,900)/2000;
    int y=reset?base:ease(*floorY,base,12);
    y=camera_limit(y,148-top*z/1000,694);
    // Short backdrops extend behind the HUD instead of pushing a jumper under it.
    int headroom=148-top*z/1000;
    int high=-g->stage.top*z/1000;
    if(high<headroom) high=headroom;
    *floorY=camera_limit(y,720-(g->stage.top+height)*z/1000,high);
    *scale=z;
}
