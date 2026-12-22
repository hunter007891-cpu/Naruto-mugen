#pragma once
#include "impact_ids.h"

_Static_assert(sizeof(ImpactRule)==30*4 && sizeof(ImpactFrame)==8*4,"impact record ABI");
_Static_assert(offsetof(ImpactSet,rules)-offsetof(ImpactSet,parent)==76*4,"capture ABI");

static int valid_palette(const HitPalette *v) {
    if((unsigned)v->time>3600 || (unsigned)v->after>3600 ||
       (unsigned)v->color>256 || (unsigned)v->invert>1 || (unsigned)v->period>1024) return 0;
    for(int k=0;k<3;k++)
        if(v->add[k]<-1024 || v->add[k]>1024 || (unsigned)v->mul[k]>1024 ||
           v->wave[k]<-1024 || v->wave[k]>1024) return 0;
    return 1;
}
static int valid_reference(int ref,int frames) {
    if(!ref) return 1;
    unsigned count=(unsigned)ref>>10,first=(ref&1023)-1;
    return count && count<=128 && first<(unsigned)frames && first+count<=(unsigned)frames;
}
// Records use the same roster/form index and decompression area as techniques.
// Only publish the table after validating every referenced frame.
static int load_impact(Book *b,int id) {
    ImpactSet *a=&b->impacts;
    a->count=a->frames=0;
    memset(a->live,0,sizeof a->live);
    uLongf len;
    if((unsigned)id>=139 || !overlay(ROOT "impact3911.bin",id,&len,impactCRC[id])) return 0;
    const U8 *p=plane,*end=p+len;
    int hdr[3];
    if(!read_words(&p,end,hdr,3) || hdr[0]!=id ||
       (unsigned)hdr[1]>IMPACT_RULES || (unsigned)hdr[2]>IMPACT_FRAMES ||
       !read_words(&p,end,(U8 *)a+offsetof(ImpactSet,parent),76) ||
       !read_words(&p,end,a->rules,30*hdr[1]) || !read_words(&p,end,a->art,8*hdr[2]) ||
       end-p>IMPACT_BYTES) return 0;
    if(a->parent<0 || a->helper<0 || a->begin<0 || a->end<a->begin || a->end>480 ||
       a->bindX< -1024 || a->bindX>1024 || a->bindY< -1024 || a->bindY>1024 ||
       (unsigned)a->nh>16 || a->offset<0 || a->offset%4 || a->offset>end-p ||
       (unsigned)a->w>512 || (unsigned)a->h>512 || 4*a->w*a->h>end-p-a->offset ||
       (a->nh && (!a->w || !a->h)) || a->x< -32768 || a->x>32767 ||
       a->y< -32768 || a->y>32767) return 0;
    for(int j=0;j<4*a->nh;j++) if(a->hurt[j]< -32768 || a->hurt[j]>32767) return 0;
    for(int i=0;i<hdr[1];i++) {
        const ImpactRule *r=a->rules+i;
        if(r->state<0 || (i && r->state<=r[-1].state) || !valid_palette(&r->fx) ||
           !valid_reference(r->hit,hdr[2]) || !valid_reference(r->guard,hdr[2]) ||
           !valid_reference(r->attached,hdr[2]) || (r->attached && r->face!=1 && r->face!=-1) ||
           r->x<-1024 || r->x>1024 || r->y<-1024 || r->y>1024 ||
           r->dx<-1024 || r->dx>1024 || r->dy<-1024 || r->dy>1024 ||
           (unsigned)r->life>480 || r->guardPause< -1 || r->guardPause>90 ||
           r->guardTarget< -1 || r->guardTarget>90 || (unsigned)r->launch>480 ||
           r->vx< -100 || r->vx>100 || r->vy< -100 || r->vy>100) return 0;
    }
    for(int i=0;i<hdr[2];i++) {
        const ImpactFrame *f=a->art+i;
        if(f->w<1 || f->w>512 || f->h<1 || f->h>512 ||
           f->off<0 || f->off>end-p || 4*f->w*f->h>end-p-f->off ||
           f->time<1 || f->time>480 || f->mode<0 || f->mode>6 ||
           f->x< -32768 || f->x>32768 || f->y< -32768 || f->y>32768 ||
           f->ratio<1 || f->ratio>16000) return 0;
    }
    memcpy(b->impactPixels,p,end-p);
    a->pixelBytes=end-p;a->frames=hdr[2];a->count=hdr[1];
    return 1;
}
static const ImpactRule *impact_rule(const Book *b,int state) {
    const ImpactSet *a=&b->impacts;
    int lo=0,hi=a->count;
    while(lo<hi) {
        int mid=(lo+hi)/2;
        if(a->rules[mid].state==state) return a->rules+mid;
        if(a->rules[mid].state<state) lo=mid+1;
        else hi=mid;
    }
    return NULL;
}
// Sample one quarter-wave per tick. No floating-point work in pixel loops.
static void tint_phase(Tint *t) {
    int s=0;
    if(t->fx.period>0) {
        int phase=((t->age%t->fx.period)*4096+t->fx.period/2)/t->fx.period;
        int u=phase&2047;
        s=impactSin[u>1024?2048-u:u];
        if(phase&2048) s=-s;
    }
    for(int k=0;k<3;k++) {
        int v=s*t->fx.wave[k];
        t->bias[k]=t->fx.add[k]+(v+(v<0?-16383:16383))/32767;
    }
}
static void impact_tick(Actor *p) {
    Tint *t=&p->tint;
    if(t->fx.time) {
        if(++t->age>=t->fx.time) t->fx.time=0;
        else tint_phase(t);
    }
    for(int i=0;i<IMPACT_LIVE;i++) {
        ImpactSprite *s=p->book.impacts.live+i;
        if(s->ref && ++s->age>=s->life) s->ref=0;
    }
}
static void impact_spawn(ImpactSet *a,int ref,int id,int x,int y,int dir,int life) {
    if(!ref) return;
    int use=0;
    for(int k=0;k<IMPACT_LIVE;k++) {
        ImpactSprite *s=a->live+k;
        if(s->ref && id>0 && s->id==id) return; // NumExplod(id) = 0
        if(!s->ref || (a->live[use].ref && s->age>a->live[use].age)) use=k;
    }
    if(!life) {
        int start=(ref&1023)-1;
        for(int j=0;j<(ref>>10);j++) life+=a->art[start+j].time;
    }
    a->live[use]=(ImpactSprite){ref,id,x,y,dir,0,life};
}
static void impact_contact(Book *b,const ImpactRule *r,Actor *q,int y,int facing,int age) {
    if(!r) return;
    int guard=q->state==GUARD;
    // Spark X is relative to the target's front. Y follows the attack axis.
    impact_spawn(&b->impacts,guard?r->guard:r->hit,0,
        q->x-facing*(width(q,-facing)+4*r->x),y+4*r->y,facing,0);
    if(guard) return;
    if(r->fx.time && age>=r->fx.after) {
        q->tint.fx=r->fx;q->tint.age=0;tint_phase(&q->tint);
    }
    if(r->attached) impact_spawn(&b->impacts,r->attached,r->id,4*r->dx*facing,
                                  4*r->dy,facing*r->face,r->life);
}
