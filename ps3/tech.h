#pragma once
#include <stdint.h>
enum {TECH_BYTES=9000000, TECH_PARTS=128};
typedef struct {
    int near,far,limit,id,kind,start,duration,x,y,vx,offset,count;
    int damage,chip,pause,stun,push,lift,active,period;
    int vy,rx,ry,rv,randomDamage,targetPause,hitmask,hidden,velocity[4][3],attack;
} Part;
typedef struct {
    int id,key,cost,count,sounds,superTime,moveTime,invulnerable,darken,dim,fadeStart,fadeStep;
    Part part[TECH_PARTS];
    int sound[12][3],duration;
} Technique;
typedef struct {
    Technique list[23];
    struct FreeShot {
        int move,part,age,x,y,dir,hit,count,vy;
    } freeShot[16];
    unsigned char routes[96][9];
    int routeCount,helperHit,helperType,leapCount,leap[16][6],prior;
    int origin[TECH_PARTS][2];
    int ready[TECH_PARTS];
    int count,size,current,tick,hits[TECH_PARTS],counts[TECH_PARTS],cursor[12],input[10],ages[10],previous;
    unsigned char gates[640];
    int pending,contactState,contactType,pauseLeft,velocity;
    unsigned seed;
    int jitter[TECH_PARTS][3];
    unsigned char bytes[TECH_BYTES];
} Book;
typedef struct {int off,w,h,x,y,ratio,flip,time,n,nh,element;} ArtFrame;
static inline Technique *tech_current(Book *b) {
    return b->current?b->list+b->current-1:0;
}
int tech_frame(const Book *,const Part *,int,ArtFrame *,int *);

// Collision and drawing use exactly the same per-instance helper coordinates.
static inline int tech_x(const Book *b,const Part *a,int j,int age) {
    return b->origin[j][0]+(a->x+b->jitter[j][0])*4+(a->kind?age*a->vx/1000:0);
}
static inline int tech_y(const Book *b,const Part *a,int j,int age) {
    return b->origin[j][1]+(a->y+b->jitter[j][1])*4+(a->kind?age*(a->vy+b->jitter[j][2]*4000)/1000:0);
}

static inline int free_x(const struct FreeShot *f,const Part *a) {
    return f->x+f->dir*(f->age*a->vx/1000);
}
static inline int free_y(const struct FreeShot *f) {
    return f->y+f->age*f->vy/1000;
}
