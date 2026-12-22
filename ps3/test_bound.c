// Run the release's own helpers against a fixed body, a guard and an empty lane.
#include "fight.c"
#include <assert.h>

static void pulse(int key,int mode,int dir) {
    Actor *p=game.p,*q=p+1;
    Book *b=&p->book;
    p->power=9000;
    p->x=640-dir*120;q->x=640+dir*120;
    p->motion.front=q->motion.front=52;
    p->motion.sx=p->motion.sy=q->motion.sx=q->motion.sy=4000;
    q->dir=-dir;q->state=mode==2?GUARD:IDLE;
    q->y=mode==0?-1500:0;
    q->vy=q->fallLock=0;
    q->frames[0]=(Frame){.nh=1,.hurt={{-15,-60,15,0}}};
    assert(start_tech(p,key,dir)==1);
    Technique *m=tech_current(b);
    assert(m && p->power==(key==1?8500:8000));
    int seen=0,calls=0,hits=0,previous=-1;
    for(;b->current && calls<260;calls++) {
        int recoil=0;
        int damage=tech_contact(p,q,&recoil);
        if(damage) {
            assert(mode);
            assert(damage==(mode==2?(key==1?5:7):(key==1?10:15)));
            if(previous>=0) assert(b->tick-previous==9);
            previous=b->tick;
            hits++;
            if(mode==1 && q->vy) assert(q->vy==-32000 && recoil==24000*dir);
        }
        int before=b->tick;
        advance_tech(p);
        if(b->tick>before+1 && before>=70) seen=b->tick-before-1;
    }
    assert(calls<260);
    if(mode) {
        assert(hits==(key==1?8:10) && !seen);
        assert(q->fallLock==(mode==1));
    } else assert(!hits && seen==(key==1?34:45));
    printf("key=%d mode=%d dir=%d hits=%d skipped=%d\n",key,mode,dir,hits,seen);
}

int main(void) {
    Actor *p=game.p;
    p->fighter=53;
    assert(switch_bank(p,0));
    for(int dir=-1;dir<=1;dir+=2) for(int mode=0;mode<3;mode++)
        for(int key=1;key<=3;key+=2) pulse(key,mode,dir);
    return 0;
}
