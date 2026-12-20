#include "fight.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    Menu m={.screen=FIGHT,.mode=VERSUS,.filled={1,1}};
    defaults(&m.cfg);
    int held[2]={0};
    game.second=1;
    game.time=600;
    for(int i=0;i<2;i++) {
        Actor *a=game.p+i;
        a->scale=3;a->hp=1000;a->x=400+i*80;
        a->motion.sx=a->motion.sy=3000;a->motion.height=150;
        a->motion.front=a->motion.rear=30;
        a->motion.hit[0].damage=105;a->motion.hit[0].chip=10;
        a->motion.hit[0].pause=4;a->motion.hit[0].stun=12;
        a->frames[0]=(Frame){.time=16,.nh=1,.hurt={{-12,-48,12,0}}};
        a->frames[1]=(Frame){.time=16,.na=1,.attack={{10,-40,25,-15}}};
        for(int j=0;j<8;j++) a->count[j]=1;
        a->first[LIGHT]=a->active[LIGHT]=1;
    }
    game.p[0].motion.mask[0]=1;
    game.p[0].motion.extraPause[0]=-4;
    assert(step_fight(&m,OK,0,held)==1);
    assert(game.p[1].hp==895);
    for(int i=0;i<22;i++) step_fight(&m,0,0,held);
    assert(game.p[1].hp==895);
    game.p[0].motion.extraPause[0]=0;
    held[0]=BACK;
    assert(step_fight(&m,0,OK,held)==1);
    assert(game.p[0].hp==990);
    assert(game.p[1].fxAge==1 && game.p[1].fxMove==13);
    int t=game.time;
    step_fight(&m,START,0,held);
    assert(game.paused && game.time==t);
    step_fight(&m,START,0,held);
    step_fight(&m,0,START,held);
    assert(game.paused && game.pauseOwner==1);
    step_fight(&m,DOWN,0,held);
    assert(!game.pauseRow);
    step_fight(&m,0,DOWN,held);
    assert(game.pauseRow==1 && game.time==t);
    step_fight(&m,0,OK,held);
    assert(game.paused && game.guide && game.guideSide==1);
    step_fight(&m,0,LEFT,held);
    assert(game.guideSide==0 && game.time==t);
    step_fight(&m,0,BACK,held);
    assert(!game.guide && game.paused);
    step_fight(&m,0,DOWN,held);
    step_fight(&m,0,OK,held);
    assert(m.screen==HOME);
    m.screen=FIGHT;
    game.paused=game.hitstop=game.fraction=game.ticks=0;
    Actor *a=game.p,*b=a+1;
    for(int i=0;i<2;i++) {
        Actor *p=a+i;
        p->state=p->index=p->age=p->spent=0;
        p->motion.sx=p->motion.sy=4000;
        p->motion.front=p->motion.rear=52;
        p->motion.airFront=p->motion.airRear=52;
        p->motion.forward=16000;
        p->motion.jump=-36000;p->motion.gravity=1760;
    }
    held[0]=0;
    a->x=400;b->x=549;
    assert(timed_fight(&m,OK,0,held,8000)==-1);
    assert(timed_fight(&m,0,0,held,9000)==-1);
    assert(a->state==LIGHT && !a->spent);
    a->motion.impact[0].ground=-16000;
    b->motion.friction=850;
    b->x=548;
    assert(step_fight(&m,0,0,held)==1);
    assert(a->spent && b->hp==790);
    assert(b->x==548 && game.hitstop==4);
    for(int i=0;i<4;i++) {
        step_fight(&m,0,0,held);
        assert(b->x==548);
    }
    step_fight(&m,0,0,held);
    assert(b->x==564 && b->vx==13600);
    step_fight(&m,0,0,held);
    assert(b->x==577);
    for(int i=0;i<24;i++) step_fight(&m,0,0,held);
    a->x=1190;b->x=1228;held[0]=RIGHT;
    step_fight(&m,0,0,held);
    assert(b->x==1228 && a->x==1124);
    a->x=200;b->x=360;
    step_fight(&m,UP,0,held);
    for(int i=0;i<13;i++) step_fight(&m,0,0,held);
    assert(a->y < -150 && a->x>b->x);
    held[0]=0;
    int before=game.ticks;
    for(int i=0;i<10;i++) timed_fight(&m,0,0,held,50000);
    assert(game.ticks==before+30);
    assert(!a->y && a->x-b->x>=104);
    for(int side=-1;side<=1;side+=2) {
        a->x=640;b->x=640+side*120;
        a->motion.reaction[0].anchor=87;
        a->motion.reaction[0].shake=5;
        assert(step_fight(&m,OK,0,held)==1);
        for(int i=0;i<4;i++) step_fight(&m,0,0,held);
        assert(b->x==640+side*348 && game.shake==1);
        step_fight(&m,0,0,held);
        assert(b->x==640+side*364 && !game.shake);
        for(int i=0;i<24;i++) step_fight(&m,0,0,held);
    }
    a->x=400;b->x=520;b->y=-20;b->subY=-20000;
    a->motion.reaction[0].airX=-12000;
    a->motion.reaction[0].airY=-8000;
    assert(step_fight(&m,OK,0,held)==1);
    assert(b->vy==-8000 && b->vx==12000 && !b->steps);
    for(int i=0;i<5;i++) step_fight(&m,0,0,held);
    assert(b->x==532 && b->y==-28);
    for(int i=0;i<2;i++) {
        Actor *p=a+i;
        p->state=p->index=p->age=p->spent=p->y=p->vy=p->subY=p->vx=0;
        p->hp=1000;p->x=400+120*i;
    }
    a->motion.reaction[0].anchor=a->motion.impact[0].ground=0;
    a->motion.edge[0]=0x434e5302; a->motion.attack[1]=210;
    a->motion.script[0].link[0]=2;
    a->first[HEAVY]=1;
    a->motion.hit[1].damage=25;a->motion.hit[1].stun=15;
    assert(step_fight(&m,OK,0,held)==1);
    step_fight(&m,OK,0,held);
    for(int i=0;i<4;i++) step_fight(&m,0,0,held);
    assert(a->state==HEAVY && a->combo==2 && b->hp==870);
    for(int i=0;i<18;i++) step_fight(&m,0,0,held);
    a->motion.cost[0]=500;a->motion.cost[1]=3000;
    a->power=490;a->motion.charge=10;held[0]=FAST_LEFT;
    step_fight(&m,PREV,0,held);
    assert(a->state==IDLE && a->power==500);
    held[0]=0;
    a->first[SPECIAL]=1;a->count[SPECIAL]=2;
    a->frames[2]=a->frames[1];a->frames[1].time=2;
    a->motion.hit[4].damage=10;a->motion.hit[4].stun=10;a->motion.mask[4]=3;
    step_fight(&m,PREV,0,held);
    assert(a->state==SPECIAL && a->power==0 && b->hp==860);
    step_fight(&m,0,0,held);
    assert(b->hp==860);
    step_fight(&m,0,0,held);
    assert(b->hp==850 && a->combo==2);
    for(int i=0;i<18;i++) step_fight(&m,0,0,held);
    a->power=3000;a->first[SUPER]=1;a->count[SUPER]=1;
    step_fight(&m,NEXT,0,held);
    assert(a->state==SUPER && a->power==0);
    game.hitstop=0;
    m.mode=TRAINING;m.training=3;m.infinitePower=1;
    for(int i=0;i<2;i++) {
        Actor *p=game.p+i;
        p->state=p->index=p->age=p->freeze=p->vx=0;
        p->motion.forward=4000;p->x=400+400*i;
        held[i]=i?RIGHT:LEFT;
    }
    step_fight(&m,0,0,held);
    assert(a->dir==-1 && b->dir==1);
    assert(a->x==396 && b->x==804 && a->power==9000);
    m.mode=VERSUS;game.over=1;game.endTick=0;
    a->hp=200;b->hp=0;
    step_fight(&m,0,0,held);
    assert(game.wins[0]==1 && !game.finished);
    game.endTick=0;
    step_fight(&m,0,0,held);
    assert(game.wins[0]==2 && game.finished);
    puts("Combo buffering, power costs, charge, multi-hit and super OK");
    puts("Mirrored fist alignment, shake and air velocity OK");
    puts("Reach boundary, queued input, corner, jump crossover and fixed timestep OK");
    puts("AIR hit, single damage, mirrored guard, pause and exit OK");
}
