// Feed actual pad edges, AIR boxes, hitstop and meter through fight.c.
#define main roster_main
#include "test_roster.c"
#undef main
enum { HIT, LOW_POWER, BLOCK, MISS, NO_PRESS };
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    Book *b=&a->book;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    decode(a,stdin);a->fighter=0;assert(switch_bank(a,0));
#ifdef VS_SASUKE
    for(int id=1;id<=11;id++) decode(q,stdin);
    q->fighter=11;
    assert(switch_bank(q,0));
#endif
    FILE *f=fopen("controllers.bin","rb");
    assert(f && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
    fclose(f);
    int errors=0;
    puts("side\tgap\tcase\tsecond\thelperContact\tcommand\tstart\tpower\tresult");
    for(int d=-1;d<=1;d+=2) for(int gap=80;gap<=200;gap+=20)
    for(int mode=HIT;mode<=NO_PRESS;mode++) {
        // At closer distances the guard pose is outside the clone hitbox.
        if(mode==BLOCK && gap<160) continue;
#ifdef VS_SASUKE
        if(mode!=HIT) continue;
#endif
        reset(d,gap);
        b->current=b->pauseLeft=0;
        assert(bind_pc_inputs(a,0));
        int seq=0,again=0,accepted=0,side=d>0?RIGHT:LEFT;
        int helper=0,press=0,guard=0;
        for(int tick=0;tick<70;tick++) {
            int h=tick?0:HELP;
            if(!again && b->contactType && !b->current) {
                h=HELP;again=1;
            }
            if(b->current && tech_current(b)->id==410) {
                if(mode==MISS) q->x=a->x+d*700;
                if(mode==BLOCK) {guard=BACK;q->stun=0;action(q,GUARD);}
                if(!seq && (b->helperType || (mode==MISS && b->tick==9))) {
                    if(b->helperType) {assert(b->helperHit==415);helper=b->helperType;}
                    a->power=mode==LOW_POWER?499:500;
                    seq=1;
                }
            }
            if(seq) {
                h=seq==1?DOWN:seq==2?DOWN|side:seq==3?side|OK:0;
                if(mode==NO_PRESS) h=0;
                if(seq==3 && h) press=tick;
                seq++;
            }
            int stopped=game.hitstop>0;
            update(&m,(int[]){h&(OK|HELP),0},(int[]){h,guard});
            if(b->current && tech_current(b)->id==1000) {
                assert(!stopped && again && seq>=4 && !b->helperType);
                accepted=tick;break;
            }
            if(seq>24) break;
        }
        int ok=again && seq && helper==(mode==BLOCK?2:mode==MISS?0:1) &&
               (!!accepted==(mode==HIT)) && a->power==(mode==HIT?0:mode==LOW_POWER?499:500);
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%s\n",d,gap,mode,again,helper,press,accepted,a->power,ok?"ok":"fail");
        errors+=!ok;
        // Follow the accepted cancel until control returns. A successful
        // ChangeState alone is not evidence of the subsequent collision.
        if(accepted) {
            int life=q->hp,hit=0,recovered=0,chain=0,t=0,peak=0;
            for(;t<600;t++) {
                if(!hit && q->state!=HURT) recovered=1;
                update(&m,(int[]){0,0},(int[]){0,0});
                if(!hit && q->hp<life) {hit=t+1;chain=a->combo;}
                if(hit && a->combo>peak) peak=a->combo;
                if(!b->current && !game.hitstop && a->state==IDLE) break;
            }
            fprintf(stderr,"%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",d,gap,hit,life-q->hp,chain,recovered,t,peak);
            assert(t<600 && hit && peak>=chain);
        }
    }
    return errors!=0;
}
