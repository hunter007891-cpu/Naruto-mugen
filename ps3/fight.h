#pragma once
#include "menu.h"
enum {IDLE,WALK,JUMP,GUARD,LIGHT,HEAVY,HURT,KO};
typedef struct {int16_t l,t,r,b;} Rect;
typedef struct {
    uint32_t offset;
    int16_t w,h,x,y,time,flip,na,nh;
    Rect attack[6],hurt[6];
} Frame;
typedef struct {
    uint32_t scale,count[8];
    Frame frames[288];
    uint32_t pixels[1750000];
    int first[8],active[8],x,y,vy,dir,hp,state,index,age,elapsed,spent,flash,slot;
} Actor;
typedef struct {
    Actor p[2];
    int floor,life,time,paused,over,delay,clock,hitstop,second;
} Fight;
extern Fight game;
int begin_fight(Menu *m,int second);
int step_fight(Menu *m,int k1,int k2,int *held);
int photo(const char *,unsigned *,int,int);
