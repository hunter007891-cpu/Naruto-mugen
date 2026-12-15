#pragma once
#include "menu.h"
enum {INTRO_TICKS=76};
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
    uint32_t portrait[240*138],name[292*14],gain[2],length[6];
    int16_t clips[6][8000];
    int cue,power,trail;
    int first[8],active[8],x,y,vy,dir,hp,state,index,age,elapsed,spent,flash,slot;
} Actor;
typedef struct {
    Actor p[2];
    struct {int floor,left,width,top,height,minZoom,maxZoom,minX,maxX,follow,threshold,tension,start[2];} stage;
    int ticks;
    int floor,life,time,paused,over,endTick,delay,clock,hitstop,second;
} Fight;
extern Fight game;
int begin_fight(Menu *m,int second);
int step_fight(Menu *m,int k1,int k2,int *held);
int photo(const char *,unsigned *,int,int);
