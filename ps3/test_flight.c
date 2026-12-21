#include "fight.c"
#include <assert.h>
// Synthetic track tests only lifetime and position. All playable data comes from the DEF.
int main(void) {
    Actor *p=game.p;
    Book *b=&p->book;
    Technique *m=b->list;
    b->count=1;
    m->duration=20;m->count=2;m->key=1;m->cost=1;
    m->part[0].duration=4;
    m->part[1]=(Part){.kind=1,.start=2,.duration=18,.vx=4000,.attack=1};
    // The bank uses -1 for unused VelSet slots.
    for(int k=0;k<4;k++)m->part[1].velocity[k][0]=-1;
    for(int d=-1;d<=1;d+=2) {
        p->power=1;p->x=600;
        action(p,IDLE);
        assert(start_tech(p,1,d)==1);
        for(int k=0;k<4;k++) advance_tech(p);
        struct FreeShot *s=b->freeShot;
        assert(s->move && s->age==2 && !b->current && p->state==IDLE);
        p->x=300;p->dir=-d;action(p,HURT);
        advance_shots(b);
        assert(free_x(s,m->part+1)==600+d*12);
        for(int k=0;k<16;k++) advance_shots(b);
        assert(!s->move);
        action(p,IDLE);p->power=1;
        assert(start_tech(p,1,d)==1);
        action(p,HURT);assert(!s->move);
    }
    // A travelling contact helper must already be independent before
    // owner recovery, including at ranges greater than the startup run.
    m->part[1].attack=1|CONTACT_FOLLOW;
    m->part[1].kind=17;
    for(int d=-1;d<=1;d+=2) {
        action(p,IDLE);p->power=1;p->x=500;
        assert(start_tech(p,1,d)==1);
        advance_tech(p);assert(!b->freeShot[0].move);
        advance_tech(p);assert(b->released[1] && b->freeShot[0].move);
        for(int i=0;i<2;i++) {advance_shots(b);advance_tech(p);}
        assert(!b->current && !b->freeShot[1].move);
        assert(free_x(b->freeShot,m->part+1)==500+d*8);
        b->freeShot[0].count=1;advance_shots(b);
        assert(!b->freeShot[0].move);
    }
    m->part[1].attack=1;
    m->part[1].velocity[0][0]=1;m->part[1].velocity[0][1]=9000;
    m->part[1].velocity[1][0]=1;m->part[1].velocity[1][1]=-3000;m->part[1].velocity[1][2]=2;
    for(int d=-1;d<=1;d+=2) {
        action(p,IDLE);p->power=1;p->x=500;
        m->part[1].kind=1;p->y=0;
        assert(start_tech(p,1,d)==1);
        advance_tech(p);advance_tech(p);
        assert(b->ready[1]==2 && b->spawn[1][0]==500);
        p->x+=30*d;p->y=-60;
        advance_tech(p);advance_tech(p);
        struct FreeShot *s=b->freeShot;
        assert(s->move && free_x(s,m->part+1)==500+d*13);
        assert(free_y(s,m->part+1)==-3);
        s->move=0;p->y=0;
    }
    puts("Shot origin, facing, owner interruption, expiry and non-spawn OK");
}
