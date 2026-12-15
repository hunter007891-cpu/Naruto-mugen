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
    assert(step_fight(&m,OK,0,held)==1);
    assert(game.p[1].hp==895);
    for(int i=0;i<22;i++) step_fight(&m,0,0,held);
    assert(game.p[1].hp==895);
    held[0]=BACK;
    assert(step_fight(&m,0,OK,held)==1);
    assert(game.p[0].hp==990);
    int t=game.time;
    step_fight(&m,START,0,held);
    assert(game.paused && game.time==t);
    step_fight(&m,SELECT,0,held);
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
    puts("Mirrored fist alignment, shake and air velocity OK");
    puts("Reach boundary, queued input, corner, jump crossover and fixed timestep OK");
    puts("AIR hit, single damage, mirrored guard, pause and exit OK");
}
