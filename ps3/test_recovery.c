// Drive the installed defender through the original clone launch with a
// real pad sequence. Test both sides of CanRecover and both landing paths.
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
    assert(fread(p->rules,1,sizeof p->rules,f)==sizeof p->rules);
    fclose(f);
    game.life=10000;
    int pairs[]={OK|RANDOM,OK|HELP,RANDOM|HELP,PREV|NEXT,PREV|FAST_RIGHT,NEXT|FAST_RIGHT};
    puts("side\tinput\twindow\ttriggerAge\tstate\tprotected\tend");
    for(int side=-1;side<=1;side+=2) for(int c=0;c<6;c++) for(int w=0;w<5;w++) {
        reset(side,120);p->book.current=p->book.pauseLeft=0;
        assert(bind_pc_inputs(p,0));
        int when=0,entered=0,protected=0,end=0;
        for(int t=0;t<250;t++) {
            int a=(t==0 || t==15)?HELP:0,k=0;
            if(q->recoverAfter && !game.hitstop && !when && q->elapsed>=(w==0?39:40) &&
               (w!=2 || q->y>=-80)) {
                assert(q->recoverAfter==41);
                when=q->elapsed;
                k=w==3?OK:pairs[c];
            }
            int h=w==4 && q->recoverAfter?pairs[c]:k;
            if(w==4) k=0;
            update(&menu,(int[]){a,k},(int[]){a,h});
            if(q->recoverState && !entered) entered=q->recoverState;
            if(recovering_safe(q)) {
                HurtPose pose;
                assert(!target_frame(q,&pose)->nh);
                assert(stance(q));
                protected++;
            }
            if(when && !q->y && !q->vy && q->state==IDLE) {end=t;break;}
        }
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",side,c,w,when,entered,protected,end);
        assert(end && !q->recoverState && !q->recoverAfter && !q->fallLock);
        assert(entered==(w==1?5210:w==2?5200:0));
        if(w==1) assert(when==40 && protected==15);
        if(w==2) assert(protected>0);
    }
}
