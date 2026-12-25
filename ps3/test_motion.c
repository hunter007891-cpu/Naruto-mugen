// Exercise the normal input path rather than entering a move by state number.
// stdin contains one decoded sequence of profiles 0..133 from check_roster.py.
#define main roster_main
#include "test_roster.c"
#undef main

int main(void) {
    Menu menu={.mode=TRAINING,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
#if defined(TEST_SUMMONS)
    struct { int id, state, relative, button, hold; } trials[]={
        {6,3000,0,OK,0},{24,1200,1,OK,0},{41,1100,-1,OK,0},{70,1100,-1,OK,0},
        {82,1100,-1,OK,0},{108,1400,1,HELP,0},{113,1500,-1,HELP,0},{116,1200,1,OK,0}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo\tpeakLive\tattackTicks\tfirstSpawn\tend");
#elif defined(TEST_WINDOWS)
    struct { int id, state, relative, button, hold; } trials[]={
        {60,1000,1,OK,0},{99,1000,1,OK,0},{81,1100,-1,OK,0},
        {103,2000,1,RANDOM,0},{96,1800,0,HELP,0},{31,3100,0,HELP,0}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo\tlaunch\tend");
#elif defined(TEST_IMPACT)
    struct { int id, state, relative, button, hold; } trials[]={
        {11,1000,1,OK,0},{12,17000,1,OK,0},{13,1000,1,OK,0},
        {14,17000,1,OK,0},{15,1000,1,OK,0},{16,1000,1,OK,0},
        {17,1000,1,OK,0},{18,1000,1,OK,0},{20,1000,1,OK,0},{21,1000,1,OK,0}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo\tlaunch\tend\tcolor\tbound");
#elif defined(TEST_PULSE)
    struct { int id, state, relative, button, hold; } trials[]={
        {53,1000,1,OK,0}, {53,1400,1,HELP,0},
        {59,1100,-1,OK,0}, {97,1100,-1,OK,0},
        {105,1100,-1,OK,0}, {129,3494,-1,OK,0}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo\tlaunch\tend");
#elif defined(TEST_PROJECTILE)
    struct { int id, state, relative, button, hold; } trials[]={
        {8,1200,1,RANDOM,0}, {56,3100,0,RANDOM,0}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo");
#elif defined(TEST_CAPTURE)
    struct { int id, state, relative, button, hold; } trials[]={
        {7,1300,1,RANDOM,0}, {7,17300,0,OK,0},
        {12,18100,0,RANDOM,0}, {14,18100,0,RANDOM,0}, {16,3100,0,RANDOM,0},
        {19,1000,1,OK,0}, {19,1000,1,OK,80}, {55,1400,0,OK,0},
        {69,3100,0,RANDOM,0}, {85,1100,-1,OK,0}, {106,3200,0,HELP,0}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo\thold");
#else
    struct { int id, state, relative, button, hold; } trials[]={
        {8,1300,-1,RANDOM}, {19,1200,1,RANDOM},
        {55,1215,1,RANDOM}, {55,1100,-1,OK}
    };
    puts("actor\tstate\ttarget\tdir\tgap\tentered\tdamage\tcombo");
#endif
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
#ifdef TEST_SUMMONS
                int live=0,attacks=0,spawn=-1,finish=0;
                b->seed=9+i*123+gap;
#endif
#ifdef TEST_IMPACT
                int color=0,bound=0;
                memset(b->impacts.live,0,sizeof b->impacts.live);
#endif
#if defined(TEST_PULSE) || defined(TEST_IMPACT) || defined(TEST_WINDOWS)
                int launch=0,end=0;
#endif
                for(int t=0;t<850;t++) {
                    int key=t==7?trials[n].button:0;
                    int held=trials[n].relative ?
                        (t<3?DOWN:t<5?DOWN|side:t<7?side:t<13?side|trials[n].button:t<trials[n].hold?trials[n].button:0)
                        : (t<13?DOWN|key:0);
                    update(&menu,(int[]){key,0},(int[]){held,0});
                    Technique *m=tech_current(b);
                    if(m && m->id==trials[n].state) entered=1;
#if defined(TEST_PULSE) || defined(TEST_IMPACT) || defined(TEST_WINDOWS)
                    if(q->fallLock && q->vy<0) launch=1;
                    if(entered && !m && !end) end=t;
#endif
#ifdef TEST_IMPACT
                    if(q->tint.fx.time) color++;
                    for(int j=0;j<IMPACT_LIVE;j++)
                        if(b->impacts.live[j].ref && b->impacts.live[j].id) bound++;
#endif
#ifdef TEST_SUMMONS
                    int count=0;
                    for(int k=0;k<LIVE_PARTS;k++) {
                        struct FreeShot *f=b->freeShot+k;
                        if(!f->move) continue;
                        Part *a=b->list[f->move-1].part+f->part;
                        if(a->kind<TEMPLATE || a->kind==SMOKE) continue;
                        if(spawn<0) spawn=b->tick;
                        count++;
                        if(a->attack) attacks++;
                    }
                    if(count>live) live=count;
                    if(!m && entered && !finish) finish=t;
#endif
                    if(p->combo>peak) peak=p->combo;
                }
#ifdef TEST_SUMMONS
                // Surviving helpers can land another hit on tick 850.
                // Check that the caster has recovered before clearing P2's
                // active hit pause and the entire helper pool at round end.
                if(b->current || b->capture || (id==6 && q->freeze)) {
                    fprintf(stderr,"stuck actor=%d target=%d dir=%d gap=%d tick=%d freeze=%d\n",id,i,d,gap,b->tick,q->freeze);
                    return 1;
                }
                game.endTick=0;
                round_end();
                for(int k=0;k<LIVE_PARTS;k++) assert(!b->freeShot[k].move);
                game.endTick=0;
#endif
                assert(!b->current && !b->capture && !q->freeze);
                printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d",id,trials[n].state,i,d,gap,entered,10000-q->hp,peak);
#if defined(TEST_PULSE) || defined(TEST_IMPACT) || defined(TEST_WINDOWS)
                assert(entered && end);
                printf("\t%d\t%d",launch,end);
#endif
#ifdef TEST_IMPACT
                assert(!q->tint.fx.time);
                for(int j=0;j<IMPACT_LIVE;j++) assert(!b->impacts.live[j].ref);
                printf("\t%d\t%d",color,bound);
#endif
#ifdef TEST_CAPTURE
                printf("\t%d",trials[n].hold);
#endif
#ifdef TEST_SUMMONS
                assert(entered && finish && live && spawn>=0);
                printf("\t%d\t%d\t%d\t%d",live,attacks,spawn,finish);
#endif
                putchar('\n');
            }
        }
    }
}
