#define main roster_main
#include "test_roster.c"
#undef main

int main(void) {
    Menu m={.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    decode(q,stdin);decode(a,stdin);
    for(int id=1;id<=11;id++) decode(q,stdin);
    q->fighter=11;
    assert(switch_bank(a,0) && switch_bank(q,0));
    FILE *f=fopen("controllers.bin","rb");
    assert(f && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
    fclose(f);
    f=fopen("y3","rb");assert(f);
    int camera[14];for(int i=0;i<14;i++) camera[i]=word(f,4);
    fclose(f);
    // Optional per-tick evidence. Keep stdout identical for version comparisons.
    const char *file=getenv("TRACE_RASENGAN");
    FILE *trace=file?fopen(file,"w"):NULL;
    assert(!file || trace);
    if(trace) fprintf(trace,"delay\ttick\thitstop\tattacker_tick\tdefender_age\tfreeze\tx\ty\tvy\tstate\thp\tdamage\tcombo\n");
    puts("training\tstage\tapproach\tdelay\tgap\tstart\tdamage\tfirst\tpeak\trecovered");
    for(int mode=0;mode<=1;mode++) for(int arena=0;arena<=1;arena++)
    for(int walk=0;walk<=1;walk++) for(int delay=0;delay<18;delay++) {
        m.mode=mode?TRAINING:VERSUS;m.infinitePower=mode;
        memset(&game.stage,0,sizeof game.stage);
        if(arena) memcpy(&game.stage,camera,sizeof camera);
        game.life=10000;
        reset(1,120);a->book.current=a->book.pauseLeft=0;
        assert(bind_pc_inputs(a,0));
        if(walk) {
            a->x=640+camera[12];q->x=640+camera[13];
            for(int t=0;t<52;t++) update(&m,(int[]){t?0:RIGHT,0},(int[]){t<43?RIGHT:0,0});
        }
        int gap=q->x-a->x,first=0,peak=0,start=0,life=0,contactTime=0,recovered=0;
        for(int t=0;t<360;t++) {
            int h=(t==0 || t==15)?HELP:0;
            if(!contactTime && a->book.helperHit==415) contactTime=t;
            if(contactTime && !start) {
                int dt=t-contactTime-delay;
                if(dt>=0 && dt<=2) h=dt==0?DOWN:dt==1?DOWN|RIGHT:RIGHT|OK;
            }
            int hp=q->hp;
            update(&m,(int[]){h&(OK|HELP),0},(int[]){h,0});
            if(!start && a->book.current && tech_current(&a->book)->id==1000) {start=t;life=q->hp;}
            if(trace && !mode && arena && !walk && (delay==0 || delay==17))
                fprintf(trace,"%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                        delay,t,game.hitstop,a->book.tick,q->elapsed,q->freeze,q->x,q->y,
                        q->vy,q->state,q->hp,hp-q->hp,a->combo);
            if(start && !first && q->state!=HURT) recovered=1;
            if(start && q->hp<life) {
                if(!first) first=t-start;
                if(a->combo>peak) peak=a->combo;
            }
        }
        // Peak and recovery before first damage
        // are separate measurements. No recovery input from P2.
        int extra=(delay>=13)+(delay>=16);
        assert(start && first && !recovered && peak==11+extra && life-q->hp==88+8*extra);
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",mode,arena,walk,delay,gap,start,start?life-q->hp:0,first,peak,recovered);
    }
    if(trace) assert(!fclose(trace));
}
