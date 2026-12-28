// Simulate both sides with installed AIR boxes and actual input processing.
// No stationary proxy. Keep running detached entities after caster recovery.
#define main roster_main
#include "test_roster.c"
#undef main

static void reset_trial(Actor *p) {
    Book *b=&p->book;
    b->current=b->previous=b->tick=b->pauseLeft=b->pending=b->mountButton=b->rideTime=0;
    b->prior=b->contactState=b->contactType=b->victimDamage=0;
    b->mist=(Mist){0};b->seed=1;
    memset(b->input,0,sizeof b->input);
    memset(b->impacts.live,0,sizeof b->impacts.live);
    memset(b->windows.live,0,sizeof b->windows.live);
    p->takeoff=p->airDash=p->axis=p->back.remaining=p->back.lastDir=0;
    assert(bind_pc_inputs(p,p->fighter));
}
int main(int argc,char **argv) {
    int response=argc==2 && !strcmp(argv[1],"--responses");
    int moving=argc==2 && !strcmp(argv[1],"--moving");
    assert(argc==1 || response || moving);
    Menu m={.screen=FIGHT,.mode=VERSUS};
    Actor *a=game.p,*q=a+1;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    game.life=10000;
    FILE *f=fopen("controllers.bin","rb");assert(f);
    assert(!fseek(f,100L*sizeof q->rules,SEEK_SET));
    assert(fread(q->rules,1,sizeof q->rules,f)==sizeof q->rules);
    rewind(f);
    int routes=0;
    if(response) puts("slot\tkey\tstate\tside\tgap\tentered\teffect\tvalue\tdamage");
    else if(moving) puts("slot\tkey\tstate\tside\tgap\tentered\tpattern\tfirst\tdamage\tend");
    else puts("slot\tkey\tstate\tside\tgap\tentered\tfirst\tend\tdamage\tdetached\tcapture");
    for(int i=0;i<134;i++) {
        decode(a,stdin);a->fighter=i;assert(switch_bank(a,0));
        assert(fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
        Book *b=&a->book;
        for(int j=0;j<b->count;j++) {
            Technique *move=b->list+j;
            int k=move->key;
            if(k>9) continue;
            assert(k>0);
            routes++;
            // Test conditions independently of raw damage. A reversal
            // needs an incoming hit, a heal needs missing HP.
            int reverse=-1,heal=0,status=0,mist=0;
            if(response) for(int h=0;h<move->count;h++) {
                Part *e=move->part+h;
                status|=!!(e->attack&STATUS_HIT);
                if(e->kind!=EVENT_TRACK) continue;
                heal|=e->near==HEAL_OP;
                mist|=e->near==MIST_OP;
                if(e->near==OVERRIDE_OP) reverse=e->start;
                if(e->near==REVERSE_OP) {
                    ArtFrame frame;
                    reverse=e->start;
                    while(reverse<e->start+e->duration &&
                          tech_frame(b,move->part,reverse,&frame,NULL) && !frame.n) reverse++;
                }
            }
            if(response && reverse<0 && !heal && !status && !mist) continue;
            if(moving) {
                static const int probe[][2]={{36,1300},{44,1400},{55,1800},{64,3000},
                    {70,1300},{73,1100},{80,1200},{93,3200},{103,1100}};
                int found=0;
                for(unsigned x=0;x<sizeof probe/sizeof *probe;x++)
                    found|=i==probe[x][0] && move->id==probe[x][1];
                if(!found) continue;
            }
            for(int pattern=0;pattern<(moving?12:1);pattern++)
            for(int side=-1;side<=1;side+=2)
            for(int gap=moving?40:80;gap<=1040;gap+=(response || moving)?40:80) {
                reset(side,gap);reset_trial(a);reset_trial(q);
                if(heal) a->hp=3000;
                int sent=0,effect=0;
                int button=(int[]){OK,RANDOM,HELP}[(k-1)%3];
                int turn=k>=7?DOWN:((k<=3)==(side>0)?RIGHT:LEFT);
                int first=0,end=0,entered=0,late=0,capture=0;
                for(int t=0;t<1500;t++) {
                    int edge=t==2?button:0;
                    int held=t==0?DOWN:t==1?DOWN|turn:t==2?turn|button:0;
                    int strike=!sent && reverse>=0 && b->current && !b->pauseLeft &&
                               b->tick>=reverse+1?OK:0;
                    sent|=strike;
                    int rival=strike;
                    if(moving) {
                        if(pattern==0) rival=side>0?LEFT:RIGHT;
                        else if(pattern==1) rival=DOWN;
                        else if(pattern==2) rival=side>0?RIGHT:LEFT;
                        else if(t>=10*(pattern-3) && (t-10*(pattern-3))%90==0)
                            rival=strike=UP;
                    }
                    update(&m,(int[]){edge,strike},(int[]){held,rival});
                    if(response) {
                        int value=heal?a->hp-3000:mist?mist_active(b):
                                  reverse>=0?!!b->reversed:q->state==HURT;
                        if(value>effect) effect=value;
                    }
                    if(!entered && b->current) entered=tech_current(b)->id;
                    if(b->capture || q->scriptedHit) capture=1;
                    if(!first && q->hp<10000) {first=t+1;late=!!end;}
                    if(t>=2 && !b->current) {
                        if(!end) end=t+1;
                        int live=0;
                        for(int h=0;h<LIVE_PARTS;h++) live|=b->freeShot[h].move;
                        if(!live) break;
                    }
                }
                if(moving) {
                    printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                           i,k,move->id,side,gap,entered,pattern,first,10000-q->hp,end);
                    continue;
                }
                if(response) {
                    const char *name=heal?"heal":mist?"mist":reverse>=0?"counter":"status";
                    printf("%d\t%d\t%d\t%d\t%d\t%d\t%s\t%d\t%d\n",i,k,move->id,side,gap,entered,name,effect,10000-q->hp);
                    continue;
                }
                printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",i,k,move->id,side,gap,entered,first,end,10000-q->hp,late,capture);
            }
        }
        fflush(stdout);
    }
    fclose(f);assert(routes==786);
}
