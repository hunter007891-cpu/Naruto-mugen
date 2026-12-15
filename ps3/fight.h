#pragma once
#include "menu.h"
enum {INTRO_TICKS=76, TIMER_TICKS=9};
enum {IDLE,WALK,JUMP,GUARD,LIGHT,HEAVY,HURT,KO,EXTRA1,EXTRA2,SPECIAL,SUPER,ACTIONS};
static inline int move_index(int state) {
    if(state==LIGHT || state==HEAVY) return state-LIGHT;
    return state>=EXTRA1 && state<ACTIONS?state-EXTRA1+2:-1;
}
typedef struct {int16_t l,t,r,b;} Rect;
typedef struct {
    uint32_t offset;
    int16_t w,h,x,y,time,flip,na,nh;
    Rect attack[16],hurt[16];
} Frame;
typedef struct {
    uint32_t scale,count[ACTIONS];
    Frame frames[36*ACTIONS];
    uint32_t pixels[2000000];
    uint32_t portrait[240*138],name[292*14],gain[6],length[18];
    int16_t clips[18][8000];
    struct { int sx,sy,forward,back,jump,gravity,front,rear,airFront,airRear,height; struct {int damage,chip,pause,stun;} hit[6]; int attack[6],friction; struct {int ground,guard,speed,priority;} impact[6]; struct {int airX,airY,launch,anchor,shake;} reaction[6]; int edge[4],cost[2],charge,mask[6]; } motion;
    int fighter,fxAge,fxMove,fxDir,fxX,fxY,fxTargetX,fxTargetY;
    int tactic,hold,cooldown;
    int shift,steps,vx,cue,power,trail,subX,subY,stun,combo,comboTicks;
    int buffered,blocked,first[ACTIONS],active[ACTIONS],x,y,vy,dir,hp,state,index,age,elapsed,spent,flash,slot;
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
