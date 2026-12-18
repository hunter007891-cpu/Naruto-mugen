#pragma once
#include <stdint.h>
enum {TECH_BYTES=9000000};
typedef struct {
    int near,far,limit,id,kind,start,duration,x,y,vx,offset,count;
    int damage,chip,pause,stun,push,lift,active,period,attack;
} Part;
typedef struct {
    int id,key,cost,count,sounds;
    Part part[20];
    int sound[12][3],duration;
} Technique;
typedef struct {
    Technique list[9];
    int count,size,current,tick,hits[20],counts[20],cursor[12],input[10],ages[10],previous;
    unsigned char gates[640];
    int pending,contactState,contactType;
    unsigned char bytes[TECH_BYTES];
} Book;
typedef struct {int off,w,h,x,y,ratio,flip,time,n;} ArtFrame;
static inline Technique *tech_current(Book *b) {
    return b->current?b->list+b->current-1:0;
}
int tech_frame(const Book *,const Part *,int,ArtFrame *,int *);
