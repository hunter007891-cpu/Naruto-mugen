#pragma once
#include <stdint.h>
enum { CUE_MAX=2048, CUE_BYTES=3000000, VOICES=12, BURSTS=6, CUE_HIT=-1, CUE_GUARD=-2 };
typedef struct { int state, tick, kind, offset, length, x, y, flags; } Cue;
typedef struct { int off, samples, pos; } Voice;
typedef struct { int x,y,dir,age; const Cue *cue; } Burst;
typedef struct {
    int count,voices,used;
    uint32_t soundSeed;
    Cue events[CUE_MAX];
    Voice active[VOICES];
    Burst burst[BURSTS];
    uint32_t data[CUE_BYTES/4];
} CueBank;
// Source is big-endian 16 kHz mono PCM. Three output frames at 48 kHz per sample.
static inline int cue_mix(CueBank *c) {
    int sum=0;
    const unsigned char *data=(const unsigned char *)c->data;
    for(int i=c->voices-1;i>=0;i--) {
        Voice *v=c->active+i;
        int pos=v->off+2*(v->pos/3);
        sum+=(int16_t)(data[pos]*256+data[pos+1]);
        if(++v->pos>=v->samples*3) *v=c->active[--c->voices];
    }
    return sum;
}
