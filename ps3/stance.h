#pragma once
// Decode only the selected profile. No allocation or file access in pose playback.
static int load_poses(Actor *a,int id) {
    PoseSet *s=&a->poses;
    memset(s,0,offsetof(PoseSet,frames));
    U8 entry[8];
    FILE *f=fopen(ROOT "poses.bin","rb");
    if(!f) return 0;
    int ok=(unsigned)id<139 && get_at(f,id*8,entry,8);
    unsigned n=ok?network32(entry+4):0;
    ok=n && n<=sizeof packed && get_at(f,network32(entry),packed,n);
    fclose(f);
    uLongf len=sizeof plane;
    if(!ok || uncompress(plane,&len,packed,n)!=Z_OK || len<2*POSES) return 0;
    unsigned total=0;
    for(int i=0;i<POSES;i++) {
        s->first[i]=total;s->count[i]=plane[i*2];s->loop[i]=plane[i*2+1];
        if(s->count[i]>32 || (s->loop[i] && s->loop[i]>=s->count[i])) return 0;
        total+=s->count[i];
    }
    unsigned split=2*POSES+total*sizeof(Frame);
    if(len<split || len-split>sizeof s->pixels) return 0;
    for(int i=0;i<POSES;i++) for(int j=0;j<s->count[i];j++) {
        int at=s->first[i]+j;
        const U8 *data=plane+2*POSES+at*sizeof(Frame);
        Frame *r=s->frames+at;
        r->offset=network32(data);
        int16_t v[136];
        for(int k=0;k<136;k++) v[k]=data[4+2*k]*256+data[5+2*k];
        memcpy(&r->w,v,sizeof v);
        if(r->w<1 || r->h<1 || r->time<1 || (unsigned)r->nh>16 || r->offset>len-split ||
           r->offset%4 || (unsigned)r->w*r->h>(len-split-r->offset)/4) return 0;
        s->length[i]+=r->time;
    }
    memcpy(s->pixels,plane+split,len-split);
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
    } else if(state==WALK) pose_set(p,p->dash?RUN:STEP);
    else if(state!=IDLE) pose_set(p,-1);
    else if(p->crouch) {
        pose_set(p,(prior!=DUCK && (prior!=DUCK_IN || busy) && p->poses.count[DUCK_IN])?DUCK_IN:DUCK);
    } else if(airborne) pose_set(p,LAND);
    else if(wasCharging) pose_set(p,RELEASE);
    else if(prior==DUCK || prior==DUCK_IN) pose_set(p,DUCK_OUT);
    else if(!busy || (prior!=RELEASE && prior!=DUCK_OUT && prior!=LAND)) pose_set(p,REST);
    (void)held;
}
