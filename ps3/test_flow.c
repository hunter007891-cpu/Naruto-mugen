#include "fight.c"
#include <assert.h>
int main(void) {
    Menu m={.screen=FIGHT,.mode=VERSUS,.filled={1,1}};
    defaults(&m.cfg);
    game.second=1;
    Actor *a=game.p,*b=a+1;
    int held[]={0,BACK};
    for(int i=0;i<2;i++) {
        Actor *p=a+i;
        p->hp=p->trail=3000;p->x=400+80*i;p->dir=i?-1:1;
        p->motion.sx=p->motion.sy=4000;
        p->frames[0]=(Frame){.time=120,.nh=1,.hurt={{-12,-48,12,0}}};
        p->frames[1]=(Frame){.time=12,.na=1,.attack={{10,-40,25,-15}}};
        for(int j=0;j<ACTIONS;j++) p->count[j]=1;
        p->first[LIGHT]=p->first[SPECIAL]=1;
        p->motion.hit[0].damage=50;
    }
    for(int i=1;i<=5;i++) {
        action(a,IDLE);
        step_fight(&m,OK,0,held);
        if(i<5) assert(b->state==GUARD && b->guards==i);
        game.hitstop=0;
    }
    assert(b->state==HURT && b->stun==90);
    for(int i=1;i<90;i++) {
        step_fight(&m,0,0,held);
        assert(b->state==HURT);
    }
    step_fight(&m,0,0,held);
    assert(b->state==GUARD);
    a->power=1000;a->motion.cost[0]=500;
    action(a,LIGHT);a->spent=1;game.hitstop=2;
    held[0]=DOWN;step_fight(&m,0,0,held);
    held[0]=RIGHT;step_fight(&m,OK,0,held);
    held[0]=0;step_fight(&m,0,0,held);
    assert(a->state==LIGHT && a->power==1000);
    game.hitstop=0;action(a,LIGHT);a->spent=1;
    action(b,HURT);b->vy=-20000;b->stun=5;
    a->motion.jump=-32000;
    step_fight(&m,UP,0,held);
    assert(a->state==LIGHT && !a->vy && b->stun==5);
    a->motion.script[0].link[0]=2|(3<<8);
    a->motion.attack[1]=210;a->motion.attack[2]=310;
    assert(contact_target(a,0,0)==-1); // legacy cache
    a->motion.edge[0]=0x434e5302;a->blocked=0;
    assert(contact_target(a,0,0)==1);
    a->blocked=1;assert(contact_target(a,0,0)==2);
    a->motion.script[0].link[0]|=(7<<16)|(21<<24);
    a->elapsed=20;assert(contact_target(a,0,0)==-1);
    a->elapsed=21;assert(contact_target(a,0,0)==2);
    a->blocked=0;a->elapsed=6;assert(contact_target(a,0,0)==-1);
    a->elapsed=7;assert(contact_target(a,0,0)==1);
    a->blocked=1;
    a->motion.attack[2]=0;assert(contact_target(a,0,0)==-1);
    game.endTick=0;a->hp=b->hp=500;round_end();assert(game.result==ROUND_TIME);
    game.endTick=0;b->hp=0;b->shot.active=1;b->stun=99;a->combo=4;round_end();
    assert(game.result==ROUND_KO && !b->shot.active && !b->stun && b->y<0 && a->combo==4);
    for(game.endTick=1;game.endTick<=80;game.endTick++) round_end();
    assert(!b->vy && !b->y && b->state==KO);
    game.endTick=0;a->hp=0;round_end();assert(game.result==ROUND_DOUBLE);
    game.stage.width=3200;game.stage.minZoom=1000;a->x=0;b->x=1800;
    a->vy=a->y=b->y=b->vy=a->freeze=0;
    action(a,IDLE);action(b,LIGHT);keep_in_frame(a);
    assert(a->x==12 && b->x==1800);
    a->dash=a->tap=a->charging=a->inputTime=a->vx=a->bufferTime=5;
    action(a,HURT);
    assert(!a->vx && !a->dash && !a->charging && !a->tap && !a->inputTime && !a->bufferTime);
    // The main loop must not skip to the other fighter after an error.
    m=(Menu){.screen=READY,.status=-2};
    assert(!load_fight_step(&m,LOAD_P2,0,0,NULL));
    assert(!load_fight_step(&m,LOAD_P1,2,0,NULL));
    assert(load_fight_step(&m,LOAD_P1,0,0,NULL));
    assert(m.loadNext==1 && !load_fight_step(&m,LOAD_P1,0,0,NULL));
    m.loadNext=0;m.picks[0][0]=-1;
    assert(!load_fight_step(&m,LOAD_P1,0,0,NULL));
    assert(m.loadNext==-1 && m.status==-3 && m.screen==READY);
    assert(!load_fight_step(&m,LOAD_P2,0,0,NULL));
    assert(!begin_fight(NULL,0) && !game.stage.width && !game.endTick);
    puts("5 blocks, 90 stun ticks, no implicit special or jump cancel OK");
}
