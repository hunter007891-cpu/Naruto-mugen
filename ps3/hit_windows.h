#pragma once
#include "impact.h"

// AnimElem numbers are one-based. A definition stays armed until hit or replaced.
enum { MAX_WINDOWS=64 };
typedef struct {
    int unblock,state,after,edge,distance,ticks,vx,bonus,vy,exitX,exitY,loss;
} Rebound;
typedef struct {
    int state,element,damage,chip,pause,target,stun,gx,gy,ax,ay,above;
    int fall,recover,shake,options,sound[4][2];
    HitPalette fx;
    Rebound release;
} HitWindow;
typedef struct {
    int state,after,period,life,x,rx,y,ry,ref[4];
} ContactEmitter;
typedef struct {
    int count;
    HitWindow hit[MAX_WINDOWS];
    ContactEmitter fx;
    struct {int age,dir;} live[2];
} WindowSet;

static inline const HitWindow *element_window(const WindowSet *s,int state,int element) {
    int lo=0,hi=s->count;
    while(lo<hi) {
        int j=(lo+hi)/2;
        const HitWindow *h=s->hit+j;
        if(h->state<state || (h->state==state && h->element<=element)) lo=j+1;
        else hi=j;
    }
    return lo && s->hit[lo-1].state==state?s->hit+lo-1:NULL;
}
