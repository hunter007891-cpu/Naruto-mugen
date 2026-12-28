#pragma once
#include "direction_ids.h"
#include "recovery_ids.h"
static int overlay(const char *,int,uLongf *,unsigned);
// Decode only the selected profile. No allocation or file access in pose playback.
static int pose_chunk(PoseSet *s,const U8 *src,unsigned len,int begin,int end,unsigned *base,int *frames) {
    unsigned used=*base;
    int before=*frames;
    if(len<2u*(end-begin) || used>sizeof s->pixels) return 0;
    unsigned total=0;
    for(int i=begin;i<end;i++) {
        s->first[i]=before+total;s->count[i]=src[(i-begin)*2];s->loop[i]=src[(i-begin)*2+1];
        if(s->count[i]>32 || (s->loop[i] && s->loop[i]>=s->count[i])) return 0;
        total+=s->count[i];
    }
    if(before<0 || before>32*POSES || total>(unsigned)(32*POSES-before)) return 0;
    unsigned split=2*(end-begin)+total*sizeof(Frame);
    if(len<split || len-split>sizeof s->pixels-used) return 0;
    // Direction records reference the existing local atlas. The giant
    // profiles already have the full-resolution pixels in their body bank.
    unsigned size=len-split,origin=used;
    if(begin==WALK_BACK) {
        origin=0;
        size=s->walkBody?sizeof ((Actor *)0)->pixels:used+size;
        if(s->walkBody && len!=split) return 0;
    }
    for(int i=begin;i<end;i++) for(int j=0;j<s->count[i];j++) {
        int at=s->first[i]+j;
        const U8 *data=src+2*(end-begin)+(at-before)*sizeof(Frame);
        Frame *r=s->frames+at;
        r->offset=network32(data);
        int16_t v[136];
        for(int k=0;k<136;k++) v[k]=data[4+2*k]*256+data[5+2*k];
        memcpy(&r->w,v,sizeof v);
        if(r->w<1 || r->h<1 || r->time<1 || (unsigned)r->nh>16 || r->offset>size ||
           r->offset%4 || (unsigned)r->w*r->h>(size-r->offset)/4) return 0;
        r->offset+=origin;
        s->length[i]+=r->time;
    }
    memcpy((U8 *)s->pixels+used,src+split,len-split);
    *base=used+len-split;*frames=before+total;
    return 1;
}
static int load_poses(Actor *a,int id) {
    PoseSet *s=&a->poses;
    struct Retreat *r=&a->back;
    memset(s,0,offsetof(PoseSet,frames));
    memset(r,0,offsetof(struct Retreat,pcm));
    if((unsigned)id>=139) return 0;
    U8 entry[12];
    int frames=0;
    unsigned bytes=0;
    for(int pass=0;pass<=!!expected[id].retreat;pass++) {
        FILE *f=fopen(pass?ROOT "retreat.bin":ROOT "poses.bin","rb");
        if(!f) return 0;
        int width=pass?12:8;
        int ok=get_at(f,id*width,entry,width);
        unsigned n=ok?network32(entry+4):0;
        ok=n && n<=sizeof packed && get_at(f,network32(entry),packed,n);
        fclose(f);
        uLongf len=sizeof plane;
        unsigned crc=pass?expected[id].retreat:expected[id].poses;
        if(!ok || crc32(0,packed,n)!=crc || uncompress(plane,&len,packed,n)!=Z_OK) return 0;
        if(!pass) {
            if(!pose_chunk(s,plane,len,0,STEP_BACK,&bytes,&frames)) return 0;
            continue;
        }
        if(len<88 || network32(entry+8)!=crc) return 0;
        _Static_assert(offsetof(struct Retreat,tick)==88,"movement metadata");
        for(int j=0;j<22;j++) {
            unsigned word=network32(plane+j*4);
            memcpy((U8 *)r+4*j,&word,4);
        }
        if(r->mode<1 || r->mode>4 || (unsigned)r->voices>2 || (unsigned)r->groundOnly>1 || r->window<1 || r->window>60 ||
           (unsigned)r->samples>32000 || 88+2u*r->samples>len) return 0;
        for(int j=0;j<r->samples;j++) r->pcm[j]=(int16_t)(plane[88+j*2]*256+plane[89+j*2]);
        unsigned skip=88+2*r->samples;
        if(!pose_chunk(s,plane+skip,len-skip,STEP_BACK,WALK_BACK,&bytes,&frames)) return 0;
    }
    uLongf len;
    if(!overlay(ROOT "steps3926.bin",id,&len,direction_crc[id]) || len<14) return 0;
    s->jumpFwd=(int)network32(plane);
    s->jumpBack=(int)network32(plane+4);
    s->walkBody=(int)network32(plane+8);
    if((unsigned)s->walkBody>1 || (unsigned)s->jumpFwd>400000 ||
       s->jumpBack>0 || s->jumpBack< -400000) return 0;
    if(!pose_chunk(s,plane+12,len-12,WALK_BACK,RECOVER_LOW,&bytes,&frames)) return 0;
    if(!overlay(ROOT "recovery3929.bin",id,&len,recovery_crc[id]) || len<10 ||
       plane[1]>32 || plane[0]>127 || len<10u+4u*plane[1]) return 0;
    s->launches=plane[1];
    for(int j=0;j<s->launches;j++) {
        unsigned word=network32(plane+2+4*j);
        s->launch[j][0]=word>>16;s->launch[j][1]=word&65535;
        if(!s->launch[j][0] || s->launch[j][1]>600) return 0;
    }
    unsigned pos=2+4*s->launches;
    if(!pose_chunk(s,plane+pos,len-pos,RECOVER_LOW,POSES,&bytes,&frames)) return 0;
    s->recoverMask=plane[0]&63;
    s->recoverConst=!!(plane[0]&64);
    if(!!s->count[RECOVER_LOW]!=!!s->recoverMask || !!s->count[RECOVER_AIR]!=!!s->recoverMask ||
       !!s->count[RECOVER_LOW_FX]!=!!s->count[RECOVER_AIR_FX]) return 0;
    // Body pixels are loaded later. Anchor Mecha to the validated back
    // walk, which was aligned to his idle feet at export, never the last actor.
    if(id==103 && s->count[WALK_BACK]) {
        Frame *rest=s->frames+s->first[WALK_BACK];
        for(int i=0;i<s->count[STEP];i++) {
            Frame *f=s->frames+s->first[STEP]+i;
            f->y=rest->y+rest->h-f->h;
        }
    }
    return 1;
}
static void pose_set(Actor *p,int k) {
    if(k<0 || !p->poses.count[k]) k=-1;
    if(p->pose!=k+1) {p->poseTime=0;p->pose=k+1;}
}
static void locomotion(Actor *p,int state,int dx,int dir,int held,int airborne,int wasCharging) {
    int prior=p->pose-1;
    int busy=prior>=0 && p->poseTime<p->poses.length[prior];
    if(state==JUMP) {
        if(!airborne && !p->dash) {p->takeoff=dx*dir;p->airDash=0;p->tap=p->tapTime=0;}
        int k=p->takeoff>0?LEAP_F:p->takeoff<0?LEAP_B:LEAP;
        if(p->dash) k=p->airDash && p->poses.count[AIR_RUN]?AIR_RUN:RUN;
        else if(!airborne || (prior==TAKEOFF && busy)) k=TAKEOFF;
        else if(p->vy>-8000 && p->poses.count[FALL]) k=FALL;
        pose_set(p,k);
    } else if(state==WALK) {
        int back=dx==-dir && p->poses.count[WALK_BACK];
        pose_set(p,p->dash?RUN:back?WALK_BACK:STEP);
    }
    else if(state!=IDLE) pose_set(p,-1);
    else if(p->crouch) {
        pose_set(p,(prior!=DUCK && (prior!=DUCK_IN || busy) && p->poses.count[DUCK_IN])?DUCK_IN:DUCK);
    } else if(airborne) pose_set(p,LAND);
    else if(wasCharging) pose_set(p,RELEASE);
    else if(prior==DUCK || prior==DUCK_IN) pose_set(p,DUCK_OUT);
    else if(!busy || (prior!=RELEASE && prior!=DUCK_OUT && prior!=LAND)) pose_set(p,REST);
    (void)held;
}
