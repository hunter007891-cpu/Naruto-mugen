#pragma once
// BG11 follows the old background deltas. One bounded atlas for the current stage.
enum { MAX_FRONT=8,MAX_STEPS=64,FRONT_PIXELS=524288 };
typedef struct {int time,offset,w,h,width,height,x,y,tileX,tileY,alpha,add;} BgFrame;
typedef struct {
    int count,loop,vx,vy,dx,dy,curve[2][3],interpolate;
    BgFrame frames[MAX_STEPS];
    int length,repeat;
} BgLayer;
typedef struct {int count;BgLayer layers[MAX_FRONT];uint32_t atlas[FRONT_PIXELS];} Foreground;
int raw_scene(const char *,uint32_t *,Foreground *);
