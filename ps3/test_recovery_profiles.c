// Isolate the defender's common states. This fixture starts at a known
// fall age and deliberately bypasses the initial hit and its trajectory.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Actor *p=game.p,*q=p+1;
    decode(q,stdin);decode(p,stdin);
    p->fighter=0;assert(switch_bank(p,0));
    const int keys[]={OK|RANDOM,OK|HELP,RANDOM|HELP,PREV|NEXT,PREV|FAST_RIGHT,NEXT|FAST_RIGHT};
    int profiles=0,checks=0;
    puts("profile\tmask\tnear_frames\tair_frames\tcommands_checked");
    for(int i=0;i<139;i++) {
        if(i>0 && i<134) decode(q,stdin);
        q->fighter=i<134?i:i==138?110:117;
        assert(switch_bank(q,i<134?0:i));
        PoseSet *s=&q->poses;
        if(s->recoverMask) profiles++;
        int before=checks;
        for(int side=-1;side<=1;side+=2) for(int low=0;low<=1;low++) for(int k=0;k<6;k++) {
            reset(side,240);
            q->y=low?-50:-260;q->subY=q->y*1000;q->vy=6000;
            action(q,HURT);q->elapsed=40;
            arm_recovery(p,q,415);
            int entered=recovery_tick(q,keys[k],keys[k]);
            assert(entered==!!(s->recoverMask&(1<<k)));
            if(!entered) continue;
            assert(q->recoverState==(low?5200:5210));
            int protected=0;
            for(int t=0;t<80 && q->recoverState;t++) {
                if(recovering_safe(q)) {
                    Frame *frame=stance(q);
                    assert(frame && frame->w>0 && frame->h>0);
                    assert(frame->offset+4u*frame->w*frame->h<=sizeof s->pixels);
                    protected++;
                }
                recovery_tick(q,0,0);
            }
            assert(!q->recoverState && !q->recoverAfter && !q->fallLock);
            assert(low?protected>0:protected==15);
            checks++;
        }
        printf("%d\t%d\t%d\t%d\t%d\n",i,s->recoverMask,s->count[RECOVER_LOW],
               s->count[RECOVER_AIR],checks-before);
    }
    assert(profiles==105 && checks>0);
}
