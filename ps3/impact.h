#pragma once
#include <stdint.h>

// Colour state belongs to the victim. It survives the attacker's recovery.
typedef struct {
    int time,add[3],mul[3],wave[3],period,invert,color,after;
} HitPalette;
typedef struct {
    HitPalette fx;
    int age,bias[3];
} Tint;
typedef struct {
    int state;
    HitPalette fx;
    int hit,guard,x,y,attached,id,dx,dy,face,life,guardPause,guardTarget;
    int launch,vx,vy;
} ImpactRule;
typedef struct { int off,w,h,x,y,time,mode,ratio; } ImpactFrame;
typedef struct { int ref,id,x,y,dir,age,life; } ImpactSprite;
enum { IMPACT_RULES=128, IMPACT_FRAMES=512, IMPACT_LIVE=8, IMPACT_BYTES=2097152 };
typedef struct {
    int count,frames,pixelBytes;
    // Custom P2StateNo clock and the victim's own first AIR element.
    int parent,begin,end,helper,bindX,bindY;
    int offset,w,h,x,y,nh,hurt[64];
    ImpactRule rules[IMPACT_RULES];
    ImpactFrame art[IMPACT_FRAMES];
    ImpactSprite live[IMPACT_LIVE];
} ImpactSet;

static inline unsigned tint_rgb(const Tint *t,unsigned rgb) {
    const HitPalette *p=&t->fx;
    if(!p->time) return rgb;
    int sum=(rgb&255)+((rgb>>8)&255)+((rgb>>16)&255);
    unsigned out=0;
    for(int k=0;k<3;k++) {
        int v=(rgb>>(16-8*k))&255;
        if(p->color!=256) v=(sum*(256-p->color)+3*v*p->color)/768;
        if(p->invert) v=255-v;
        v=(v+t->bias[k])*p->mul[k]/256;
        out=(out<<8)|(v<0?0:v>255?255:v);
    }
    return out;
}
