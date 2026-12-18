#include "fight.c"
#include <assert.h>
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    int zero[2]={0};
    for(int i=0;i<2;i++) {
        Actor *a=p+i;
        a->hp=a->trail=1000;
        a->x=200+300*i;
        a->dir=i?-1:1;
        a->frames[0].time=200;
        for(int j=0;j<ACTIONS;j++) a->count[j]=1;
    }
    game.second=1;game.time=100;
    Book *b=&p->book;
    b->count=1;
    Technique *move=b->list;
    *move=(Technique){.key=1,.cost=500,.duration=60,.count=1,
                      .superTime=30,.moveTime=30,.invulnerable=1};
    move->part[0].duration=60;
    move->part[0].velocity[0][0]=23;
    move->part[0].velocity[0][1]=8000;
    p->power=500;
    action(q,HURT);q->stun=15;
    assert(start_tech(p,1,1)==1);
    int initial=p->x;
    for(int i=0;i<30;i++) {
        update(&m,zero,zero);
        assert(q->elapsed==0 && game.time==100 && q->state==HURT);
        assert(b->tick==i+1 && b->pauseLeft==29-i);
        if(i<22) assert(p->x==initial);
    }
    assert(p->x==initial+8*8);
    update(&m,zero,zero);
    assert(q->elapsed==1 && game.time==99);
    action(p,HURT);assert(!b->current && !b->pauseLeft);
    puts("SuperPause 30 / MoveTime 30, timer, hitstun and timed velocity OK");
}
