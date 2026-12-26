// Input through the same CMD/controller and per-frame solver as fight.c.
#define main roster_main
#include "test_roster.c"
#undef main

int main(void) {
    Menu menu={.mode=TRAINING,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    Book *b=&p->book;
    decode(q,stdin);
    q->fighter=100;
    assert(switch_bank(q,0));
    FILE *ctrl=fopen("controllers.bin","rb");assert(ctrl);
    const int trials[][3]={{22,3200,7},{38,3200,9},{46,1400,6},{46,220,12},
        {51,410,12},{60,3000,7},{61,1000,4},{68,1500,6},{99,1100,4},{112,3100,8}};
    const int balances[]={7000,6000,8000,9000,9000,7000,8000,8000,8500,7000};
    game.life=10000;
    puts("actor\tstate\tdir\tgap\tstart\tpeak\tland\timpact\tend\tpower\tchain");
    int previous=-1;
    for(unsigned i=0;i<sizeof trials/sizeof trials[0];i++) {
        int id=trials[i][0],state=trials[i][1],key=trials[i][2];
        while(previous<id) {decode(p,stdin);previous++;}
        p->fighter=id;
        assert(switch_bank(p,0));
        assert(!fseek(ctrl,id*sizeof p->rules,SEEK_SET) && fread(p->rules,1,sizeof p->rules,ctrl)==sizeof p->rules);
        if(id==112) {
            reset(1,240);
            p->power=2499;
            assert(start_tech(p,key,1)<0 && p->power==2499);
            p->power=2500;
            assert(start_tech(p,key,1)==1 && p->power==500);
        }
        int hits[2]={0};
        for(int d=-1;d<=1;d+=2) for(int gap=120;gap<=800;gap+=40) {
            reset(d,gap);
            b->current=b->pauseLeft=b->previous=0;
            memset(b->input,0,sizeof b->input);
            int entered=0,peak=0,land=0,impact=0,end=0,power=0,seq=0;
            int button=(int[]){OK,RANDOM,HELP}[(key-1)%3],side=d>0?LEFT:RIGHT;
            for(int t=0;t<340;t++) {
                int tap=t==7?button:0;
                int held=key>6?(t<13?DOWN|tap:0):
                    t<3?DOWN:t<5?DOWN|side:t<7?side:t<13?side|button:0;
                if(key==12) {
                    tap=0;
                    if(t==2) tap=OK;
                    if(seq==0 && b->contactState==200) {tap=id==46?OK:HELP;seq++;}
                    if(id==46 && seq==1 && b->contactState==210) {tap=OK;seq++;}
                    if(impact && seq<3) {tap=HELP;seq=3;}
                    held=tap;
                }
                update(&menu,(int[]){tap,0},(int[]){held,0});
                Technique *m=tech_current(b);
                if(m && m->id==state) {
                    if(!entered) {entered=t;power=p->power;}
                    if(p->y<peak) peak=p->y;
                    if(!land && b->tick>=120) {land=t;assert(!p->y && !p->vy);}
                    if(!impact && b->contactState==state+1) {impact=t;assert(land);}
                } else if(entered) {
                    end=t;
                    if(key==12 && move_index(p->state)>=0) seq=p->motion.attack[move_index(p->state)];
                    break;
                }
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,state,d,gap,entered,peak,land,impact,end,power,seq);
            if(key<12 || gap<=200) assert(entered);
            if(entered) {
                assert(peak<0 && land>entered && land-entered<120 && end>land);
                assert(power==balances[i] && !p->y && !p->vy);
                if(impact) {
                    assert(impact>=land && q->hp<10000);
                    hits[d>0]++;
                }
            }
            if(key==12 && gap<=200) assert(impact && seq==(id==46?410:420));
        }
        assert(hits[0] && hits[0]==hits[1]);
    }
    fclose(ctrl);
    return 0;
}
