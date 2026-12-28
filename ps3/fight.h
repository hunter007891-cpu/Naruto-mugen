#pragma once
#include <stddef.h>
#include "tech.h"
#include "mugen_cmd.h"
#include "casts.h"
#include "menu.h"
static const int barrage_hit[4]={22,45,70,96};
enum {INTRO_TICKS=196, TIMER_TICKS=60};
enum {ROUND_KO,ROUND_DOUBLE,ROUND_TIME};
enum {IDLE,WALK,JUMP,GUARD,LIGHT,HEAVY,HURT,KO,EXTRA1,EXTRA2,SPECIAL,SUPER,B1,B2,C1,C2,AIR1,AIR2,AIR3,ACTIONS};
static inline int next_form(int fighter) {
    switch(fighter) {
        case 0: case 2: case 11: case 13: case 29: case 47: return fighter+1;
        case 53: return 55;
        case 90: return 134;
        default: return -1;
    }
}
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
enum {DUCK_IN,DUCK,DUCK_OUT,TAKEOFF,LEAP,LEAP_F,LEAP_B,FALL,LAND,RUN,FOCUS,RELEASE,STEP,AIR_RUN,DASH_FX,REST,STEP_BACK,AIR_BACK,BACK_FX,BACK_FX_END,WALK_BACK,RECOVER_LOW,RECOVER_AIR,RECOVER_LOW_FX,RECOVER_AIR_FX,POSES};
typedef struct {
    int first[POSES],count[POSES],loop[POSES],length[POSES];
    int recoverMask,recoverConst,launches;
    unsigned short launch[32][2];
    int jumpFwd,jumpBack,walkBody;
    Frame frames[32*POSES];
    uint32_t pixels[375000];
} PoseSet;
typedef struct {
    uint32_t scale,count[ACTIONS];
    Frame frames[36*ACTIONS];
    uint32_t pixels[5000000];
    uint32_t portrait[240*138],name[292*14],gain[13],length[39];
    int16_t clips[39][8000];
    struct { int sx,sy,forward,back,jump,gravity,front,rear,airFront,airRear,height; struct {int damage,chip,pause,stun;} hit[13]; int attack[13],friction; struct {int ground,guard,speed,priority;} impact[13]; struct {int airX,airY,launch,anchor,shake;} reaction[13]; int edge[4],cost[2],charge,mask[13]; struct {int link[3],warp,dx,dy,turn,velocity,vx,vy;} script[13]; int extraPause[13]; } motion;
    unsigned char rules[128][16];
    int recipe[2],introSamples; int16_t introPCM[96000];
    int fighter,fxAge,fxMove,fxDir,fxX,fxY,fxTargetX,fxTargetY;
    Tint tint;
    Rebound rebound;
    int reboundAge;
    int dash,tap,tapTime,charging,event,guards,guardTime,cancel,launchWait,helperX,barrage,inputTime,forward,turn,depth,shortDash,summon;
    struct {int x,dir,index,time,attacking,done,y,leap;} clone[3];
    int recoverState,recoverAfter,recoverButtons;
    int fallLock,fallDamage,landedDamage;
    int warpLock,freeze,tactic,hold,cooldown;
    int shift,steps,vx,cue,power,trail,subX,subY,stun,scriptedHit,combo,comboTicks;
    int bufferTime,warped,buffered,blocked,first[ACTIONS],active[ACTIONS],x,y,vy,dir,hp,state,index,age,elapsed,spent,flash,slot;
    CastData cast;
    Flight shot;
    uint32_t atlas[900000];
    int artCount[10],artFirst[10];
    Frame art[240];
    uint32_t artPixels[375000];
    unsigned eventLength[7],introShake;
    unsigned char samples[7][18000];
    Book book;
    CommandSet cmd;
    char titles[24][48];
    PoseSet poses;
    struct Retreat {
        int mode,window,first,second,groundX,burstX,soundAt,samples,face,bind,sx,sy;
        struct {int at,x,y,airX;} fx[2];
        int groundOnly,voices;
        int tick,air,dir,vx,voice,remaining,lastDir,fxAge[2],fxX[2],fxY[2],fxDir[2];
        int16_t pcm[32000];
    } back;
    int dashFX,dashX,dashY,dashDir;
    int pose,poseTime,axis,takeoff,airDash,crouch,form,jumpTravel;
    // Local AIR prefix lengths. Never part of the serialized body header.
    unsigned char loopStart[ACTIONS];

} Actor;
typedef struct {
    Actor p[2];
    int autoSide[2];
    char music[384];
    struct {int floor,left,width,top,height,minZoom,maxZoom,minX,maxX,follow,threshold,tension,start[2];} stage;
    int panoLo,panoHi;
    int wins[2],finished,ticks,pending[2],fraction;
    int pauseOwner,pauseRow,guide,guidePage,guideSide,result,introLength;
    int floor,life,time,paused,over,endTick,delay,clock,shake,hitstop,second;
} Fight;
extern Fight game;
int begin_fight(Menu *m,int second);
int start_match(Menu *,int,int (*)(const Menu *));
int step_fight(Menu *m,int k1,int k2,int *held);
int timed_fight(Menu *,int,int,int *,unsigned);
int winner_strip(const char *,int,unsigned *,char [4][3][74]);
int photo(const char *,unsigned *,int,int);
static inline int art_index(const Actor *p,int track,int t) {
    int i=p->artFirst[track],n=p->artCount[track];
    for(int j=0;j<n;j++) {
        t-=p->art[i+j].time;
        if(t<0) return i+j;
    }
    return -1;
}

static inline Frame *pose_frame(PoseSet *s,int k,int t) {
    if((unsigned)k>=POSES || t<0) return NULL;
    int len=s->length[k];
    if(len<=0) return NULL;
    Frame *f=s->frames+s->first[k];
    if(t>=len) {
        int loop=0;
        for(int i=0;i<s->loop[k];i++) loop+=f[i].time;
        t=loop+(t-loop)%(len-loop);
    }
    for(int i=0;i<s->count[k];i++) if((t-=f[i].time)<0) return f+i;
    return NULL;
}

// Only the body supplies Clsn2. Bound FX have an independent timeline.
static inline Frame *stance(Actor *a) {
    if(a->state>JUMP || a->book.current || a->shot.casting) return NULL;
    return pose_frame(&a->poses,a->pose-1,a->poseTime);
}

// The grabber owns the state clock. The victim supplies the art and boxes.
static inline int captured_pose(Actor *q,Frame *frame) {
    const ImpactSet *pose=&q->book.impacts;
    if(!pose->nh || q->state!=HURT || (q!=game.p && q!=game.p+1)) return 0;
    Book *b=&game.p[q==game.p].book;
    const ImpactSet *rule=&b->impacts;
    Technique *m=tech_current(b);
    if(!b->capture || !m || !rule->parent) return 0;
    for(int i=0;i<m->count;i++) {
        const Part *s=m->part+i;
        int t=b->tick-s->start;
        if(s->kind || s->id!=rule->parent || t<rule->begin || t>=rule->end || t>=s->duration) continue;
        *frame=(Frame){.offset=pose->offset,.w=pose->w,.h=pose->h,.x=pose->x,.y=pose->y,.nh=pose->nh};
        for(int j=0;j<pose->nh;j++) {
            const int *v=pose->hurt+4*j;
            frame->hurt[j]=(Rect){v[0],v[1],v[2],v[3]};
        }
        return 1;
    }
    return 0;
}

unsigned char *stage_workspace(size_t *);
int stage_photo(const char *,unsigned *,int,int,unsigned char *,size_t);
