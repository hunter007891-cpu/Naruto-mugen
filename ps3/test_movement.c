#include "fight.c"
#include <assert.h>
int main(void) {
    Actor *p=game.p;
    for(int i=0;i<ACTIONS;i++) p->count[i]=1;
    p->frames[0].time=2;
    p->motion.forward=p->motion.back=12000;
    p->motion.jump=-36000;p->motion.gravity=1760;
    for(int j=0;j<POSES;j++) {
        p->poses.length[j]=2;p->poses.count[j]=1;p->poses.first[j]=j;
        p->poses.frames[j]=(Frame){.time=2,.nh=1,.hurt={{-5,-30,5,0}}};
    }
    for(int i=0;i<100;i++) {
        advance(p,RIGHT,RIGHT,1);
        assert(!p->dash && p->x==(i+1)*12 && p->pose==STEP+1);
    }
    advance(p,0,0,1);advance(p,RIGHT,RIGHT,1);
    advance(p,0,0,1);advance(p,RIGHT,RIGHT,1);
    assert(p->dash && p->pose==RUN+1);
    advance(p,0,DOWN,1);advance(p,0,DOWN,1);advance(p,0,DOWN,1);
    assert(p->crouch && p->pose==DUCK+1 && !p->dash);
    HurtPose h;
    assert(target_frame(p,&h)->hurt[0].t==-30);
    advance(p,0,0,1);assert(p->pose==DUCK_OUT+1);
    for(int i=0;i<60;i++) advance(p,0,FAST_LEFT,1);
    assert(p->charging && p->pose==FOCUS+1 && p->poseTime==59);
    advance(p,0,0,1);assert(p->pose==RELEASE+1);
    for(int i=-1;i<=1;i++) {
        int held=i==0?0:i>0?RIGHT:LEFT;
        advance(p,UP,held,1);
        for(int t=0;t<4;t++) advance(p,0,held,1);
        assert(p->pose==1+(i?i>0?LEAP_F:LEAP_B:LEAP));
        advance(p,0,0,1);advance(p,RIGHT,RIGHT,1);
        advance(p,0,0,1);advance(p,RIGHT,RIGHT,1);
        assert(p->airDash && p->dash && p->pose==AIR_RUN+1);
        for(int t=0;t<60;t++) advance(p,0,0,1);
        assert(!p->y && !p->vy && !p->dash);
    }
    for(int d=-1;d<=1;d+=2) {
        int key=d<0?LEFT:RIGHT;
        advance(p,0,0,d);advance(p,key,key,d);
        advance(p,0,0,d);advance(p,key,key,d);
        int x=p->x;p->dashFX=0;
        advance(p,0,0,d);assert(!p->dashFX);
        advance(p,0,0,d);
        assert(p->dashFX && p->dashX==x && p->dashDir==d);
        assert(p->y==-16 && p->vy==-16000+p->motion.gravity && p->x==x+20*d && p->pose==RUN+1);
        for(int i=0;i<40;i++) advance(p,0,0,d);
        assert(!p->dash && !p->y);
    }
    puts("Hold, double tap, air dash, directional jumps, crouch collision, charge and release OK");
}
