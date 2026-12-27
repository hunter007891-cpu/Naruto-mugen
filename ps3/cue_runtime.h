#pragma once
#include "window_runtime.h"
// All frames and PCM ranges are checked once, before publishing the index.
static int read_cues(CueBank *c,const U8 *src,const U8 *end) {
    int count;
    if(!read_words(&src,end,&count,1) || (unsigned)count>CUE_MAX ||
       !read_words(&src,end,c->events,count*8) || end-src>CUE_BYTES) return 0;
    int size=end-src;
    for(int i=0;i<count;i++) {
        Cue *e=c->events+i;
        int off=e->offset,n=e->length;
        if(e->state<0 || (i && e->state<e[-1].state) || e->tick<-2 || e->tick>480 ||
           (unsigned)e->kind>4 || off<0 || (e->kind<2 && off>size) || n<0) return 0;
        if(!e->kind && (!n || n>(size-off)/2 || (unsigned)e->flags>1000)) return 0;
        if(e->kind==2 && off>60) return 0;
        if(e->kind==4 && (!n || n>120 || (unsigned)e->x>480 || (unsigned)e->y>480)) return 0;
        if(e->kind!=1) continue;
        if((off&3) || n<1 || n>32 || n>(size-off)/28 ||
           e->x< -8192 || e->x>8192 || e->y< -8192 || e->y>8192 || e->flags<4000 || e->flags>28003) return 0;
        const U8 *p=src+off;
        for(int j=0;j<n;j++) {
            int v[7];
            if(!read_words(&p,end,v,7) || v[0]<0 || v[0]>size || (v[0]&3) ||
               v[1]<1 || v[1]>384 || v[2]<1 || v[2]>384 || v[1]*v[2]>(size-v[0])/4 ||
               v[3]<-32768 || v[3]>32768 || v[4]<-32768 || v[4]>32768 ||
               v[5]<1 || v[5]>120 || (unsigned)v[6]>256) return 0;
        }
    }
    memcpy(c->data,src,size);
    c->used=size;c->count=count;
    return 1;
}
static int load_cues(Book *b,int id) {
    if((unsigned)id>=139) return 0;
    FILE *f=fopen(ROOT "cues.bin","rb");
    U8 rec[8];
    if(!f) return 0;
    uLongf patch;
    int ok=(overlay(ROOT "cues3921.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3920.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3919.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3918.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3917.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3916.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3913.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues3910.bin",id,&patch,expected[id].cues) ||
        overlay(ROOT "cues393.bin",id,&patch,expected[id].cues)) && read_cues(&b->cues,plane,plane+patch);
    if(!ok
       && (unsigned)id<139 && get_at(f,id*8,rec,8)) {
        unsigned size=network32(rec+4);
        uLongf len=sizeof plane;
        if(size && size<=sizeof packed && get_at(f,network32(rec),packed,size) &&
           crc32(0,packed,size)==expected[id].cues && uncompress(plane,&len,packed,size)==Z_OK) ok=read_cues(&b->cues,plane,plane+len);
    }
    fclose(f);
    if(!ok) return 0;
    if(!load_impact(b,id) || !load_windows(b,id)) return 0;
    // Associate only a real parent and child in the same technique.
    for(int j=0;j<b->cues.count;j++) {
        const Cue *e=b->cues.events+j;
        if(e->kind!=4) continue;
        for(int k=0;k<b->count;k++) {
            Technique *m=b->list+k;
            int owner=-1,child=-1;
            for(int t=0;t<m->count;t++) {
                const Part *a=m->part+t;
                if(!a->kind && a->id==e->state) owner=t;
                if((a->kind&3)==1 && a->kind<TEMPLATE && a->id==e->offset) child=t;
            }
            if(owner<0 || child<0 || m->part[child].start<m->part[owner].start) continue;
            m->hold=owner+1;
            m->until=m->part[child].start+m->part[child].duration;
            m->period=e->length;m->from=e->x;m->threshold=e->y;
        }
    }
    return 1;
}
static void play_voice(CueBank *c,const Cue *e) {
    int slot=c->voices;
    for(int j=0;j<c->voices;j++) {
        Voice *v=c->active+j;
        if(v->off==e->offset) {
            // Identical simultaneous PlaySnd controllers share one voice.
            if(v->pos<800) return;
            slot=j;
            break;
        }
    }
    if(slot==VOICES) {
        slot=0;
        for(int j=1;j<c->voices;j++) if(c->active[j].pos>c->active[slot].pos) slot=j;
    } else if(slot==c->voices) c->voices++;
    c->active[slot]=(Voice){e->offset,e->length,0};
}
// Normals already have artwork and a legacy clip per slot. Keep that clip
// whenever there is no literal PlaySnd or contact cue for this state.
static int normal_sound(Book *b,int state,int tick) {
    CueBank *c=&b->cues;
    int found=0;
    for(int i=0;i<c->count;i++) {
        const Cue *e=c->events+i;
        if(e->state>state) break;
        if(e->state!=state || e->kind) continue;
        if(e->tick==tick) play_voice(c,e);
        if(e->tick==tick || (tick==0 && e->tick>0)) found=1;
    }
    return found;
}
// A negative tick is a confirmed contact. A miss must never play HitSound.
// Each random PlaySnd has its own group and one independent chance test.
// Keep the mixer RNG separate from helper movement and combat decisions.
static unsigned cue_random(CueBank *c) {
    c->soundSeed=c->soundSeed*1664525u+1013904223u;
    return (c->soundSeed>>8)%1000;
}
static int dispatch_cues(Book *b,int state,int tick,int x,int y,int dir,const Actor *target,int selected) {
    CueBank *c=&b->cues;
    int lo=0,hi=c->count,score=1;
    while(lo<hi) {
        int m=(lo+hi)/2;
        if(c->events[m].state<state) lo=m+1;
        else hi=m;
    }
    for(int i=lo;i<c->count && c->events[i].state==state;i++) {
        Cue *e=c->events+i;
        if(e->tick!=tick || (selected && (e->kind==0 || e->kind==2))) continue;
        if(!e->kind && e->flags) {
            int start=i;
            while(i+1<c->count) {
                const Cue *next=c->events+i+1;
                if(next->state!=state || next->tick!=tick || next->kind ||
                   next->x!=e->x || next->flags!=e->flags) break;
                i++;
            }
            if(cue_random(c)<(unsigned)e->flags)
                play_voice(c,e+cue_random(c)%(i-start+1));
            continue;
        }
        if(!e->kind) play_voice(c,e);
        if(e->kind==3) score=0;
        if(e->kind==2 && e->offset>game.shake) game.shake=e->offset;
        if(e->kind!=1 || !target) continue;
        int j=0;
        for(int k=0;k<BURSTS;k++) {
            if(!c->burst[k].cue) {j=k;break;}
            if(c->burst[k].age>c->burst[j].age) j=k;
        }
        c->burst[j]=(Burst){((e->flags&1)?target->x:x)+dir*e->x,
            ((e->flags&1)?target->y:y)+e->y,(e->flags&2)?-dir:dir,0,e};
    }
    return score;
}
static int fire_cues(Book *b,int state,int tick,int x,int y,int dir,const Actor *target) {
    return dispatch_cues(b,state,tick,x,y,dir,target,0);
}
static void cue_tick(CueBank *c) {
    for(int i=0;i<BURSTS;i++) {
        Burst *s=c->burst+i;
        if(s->cue && ++s->age>=120) s->cue=NULL;
    }
}
