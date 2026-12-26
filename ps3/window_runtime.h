#pragma once
#include "window_ids.h"
_Static_assert(sizeof(HitWindow)==50*4 && sizeof(ContactEmitter)==12*4,"window ABI");

// Append to the selected folder's cue and impact buffers only after validating
// their base lengths, the per-slot fingerprint and every reference.
static int load_windows(Book *b,int id) {
    WindowSet *w=&b->windows;
    memset(w,0,sizeof *w);
    if((unsigned)id>=139) return 0;
    if(!windowCRC[id]) return 1;
    uLongf size;
    if(!overlay(ROOT "windows3912.bin",id,&size,windowCRC[id])) return 0;
    const U8 *p=plane,*end=p+size;
    int h[5];
    ImpactSet *a=&b->impacts;
    if(!read_words(&p,end,h,5) || h[0]!=id || (unsigned)h[1]>MAX_WINDOWS ||
       // With no appended window audio, every offset refers to the original
       // PCM prefix. A CRC-verified cue overlay may have grown after it.
       (unsigned)h[2]>(unsigned)b->cues.used || (h[3] && h[2]!=b->cues.used) ||
       (unsigned)h[3]>CUE_BYTES-h[2] ||
       (unsigned)h[4]>IMPACT_FRAMES-a->frames || !read_words(&p,end,&w->fx,12) ||
       !read_words(&p,end,w->hit,50*h[1]) || h[3]>end-p) return 0;
    int bytes=h[2]+h[3];
    for(int j=0;j<h[1];j++) {
        const HitWindow *r=w->hit+j;
        if(r->state<=0 || r->element<1 || r->element>256 ||
           (j && (r->state<r[-1].state || (r->state==r[-1].state && r->element<=r[-1].element))) ||
           (unsigned)r->damage>999 || (unsigned)r->chip>999 ||
           (unsigned)r->pause>120 || (unsigned)r->target>120 || (unsigned)r->stun>300 ||
           (unsigned)r->shake>60 || (unsigned)r->options>3 || !valid_palette(&r->fx)) return 0;
        int v[]={r->gx,r->gy,r->ax,r->ay,r->above};
        for(int k=0;k<5;k++) if(v[k]<-400000 || v[k]>400000) return 0;
        const Rebound *t=&r->release;
        if((unsigned)t->ticks>480 || t->state<0 || (unsigned)t->after>480 ||
           (unsigned)t->edge>1000 || (unsigned)t->distance>2000 || (unsigned)t->loss>999 ||
           t->vx< -100 || t->vx>100 || t->vy< -100 || t->vy>100 || (unsigned)t->bonus>100 ||
           t->exitX< -100 || t->exitX>100 || t->exitY< -100 || t->exitY>100) return 0;
        for(int k=0;k<4;k++) {
            int off=r->sound[k][0],n=r->sound[k][1];
            if(off<0 || off>bytes || n<0 || n>(bytes-off)/2) return 0;
        }
    }
    const U8 *audio=p;
    p+=h[3];
    if(!read_words(&p,end,a->art+a->frames,8*h[4]) || end-p>IMPACT_BYTES-a->pixelBytes) return 0;
    for(int j=0;j<h[4];j++) {
        ImpactFrame *f=a->art+a->frames+j;
        if(f->off<0 || f->off>end-p || f->w<1 || f->w>512 || f->h<1 || f->h>512 ||
           4*f->w*f->h>end-p-f->off || f->time<1 || f->time>480 || (unsigned)f->mode>6 ||
           f->ratio<1 || f->ratio>16000 || f->x< -32768 || f->x>32768 ||
           f->y< -32768 || f->y>32768) return 0;
        f->off+=a->pixelBytes;
    }
    ContactEmitter *e=&w->fx;
    if(e->state) {
        if(e->period<1 || e->life<1 || e->life>480 || (unsigned)e->after>480 ||
           e->rx<1 || e->rx>1024 || e->ry<1 || e->ry>1024 || e->x< -1024 ||
           e->x>1024 || e->y< -1024 || e->y>1024) return 0;
        for(int j=0;j<4;j++) {
            if(!e->ref[j] || !valid_reference(e->ref[j],h[4])) return 0;
            e->ref[j]+=a->frames;
        }
    }
    memcpy((U8*)b->cues.data+h[2],audio,h[3]);
    memcpy((U8*)b->impactPixels+a->pixelBytes,p,end-p);
    if(h[3]) b->cues.used=bytes;
    a->frames+=h[4];a->pixelBytes+=end-p;w->count=h[1];
    return 1;
}
