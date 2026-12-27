// Exercise each installed AIR back walk, both facings, and directional jump release.
#define main roster_main
#include "test_roster.c"
#undef main

static void check(Actor *a,int id) {
    assert(load_poses(a,id));
    PoseSet *s=&a->poses;
    if(id==103) {
        Frame *idle=a->frames+a->first[IDLE];
        for(int j=0;j<2;j++) {
            int k=j?WALK_BACK:STEP;
            for(int t=0;t<s->count[k];t++) {
                Frame *f=s->frames+s->first[k]+t;
                assert(f->y+f->h==idle->y+idle->h);
            }
        }
    }
    assert(s->count[WALK_BACK] && s->jumpFwd>0 && s->jumpBack<0);
    for(int d=-1;d<=1;d+=2) {
        int back=d==1?LEFT:RIGHT,fwd=d==1?RIGHT:LEFT;
        reset(d,500);
        a->axis=a->subX=a->subY=a->tapTime=a->tap=a->airDash=0;
        for(int t=0;t<2*s->length[WALK_BACK];t++) {
            int x=a->x;
            advance(a,t?0:back,back,d);
            Frame *pose=stance(a);
            assert(a->state==WALK && !a->dash && !a->back.tick);
            assert(pose && a->pose==1+WALK_BACK && a->dir==d && (x-a->x)*d>0);
            if(pose->nh) {
                HurtPose target;
                assert(target_frame(a,&target)->nh==pose->nh);
                assert(!memcmp(pose->hurt,target.hurt,pose->nh*sizeof(Rect)));
            }
        }
        advance(a,fwd,fwd,d);
        assert(!a->dash && a->pose!=1+WALK_BACK && a->dir==d);
        for(int j=0;j<2;j++) {
            advance(a,0,0,d);
            int vx=d*(j?s->jumpFwd:s->jumpBack);
            int start=a->x*1000+a->subX;
            advance(a,UP,UP|(j?fwd:back),d);
            assert(a->takeoff==(j?1:-1));
            for(int t=1;t<=5;t++) {
                assert(a->state==JUMP && a->jumpTravel==vx);
                assert(a->x*1000+a->subX==start+t*vx);
                advance(a,0,0,d);
            }
            for(int t=0;t<180 && a->state==JUMP;t++) advance(a,0,0,d);
            assert(a->state==IDLE && !a->jumpTravel);
        }
        if(a->back.mode) {
            advance(a,back,back,d);advance(a,0,0,d);advance(a,back,back,d);
            assert(a->back.tick && a->pose!=WALK_BACK+1);
        }
    }
    printf("%d\t%d\t%d\t%d\t%d\t%d\n",id,s->count[WALK_BACK],s->length[WALK_BACK],
           s->jumpFwd,s->jumpBack,a->back.mode);
}
int main(void) {
    Actor *a=game.p;
    decode(a+1,stdin);
    puts("slot\tframes\tticks\tjump_fwd\tjump_back\tretreat_mode");
    for(int i=0;i<134;i++) {
        decode(a,stdin);
        a->fighter=i;
        check(a,i);
        if(i==117)for(int j=134;j<=137;j++)check(a,j);
        if(i==110)check(a,138);
    }
}
