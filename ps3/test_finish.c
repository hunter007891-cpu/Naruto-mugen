// Input tests use the installed data and the port's actual update loop.
#define main roster_main
#include "test_roster.c"
#undef main
// State 2420 can exit without MoveContact only after helper 2405
// (currently in state 2425) expires. Verify the adjacent ticks directly.
static void test_timeout(Actor *a) {
    Book *b=&a->book;
    for(int button=0;button<=2;button++) {
        reset(1,320);
        int slot=0;
        for(int j=0;j<b->count;j++) if(b->list[j].id==2420) slot=j+1;
        assert(slot);
        b->current=slot;b->tick=19;
        b->helperHit=b->helperType=b->contactState=0;
        assert(!branch_attack(a,button,1));
        b->tick++;
        assert(branch_attack(a,button,1)==(button!=1));
        Technique *next=tech_current(b);
        assert(next && next->id==(button==2?2430:button?2420:2220));
    }
}

int main(void) {
    Menu m={.mode=TRAINING,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    game.life=10000;
    FILE *f=fopen("controllers.bin","rb");assert(f);
    puts("slot\tside\tcase\tgap\tframes\tdamage\tdebit\ttarget_debit\tfinisher\tbound\treleased");
    for(int id=0;id<134;id++) {
        decode(a,stdin);
        if(id!=47 && id!=82 && id!=48 && id!=93)continue;
        a->fighter=id;assert(switch_bank(a,0));
        assert(!fseek(f,id*sizeof a->rules,SEEK_SET) && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
        for(int dir=-1;dir<=1;dir+=2) for(int k=0;k<(id==48?5:id==47?2:id==82?1:3);k++) for(int gap=160;gap<=760;gap+=120) {
            reset(dir,gap);
            Book *b=&a->book;
            b->current=b->previous=b->tick=b->pauseLeft=0;
            memset(b->input,0,sizeof b->input);
            int debit=0,damage=0,finish=0,bound=0,release=0,t=0;
            int power=(id==48 && k==1)?2500:3000;
            a->power=power;q->power=5000;
            if(id==93) {action(a,JUMP);a->y=-60;a->subY=-60000;a->vy=-5000;}
            if(id==48 && k==3)m.training=1;else m.training=0;
            for(;t<1150;t++) {
                int key=0,held=0;
                if(id==47 || id==82) {
                    int d=id==47 && !k?(dir>0?LEFT:RIGHT):DOWN;
                    if(!t)held=DOWN;
                    if(t==1)held=DOWN|d;
                    if(t==2){key=id==47?HELP:OK;held=d|key;}
                } else if(id==48) {
                    if(!t) key=RANDOM;
                    if(!t || (k!=2 && (k!=4 || b->tick<299)))held=DOWN|RANDOM;
                } else {
                    Technique *move=tech_current(b);
                    if(!t || (move && move->id!=2620 && b->helperHit))key=held=(int[]){OK,RANDOM,HELP}[k];
                }
                update(&m,(int[]){key,0},(int[]){held,0});
                Technique *move=tech_current(b);
                if(id==47 || id==82) {
                    if(t<2)continue;
                    if(t==2)assert(move && move->id==(id==82?3000:k?3200:1500));
                } else if(!t)assert(move && move->id==(id==48?18100:2600));
                if(move && id==48 && b->tick>=700 && !finish)finish=t;
                if(move && id==93 && move->id==2620 && !finish)finish=t;
                if(b->capture)bound++;
                if(bound && !b->capture && !release)release=t;
                if(q->hp<10000)damage=10000-q->hp;
                if(power-a->power>debit)debit=power-a->power;
                if(!move && !a->back.tick && !a->y && !a->vy && !q->y && !q->vy && !q->freeze && q->state!=HURT)break;
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,dir,k,gap,t,damage,debit,5000-q->power,finish,bound,release);
            assert(!b->capture && t<1150);
            if(id==47 && !k) {
                assert(damage==180 && debit==1000 && bound==20+65 && release);
            } else if(id==47) {
                assert(debit==3000 && damage==(gap<=400?80:0));
            } else if(id==48) {
                // The training guard can break. Losing contact or releasing
                // before the window must not cause a second chakra debit.
                int second=k==0 || k==3;
                assert(damage>0 && finish==(second?300:0));
                assert(debit==(second?3000:2500) && 5000-q->power==(second?1000:0));
            } else if(id==82) {
                assert(debit==2000 && damage==28*10);
            } else if(gap<=280) {
                assert(finish && bound==21 && release && damage==100);
            } else assert(!finish && !bound && !damage);
        }
        if(id==93)test_timeout(a);
    }
    fclose(f);
}
