// Same Naruto Kid sequence as test_clone_window with a human-controlled
// second pad. Test active escapes at the first legal age and held inputs.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Actor *p=game.p,*q=p+1;
    Menu menu={.screen=FIGHT,.mode=VERSUS};
    decode(q,stdin);decode(p,stdin);
    for(int i=1;i<=11;i++) decode(q,stdin);
    p->fighter=0;q->fighter=11;
    assert(switch_bank(p,0) && switch_bank(q,0));
    FILE *f=fopen("controllers.bin","rb");assert(f);
    assert(fread(p->rules,1,sizeof p->rules,f)==sizeof p->rules);fclose(f);
    game.life=10000;
    puts("side\tcase\tdelay\tstart\tpressed\tescape\tfirstDamage\tdamage");
    for(int side=-1;side<=1;side+=2) for(int c=0;c<3;c++) for(int delay=0;delay<18;delay++) {
        reset(side,120);p->book.current=p->book.pauseLeft=0;
        assert(bind_pc_inputs(p,0));
        int when=0,escaped=0,first=0,start=0,life=0,contact=0;
        int forward=side==1?RIGHT:LEFT;
        for(int t=0;t<360;t++) {
            int h=(t==0 || t==15)?HELP:0,k=0;
            if(!contact && p->book.helperHit==415) contact=t;
            if(contact && !start) {
                int dt=t-contact-delay;
                if(dt>=0 && dt<=2) h=dt==0?DOWN:dt==1?DOWN|forward:forward|OK;
            }
            if(c && !when && q->recoverAfter && !game.hitstop && !p->book.pauseLeft &&
               q->elapsed==(c==1?39:40)) {when=t;k=OK|RANDOM;}
            update(&menu,(int[]){h&(OK|HELP),k},(int[]){h,k});
            if(!start && p->book.current && tech_current(&p->book)->id==1000) {start=t;life=q->hp;}
            if(q->recoverState && !escaped) escaped=t;
            if(start && !first && q->hp<life) first=t;
        }
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",side,c,delay,start,when,escaped,first,life-q->hp);
        assert(start && (!c || when) && !!escaped==(c==2));
        if(c==2) assert(when==escaped && (!first || first>=escaped+15));
        else assert(first && q->hp<life);
    }
}
