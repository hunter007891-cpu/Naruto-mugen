// Walk through normal commands from neutral. No direct entry, artificial
// damage or scripted helper contacts. P2 can walk into a stationary trap.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    Book *b=&a->book;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    game.life=10000;
    FILE *f=fopen("controllers.bin","rb");assert(f);
    puts("slot\tside\tgap\tfirst\tsecond\tthird\tsource\tcontact\tpress\ttarget\tdebit\tdamage\tend");
    int errors=0;
    for(int id=0;id<=52;id++) {
        decode(a,stdin);
        if(id!=41 && id!=49 && id!=51 && id!=52) continue;
        a->fighter=id;assert(switch_bank(a,0));
        assert(!fseek(f,id*sizeof a->rules,SEEK_SET) && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
        int origin=id==41?410:id==49?320:220,dest=id==49?1200:1000;
        for(int d=-1;d<=1;d+=2) {
            int success=0,stage=0;
            for(int gap=80;gap<=320 && !success;gap+=8) {
                reset(d,gap);
                b->current=b->pauseLeft=b->previous=0;
                memset(b->input,0,sizeof b->input);
                assert(bind_pc_inputs(a,id));
                int times[]={0,0,0},start=0,contact=0,phase=0,press=0,entry=0,life=0,energy=0,cost=0;
                for(int t=0;t<600;t++) {
                    Technique *move=tech_current(b);
                    int edge=0,held=0,walk=0,side=d>0?RIGHT:LEFT;
                    if(!t) edge=OK;
                    else if(!move && !start && b->contactType) {
                        if(b->contactState==200 && !times[1]) {
                            edge=id==41?HELP:OK;times[1]=t;
                        } else if(b->contactState==210 && !times[2] && (id!=51 || a->elapsed>=14)) {
                            edge=id==49?RANDOM:OK;times[2]=t;
                        }
                    }
                    if(move && move->id==origin) {
                        if(!start) start=t;
                        if(id==41 && b->tick>=4 && b->tick<10) walk=side;
                        if(b->helperType==1 && b->helperPart) {
                            if(!contact) contact=t;
                            int j=b->helperPart-1;
                            int age=part_age(b,move->part+j,j);
                            if(!phase && age>=(id==49?21:id==51?31:0)) phase=1;
                        }
                        if(phase && phase<=3) {
                            held=phase==1?DOWN:phase==2?DOWN|side:side;
                            if(phase==3) {edge=id==49?RANDOM:OK;press=t;energy=a->power;}
                            phase++;
                        }
                    }
                    update(&m,(int[]){edge,0},(int[]){held|edge,walk});
                    move=tech_current(b);
                    if(move && move->id==dest && !entry) {
                        assert(start && contact && press);
                        entry=t;life=q->hp;cost=energy-a->power;
                        assert(cost==move->cost);
                    }
                    if(t>0 && !move && a->state==IDLE && !game.hitstop) {
                        if(entry) {
                            assert(cost==1000 && life>q->hp);
                            printf("%d\t%d\t%d\t0\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                                   id,d,gap,times[1],times[2],start,contact,press,dest,cost,life-q->hp,t);
                            success=1;
                        }
                        break;
                    }
                    int reached=entry?6:press?5:contact?4:start?3:times[2]?2:times[1]?1:0;
                    if(reached>stage) stage=reached;
                }
            }
            if(!success) {fprintf(stderr,"slot %d side %d reached %d\n",id,d,stage);errors++;}
        }
    }
    fclose(f);
    return !!errors;
}
