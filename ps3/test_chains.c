// Run real input and hitstop through update(), with the original AIR data.
#define main roster_main
#include "test_roster.c"
#undef main
int main(int argc,char **argv) {
    int guard=argc>1 && !strcmp(argv[1],"guard");
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *a=game.p;
    FILE *tech=fopen("tech.bin","rb"),*links=fopen("cancel.bin","rb"),*ctrl=fopen("controllers.bin","rb");
    assert(tech && links && ctrl);
    decode(a+1,stdin);
    puts("id\tstart\ttarget\tside\tentered_gap\thit_gap\tcontinuous_gap");
    for(int id=0;id<134;id++) {
        Book *b=&a->book;
        decode(a,stdin);a->fighter=id;
        memset(b,0,offsetof(Book,bytes));
        assert(load_book(b,tech,id) && fread(b->gates,1,640,links)==640);
        assert(fread(a->rules,1,sizeof a->rules,ctrl)==sizeof a->rules);
        if(!ctrl_u16(b->gates)) continue;
        for(int j=0;j<b->count;j++) for(int btn=0;btn<3;btn++) for(int d=-1;d<=1;d+=2) {
            Technique *move=b->list+j;
            if(move->key>9) continue;
            int key=move->key,entered=0,landed=0,continuous=0;
            int buttons[]={0,OK,RANDOM,HELP,OK,RANDOM,HELP,RANDOM|OK,RANDOM|HELP,OK|HELP};
            int side=((key>=4 && key<=6)?-d:d)>0?RIGHT:LEFT;
            for(int gap=100;gap<=380 && !continuous;gap+=40) {
                reset(d,gap);
                b->pauseLeft=b->current=b->previous=0; b->seed=id+1;
                memset(b->input,0,sizeof b->input);
                int seq=0,broken=0,started=0;
                for(int t=0;t<200;t++) {
                    int k=t?0:(int[]){OK,RANDOM,HELP}[btn],h=0;
                    if(!seq && b->contactType && !b->current) seq=1;
                    if(seq==1) h=DOWN;
                    if(seq==2) h=DOWN|side;
                    if(seq==3) {h=side;k=buttons[key];}
                    if(seq) seq++;
                    update(&m,(int[]){k,0},(int[]){h|k,guard && seq?BACK:0});
                    if(seq && a[1].state!=HURT) broken=1;
                    if(b->current==j+1) {
                        if(!entered) entered=gap;
                        started=1;
                    }
                    int hit=0,live=0;
                    if(b->current==j+1)
                        for(int n=0;n<move->count;n++) hit|=b->counts[n]>0;
                    // A contact helper now owns its hit history immediately
                    // after spawning, even after the body recovers.
                    if(started) for(int n=0;n<LIVE_PARTS;n++) {
                        const struct FreeShot *f=b->freeShot+n;
                        if(f->move==j+1 && (move->part[f->part].attack&CONTACT_FOLLOW)) {
                            live=1;hit|=f->count>0;
                        }
                    }
                    if(hit) {
                        if(!landed) landed=gap;
                        if(!broken && a->combo>=2 && !a[1].guards) continuous=gap;
                    }
                    if(continuous || (landed==gap) || (!live && !b->current && a->state==IDLE)) break;
                }
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,btn,move->id,d,entered,landed,continuous);
        }
    }
    fclose(tech);fclose(links);fclose(ctrl);
}
