#pragma once
#include <stdint.h>
typedef struct {int off,w,h,x,y,time,add,flip;} EffectFrame;
typedef struct {int start,count;EffectFrame frame[24];} Track;
typedef struct {
    int state,helper,cost,spawn,x,y,vx,vy,damage,chip,push,lift,stun,pause,freeze,n,duration,reserved;
    int box[16][4];
    Track tracks[17];
    int bytes;
} CastData;
typedef struct {
    int casting,age,dir,x,y,active,burst,bx,by,hits,wait;
} Flight;
_Static_assert(sizeof(CastData)==13524,"cast file format");
