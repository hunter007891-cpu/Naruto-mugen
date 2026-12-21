#define main roster_main
#include "test_roster.c"
#undef main

static void start_back(Actor *p,int dir,int air,int delay) {
    p->axis=p->airDash=p->back.remaining=p->back.voice=p->back.fxAge[0]=p->back.fxAge[1]=0;
    p->x=0;p->y=air?-380:0;p->subY=p->y*1000;p->vy=p->subX=0;
    action(p,air?JUMP:IDLE);
    int key=dir>0?LEFT:RIGHT;
    advance(p,key,key,dir);
    assert(!p->back.tick);
    for(int t=1;t<delay;t++)advance(p,0,0,dir);
    advance(p,key,key,dir);
}
int main(void) {
    Actor *p=game.p;
    int supported=0;
    puts("profile\tair\tdir\tduration\tdistance\tminY\tfx\tsound");
    for(int i=0;i<134;i++) {
        decode(p,stdin);p->fighter=i;
        assert(switch_bank(p,0));
        assert(!switch_bank(p,i==117?138:134));
        if(!p->back.mode)continue;
        supported++;
        for(int air=0;air<2;air++) {
            int expectedDistance=0;
            for(int d=-1;d<=1;d+=2) {
                start_back(p,d,air,2);
                if(air && p->back.groundOnly) {assert(!p->back.tick);continue;}
                assert(p->back.tick==1 && p->dir==d);
                int start=p->x,t=0,peak=0;
                while(p->back.tick && t<100) {
                    Frame *f=stance(p);assert(f);
                    HurtPose check;
                    assert(target_frame(p,&check)->nh==f->nh);
                    advance(p,0,0,d);t++;
                    if(t<p->back.first)assert(p->x==start);
                    if(t==p->back.first) {
                        int speed=p->back.mode==1 && !air?p->back.groundX:p->back.burstX;
                        assert((p->x-start)*d==speed/1000);
                    }
                    for(int k=0;k<2;k++) if(p->back.fx[k].at==t) assert(p->back.fxAge[k]==1);
                    if(p->y<peak)peak=p->y;
                }
                assert(t<100 && (p->back.fxAge[0]!=0)==(p->back.fx[0].at>=0) && (p->back.voice!=0)==(p->back.samples>0));
                int distance=(start-p->x)*d;
                assert(distance>0 && (!expectedDistance || distance==expectedDistance));
                expectedDistance=distance;
                printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",i,air,d,t,distance,peak,p->back.fxAge[0],p->back.voice);
                start_back(p,d,0,11);
                assert(!p->back.tick);
                start_back(p,d,0,10);
                assert(p->back.tick);
                action(p,HURT);assert(!p->back.tick && !p->back.fxAge[0] && !p->back.fxAge[1]);
            }
        }
    }
    fprintf(stderr,"%d profiles validated, %zu bytes per actor\n",supported,sizeof(Actor));
    assert(supported>0);
}
