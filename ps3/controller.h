#pragma once
#include "fight.h"
#include <stdlib.h>

// 16-byte records, no heap, explicit endian conversion for host tests.
static int ctrl_u16(const unsigned char *v) {return v[0]*256+v[1];}
static int controller(const Actor *a,const Actor *b,int key,int held,int level,unsigned seed) {
    int src=move_index(a->state)+1, buttons=!!(key&OK)+2*!!(key&RANDOM)+4*!!(key&HELP);
    if(!src && (a->state>JUMP || a->shot.casting || a->freeze)) return -1;
    if(src && !a->spent) return -1;
    int airborne=a->y<0 || a->vy;
    int gap=abs(a->x-b->x)-a->motion.front-b->motion.front;
    for(unsigned i=0;i<128;i++) {
        const unsigned char *r=a->rules[i];
        if(!r[0]) break;
        int k=(r[0]>>4)-1,flags=r[2];
        if((r[0]&15)!=src || k<0 || k>=13 || !a->motion.attack[k]) continue;
        if(r[5]!=(level>0) || (!level && !(buttons&r[1]))) continue;
        if((flags&3) && (flags&3)!=airborne+1) continue;
        if((flags&12)==8 && a->blocked) continue;
        if((flags&48) && ((flags>>4)&3)!=1+!!(held&DOWN)) continue;
        if(a->elapsed<r[3] || (r[4] && b->y>=-4*r[4])) continue;
        if(a->power<ctrl_u16(r+14)) continue;
        int near=ctrl_u16(r+10),far=ctrl_u16(r+12);
        if((near || far!=65535) && (gap<4*near || gap>4*far)) continue;
        if(level) {
            int low=ctrl_u16(r+6),high=ctrl_u16(r+8);
            if(high==65535) high=level*100-1;
            seed=seed*1664525u+1013904223u;
            int roll=(seed>>8)%1000;
            if(roll<low || roll>high) continue;
        }
        return k;
    }
    return -1;
}
