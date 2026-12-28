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
        assert(!!s->recoverMask==(i<122 || i>=134));
        assert(s->recoverMask==((i==110 || i==138)?8:i==121?62:i>=122 && i<134?0:63));
        assert(s->recoverConst==(i==28 || i==40 || i==65 || i==102 || i==110 || i==114 || i==121 || i==138));
        assert(!!s->count[RECOVER_LOW_FX]==(i==1));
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
                if(!low && t==3) q->vx=side*10000;
                if(i==1 && q->recoverState!=5200) {
                    Frame *body=stance(q);
                    Frame *fx=pose_frame(s,low?RECOVER_LOW_FX:RECOVER_AIR_FX,q->poseTime-1);
                    assert(!!fx==(q->poseTime>=1) && body && body!=fx);
                    if(fx) assert(fx->offset+4u*fx->w*fx->h<=sizeof s->pixels);
                }
                recovery_tick(q,0,0);
                if(!low && t==3) {
                    assert(q->vx==side*(s->recoverConst?5000:8000));
                    assert(q->vy==(s->recoverConst?-15400:-11800));
                }
            }
            assert(!q->recoverState && !q->recoverAfter && !q->fallLock);
            assert(low?protected>0:protected==15);
            checks++;
        }
        printf("%d\t%d\t%d\t%d\t%d\n",i,s->recoverMask,s->count[RECOVER_LOW],
               s->count[RECOVER_AIR],checks-before);
    }
    assert(profiles==127 && checks==3004);
}
