#define main roster_main
#include "test_roster.c"
#undef main

// Sweep the actual Naruto Kid vs Sasuke Kid pairing, including close
// contact and a clean miss. No controller changes during a technique.
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    decode(q,stdin);
    decode(p,stdin);
    for(int id=1;id<=11;id++) decode(q,stdin);
    q->fighter=11;
    assert(switch_bank(p,0) && switch_bank(q,0));
    int complete[2]={0};
    for(int d=-1;d<=1;d+=2) for(int gap=110;gap<=320;gap+=10) {
        reset(d,gap);
        Book *b=&p->book;
        b->current=b->pauseLeft=0;
        assert(start_tech(p,8,d)==1);
        int mask=0;
        for(int t=0;t<450;t++) {
            update(&m,(int[]){0,0},(int[]){0,0});
            if(b->helperHit>=3111 && b->helperHit<=3113) mask|=1<<(b->helperHit-3111);
            if(b->contactState==3104) mask|=8;
        }
        int damage=10000-q->hp;
        if(mask==15) complete[d>0]++;
        printf("side %d gap %d mask %d damage %d combo %d\n",d,gap,mask,damage,p->combo);
        assert(!b->current && !p->y && !q->y);
        if(gap<=280) assert(mask==15 && damage==300);
        if(gap>=140 && gap<=280) assert(p->combo==5);
        if(gap>=300) assert(!mask && !damage);
    }
    assert(complete[0]==complete[1]);
    printf("full route per side %d\n",complete[0]);
}
