#pragma once
#include "menu.h"
enum {INTRO_TICKS=76, TIMER_TICKS=9};
enum {IDLE,WALK,JUMP,GUARD,LIGHT,HEAVY,HURT,KO};
typedef struct {int16_t l,t,r,b;} Rect;
typedef struct {
    uint32_t offset;
    int16_t w,h,x,y,time,flip,na,nh;
    Rect attack[16],hurt[16];
} Frame;
typedef struct {
    uint32_t scale,count[8];
    Frame frames[288];
    uint32_t pixels[2000000];
    uint32_t portrait[240*138],name[292*14],gain[2],length[6];
    int16_t clips[6][8000];
    struct { int sx,sy,forward,back,jump,gravity,front,rear,airFront,airRear,height; struct {int damage,chip,pause,stun;} hit[2]; int attack[2],friction; struct {int ground,guard,speed,priority;} impact[2]; struct {int airX,airY,launch,anchor,shake;} reaction[2]; } motion;
    int shift,steps,vx,cue,power,trail,subX,subY,stun,combo,comboTicks;
    int first[8],active[8],x,y,vy,dir,hp,state,index,age,elapsed,spent,flash,slot;
} Actor;
typedef struct {
    Actor p[2];
    struct {int floor,left,width,top,height,minZoom,maxZoom,minX,maxX,follow,threshold,tension,start[2];} stage;
    int ticks,pending[2],fraction;
    int floor,life,time,paused,over,endTick,delay,clock,shake,hitstop,second;
} Fight;
extern Fight game;
int begin_fight(Menu *m,int second);
int step_fight(Menu *m,int k1,int k2,int *held);
int timed_fight(Menu *,int,int,int *,unsigned);
int photo(const char *,unsigned *,int,int);
