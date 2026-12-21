// Exercise the normal input path rather than entering a move by state number.
// stdin contains one decoded sequence of profiles 0..133 from check_roster.py.
#define main roster_main
#include "test_roster.c"
#undef main

int main(void) {
    Menu menu={.mode=TRAINING,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    struct { int id, state, relative, button; } trials[]={
        {8,1300,-1,RANDOM}, {19,1200,1,RANDOM},
        {55,1215,1,RANDOM}, {55,1100,-1,OK}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo");
    for(unsigned n=0;n<sizeof trials/sizeof trials[0];n++) {
        rewind(stdin);
        int id=trials[n].id;
        for(int i=0;i<=id;i++) decode(p,stdin);
        p->fighter=id;
        assert(switch_bank(p,0));
        rewind(stdin);
        for(int i=0;i<134;i++) {
            decode(q,stdin); q->fighter=i;
            assert(switch_bank(q,0));
            for(int d=-1;d<=1;d+=2) for(int gap=200;gap<=600;gap+=200) {
                reset(d,gap);
                game.life=10000;
                int side=d*trials[n].relative>0?RIGHT:LEFT;
                Book *b=&p->book;
                b->previous=b->pauseLeft=b->current=0;
                memset(b->input,0,sizeof b->input);
                int peak=0,entered=0;
                for(int t=0;t<650;t++) {
                    int key=t==7?trials[n].button:0;
                    int held=t<3?DOWN:t<5?DOWN|side:t<7?side:t<13?side|trials[n].button:0;
                    update(&menu,(int[]){key,0},(int[]){held,0});
                    Technique *m=tech_current(b);
                    if(m && m->id==trials[n].state) entered=1;
                    if(p->combo>peak) peak=p->combo;
                }
                assert(!b->current && !b->capture && !q->freeze);
                printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,trials[n].state,i,d,gap,entered,10000-q->hp,peak);
            }
        }
    }
}
