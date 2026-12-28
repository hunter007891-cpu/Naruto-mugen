#pragma once
// Only literal, single-HitDef fall.recovertime records are indexed.
// The attacker supplies the timer. The defender owns the CMD and AIR.
static void arm_recovery(const Actor *p,Actor *q,int state) {
    q->recoverAfter=0;
    if(q->fallLock || (q->y>=0 && q->vy>=0) || !q->poses.recoverMask) return;
    const PoseSet *s=&p->poses;
    for(int j=0;j<s->launches;j++) if(s->launch[j][0]==state) {
        q->fallLock=1;
        q->recoverAfter=1+s->launch[j][1];
        break;
    }
}
static int recovery_command(unsigned mask,int edge) {
    const int pairs[]={OK|RANDOM,OK|HELP,RANDOM|HELP,PREV|NEXT,PREV|FAST_RIGHT,NEXT|FAST_RIGHT};
    for(int i=0;i<6;i++) if((mask&(1u<<i)) && (edge&pairs[i])==pairs[i]) return 1;
    return 0;
}
static int recovering_safe(const Actor *p) {
    return p->recoverState==5201 || (p->recoverState==5210 && p->poseTime<15);
}
static void start_recovery(Actor *p,int state) {
    Actor *other=game.p+(p==game.p);
    int vx=p->vx;
    int near=state==5201;
    action(p,JUMP);
    if((other->x-p->x)*p->dir < (near?-20:-80)) p->dir=-p->dir;
    p->recoverState=state;
    p->vx=near?-600*p->dir:vx;
    if(near) {p->subY=p->y=0;p->vy=-14000;}
    pose_set(p,near?RECOVER_LOW:RECOVER_AIR);
    p->tint=(Tint){.fx={.time=3,.mul={256,256,256},.color=256,.add={128,128,128}},
                   .bias={128,128,128}};
}
// Common states 5050, 5200, 5201 and 5210. The timer advances only
// while the target actually runs (neither HitPause nor SuperPause).
static int recovery_tick(Actor *p,int keys,int held) {
    if(!p->recoverState) {
        if(!p->recoverAfter || !p->fallLock || p->state!=HURT ||
           p->elapsed+1<p->recoverAfter || p->vy<=-4000 ||
           !recovery_command(p->poses.recoverMask,keys)) return 0;
        if(p->vy>0 && p->y>=-80) p->recoverState=5200;
        else {start_recovery(p,5210);return 1;}
    }
    if(p->recoverState==5200) {
        p->subY+=p->vy;p->vy+=1400;p->y=p->subY/1000;
        if(p->y>=40) start_recovery(p,5201);
        return 1;
    }
    int t=++p->poseTime;
    if(p->recoverState==5210) {
        if(t==4) {
            // CNS 1.0 uses Const(velocity.air.gethit.airrecover.*).
            // The legacy conditional VelAdds are Null in that family.
            if(p->poses.recoverConst) {
                p->vx/=2;
                p->vy=p->vy/5-18000;
            } else {
                p->vx=p->vx*4/5;
                p->vy=p->vy*4/5-18000;
                if(p->vy>0) p->vy/=2;
                if(p->vy>-12000) p->vy-=8000;
                if(p->vy>-8000) p->vy-=4000;
            }
            if(held&UP) p->vy-=8000;
            if(held&DOWN) p->vy+=6000;
            if(held&(p->dir>0?LEFT:RIGHT)) p->vx-=4000*p->dir;
        }
        if(t>=4) p->vy+=1400;
    } else p->vy+=p->motion.gravity;
    p->subX+=p->vx;p->x+=p->subX/1000;p->subX%=1000;
    p->subY+=p->vy;p->y=p->subY/1000;
    if(p->vy>=0 && p->subY>=0) {
        p->y=p->subY=p->vy=0;action(p,IDLE);pose_set(p,LAND);
    } else if(t>=20 && p->recoverState==5210) {
        p->recoverState=0;pose_set(p,FALL);
    }
    return 1;
}
