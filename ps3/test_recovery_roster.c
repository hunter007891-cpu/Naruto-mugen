// Drive the clone by pad inputs, never place the defender in a hit state.
// Record misses separately. Do not move the target to force a collision.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Actor *p=game.p,*q=p+1;
    Menu m={.screen=FIGHT,.mode=VERSUS};
    decode(q,stdin);decode(p,stdin);
    p->fighter=0;
    assert(switch_bank(p,0));
    FILE *f=fopen("controllers.bin","rb");
    assert(f && fread(p->rules,1,sizeof p->rules,f)==sizeof p->rules);
    fclose(f);
    game.life=10000;
    puts("profile\tside\tgap\tcommand\tcontact\tarmed\tpressed\tentered\tprotected\tground");
    for(int i=0;i<139;i++) {
        if(i && i<134) decode(q,stdin);
        q->fighter=i<134?i:i==138?110:117;
        assert(switch_bank(q,i<134?0:i));
        for(int side=-1;side<=1;side+=2) for(int gap=80;gap<=160;gap+=40)
        for(int early=0;early<=1;early++) {
            reset(side,gap);
            p->book.current=p->book.pauseLeft=0;
            assert(bind_pc_inputs(p,0));
            int hit=0,armed=0,pressed=0,entered=0,safe=0,ground=0;
            int pair=(q->poses.recoverMask&1)?(OK|RANDOM):(PREV|NEXT);
            for(int t=0;t<220;t++) {
                int a=t==0||t==15?HELP:0,k=0;
                if(q->recoverAfter && !game.hitstop && !q->freeze && !pressed && q->elapsed>=40-early) {
                    pressed=q->elapsed;
                    k=pair;
                }
                update(&m,(int[]){a,k},(int[]){a,k});
                hit|=p->book.helperHit==415;
                if(q->recoverAfter) armed=q->recoverAfter;
                if(q->recoverState && !entered) entered=q->recoverState;
                safe+=recovering_safe(q);
                if(armed && !q->y && !q->vy && q->state==IDLE) {ground=t;break;}
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                   i,side,gap,40-early,hit,armed,pressed,entered,safe,ground);
            if(i>=122 && i<134) assert(!armed && !entered);
            if(!armed) continue;
            assert(armed==41 && pressed==40-early && ground);
            assert(early?(!entered && !safe):(entered==5210 && safe==15));
        }
    }
}
