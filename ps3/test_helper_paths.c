// Tests use release banks, CMD input sampling and the complete fight tick.
#define main roster_main
#include "test_roster.c"
#undef main

static void frame(Menu *m,int key,int held) {
    update(m,(int[]){key,0},(int[]){held,0});
}
int main(void) {
    const int trials[][4]={{23,3000,7,3000},{42,3200,9,3000},
        {63,1800,9,1500},{64,1300,4,1500},{65,238,5,1000},
        {81,230,14,0},{81,420,12,0},{81,320,13,0},{114,1100,4,1000},
        {117,1300,5,3000},{117,13002,5,1500},{122,3494,5,2000}};
    Actor *a=game.p,*q=a+1;
    Book *b=&a->book;
    Menu menu={.mode=TRAINING,.screen=FIGHT};
    decode(q,stdin);q->fighter=100;
    assert(switch_bank(q,0));
    FILE *ctrl=fopen("controllers.bin","rb");assert(ctrl);
    game.life=10000;
    puts("profile\tstate\tdir\tgap\tentered\tbalance\tmask\thits\tdamage\tlast\tend\tchain");
    int slot=-1;
    for(unsigned i=0;i<sizeof trials/sizeof *trials;i++) {
        int id=trials[i][0],state=trials[i][1],key=trials[i][2],form=state==13002?136:0;
        while(slot<id) {decode(a,stdin);slot++;}
        a->fighter=id;
        assert(switch_bank(a,form));
        assert(!fseek(ctrl,id*sizeof a->rules,SEEK_SET) && fread(a->rules,1,sizeof a->rules,ctrl)==sizeof a->rules);
        for(int d=-1;d<=1;d+=2) for(int gap=100;gap<=1700;gap+=50) {
            reset(d,gap);
            a->power=8000;
            b->tick=b->current=b->pauseLeft=b->previous=0;
            b->seed=1701;
            memset(b->input,0,sizeof b->input);
            int entered=0,end=0,chain=0,mask=0,hits=0,last=0,balance=0,seq=0;
            int side=d==1?LEFT:RIGHT,button=(int[]){OK,RANDOM,HELP}[(key-1)%3];
            for(int t=0;t<650;t++) {
                int edge=t==7?button:0;
                int held=key>6?(t<13?DOWN|edge:0):
                    t<3?DOWN:t<5?DOWN|side:t<7?side:t<13?side|button:0;
                if(key>=12) {
                    edge=t==2?OK:0;
                    if(seq==0 && b->contactState==200) {edge=state==320?RANDOM:HELP;seq++;}
                    if(seq==1 && state==320 && b->contactState==310) {edge=RANDOM;seq++;}
                    if(entered && seq==2 && state==320 && b->tick==14) {edge=RANDOM;seq++;}
                    if(seq==1 && b->contactState==410) {edge=state==230?OK:HELP;seq++;}
                    if(seq==2 && b->helperHit==498 && b->tick>=13) {edge=HELP;seq++;}
                    held=edge;
                }
                frame(&menu,edge,held);
                Technique *m=tech_current(b);
                if(m && m->id==state) {
                    if(!entered) {entered=t;balance=a->power;}
                    int h=0,index=0;
                    for(int j=0;j<m->count;j++) {
                        Part *s=m->part+j;
                        if(!s->attack) continue;
                        assert(index<30);
                        if(b->counts[j]) mask|=1<<index;
                        if((id==42 || (state==1300 && id==117)) && s->kind==1)
                            assert(s->start==30+65*index && s->period==4);
                        h+=b->counts[j];
                        index++;
                    }
                    if(h>hits) {hits=h;last=b->tick;}
                } else if(entered) {
                    if(m && m->id==430) {chain=m->id;continue;}
                    if(state==320 && move_index(a->state)>=0 && a->motion.attack[move_index(a->state)]==620) {
                        chain=620;continue;
                    }
                    end=t;
                    break;
                }
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                   form?form:id,state,d,gap,entered,balance,mask,hits,10000-q->hp,last,end,chain);
            if(key<=9) {
                assert(entered && balance==8000-trials[i][3]);
                if(id==42 || (state==1300 && id==117)) assert(end-entered==302 && mask==7);
            }
            if(key>=12 && gap<=200) {
                assert(entered && hits);
                if(state==420) assert(chain==430);
                if(state==320) assert(hits==3 && chain==620);
            }
            if(entered) assert(end);
        }
    }
    fclose(ctrl);
}
