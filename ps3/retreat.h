#pragma once
// Each active actor owns its AIR tracks, input latch, sound cursor and effect.
// tick is one-based here. CNS Time starts at zero.
static int back_locked(const Actor *p) {
    return p->back.tick && (p->back.mode!=1 || p->back.tick<=2);
}
static int retreat_step(Actor *p,int key,int held,int dir,int pressed,int axis) {
    struct Retreat *r=&p->back;
    if(!r->mode) return 0;
    if(!r->tick) {
        if(r->remaining) --r->remaining;
        if(p->state>JUMP || p->dash || p->shot.casting || p->charging ||
           (held&(DOWN|UP|BACK|FAST_LEFT)) || axis==dir || dir!=r->lastDir)
            r->remaining=0;
        if(!pressed || axis!=-dir || p->state>JUMP || p->dash || p->shot.casting ||
           (held&(DOWN|UP|BACK|FAST_LEFT)) || (key&(OK|RANDOM|HELP))) return 0;
        int air=!!(p->vy || p->y);
        if(air && r->groundOnly) {r->remaining=0;return 0;}
        if(!r->remaining || r->air!=air) {
            r->lastDir=dir;r->remaining=r->window+1;r->air=air;
            return 0;
        }
        if(air && p->airDash) return 0;
        action(p,air?JUMP:WALK);
        r->remaining=0;r->dir=p->dir=dir;r->vx=0;
        p->tap=p->tapTime=p->inputTime=p->vy=p->subX=0;
        p->airDash=air;
        pose_set(p,air?AIR_BACK:STEP_BACK);
    } else if(!back_locked(p) && (key&(OK|RANDOM|HELP))) {
        r->tick=0;
        pose_set(p,-1);
        return 0;
    }
    int t=r->tick++;
    p->poseTime=t;
    if(t==r->soundAt) r->voice=1;
    for(int k=0;k<2;k++) if(r->fx[k].at==t) {
        r->fxAge[k]=1;r->fxDir[k]=r->dir*r->face;
        r->fxX[k]=p->x+r->dir*(r->air?r->fx[k].airX:r->fx[k].x)*4;
        r->fxY[k]=p->y+r->fx[k].y*4;
    }
    // PosAdd is a single displacement. It has no continuing velocity.
    if(r->mode==4) {
        if(t==r->first) p->x+=r->dir*(r->burstX/1000);
        if(t>=p->poses.length[STEP_BACK]) action(p,r->air?JUMP:IDLE);
        return 1;
    }
    if(t==r->first) {
        r->vx=r->mode==1 && !r->air?r->groundX:r->burstX;
        if((r->air && r->mode==2) || r->mode==1) {
            p->vy=r->air?-8000:-16000;
            p->state=JUMP;
        }
    }
    if(r->mode>=2 && t==r->second) r->vx=r->groundX;
    if(r->mode>=2 && !r->air && t>=p->poses.length[STEP_BACK]) {
        action(p,IDLE);return 1;
    }
    if(r->air && t>=(r->mode==1?15:r->mode==3?7:13)) {
        action(p,JUMP);p->vx=r->dir*r->vx;p->takeoff=-1;
        pose_set(p,LEAP_B);
        return 1;
    }
    if(r->mode==1 && t>2 && p->subY>=-4000 && p->vy>0) {
        p->subY=p->y=p->vy=0;
        action(p,IDLE);pose_set(p,LAND);return 1;
    }
    p->subX+=r->dir*r->vx;
    p->x+=p->subX/1000;p->subX%=1000;
    if(r->mode>=2 && !r->air) r->vx=(int64_t)r->vx*p->motion.friction/1000;
    if(p->vy || (r->air && t>=r->first && r->mode!=3)) {
        p->subY+=p->vy;p->vy+=p->motion.gravity;
        p->y=p->subY/1000;
        if(p->subY>=0) {
            p->y=p->subY=p->vy=0;
            action(p,IDLE);pose_set(p,LAND);
        }
    }
    return 1;
}
