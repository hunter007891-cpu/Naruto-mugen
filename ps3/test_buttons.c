// Replay A/B/C transitions on the real hitstop frames, both facings.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Actor *a=game.p;
    Menu m={.mode=VERSUS,.screen=FIGHT};
    int keys[]={OK,RANDOM,HELP};
    FILE *ctrl=fopen("controllers.bin","rb");
    assert(ctrl);
    decode(a+1,stdin);
    puts("id\tbutton1\tbutton2\tface\tfirst_contact\tsecond_state\tsecond_hit_gap");
    for(int i=0;i<134;i++) {
        decode(a,stdin);a->fighter=i;
        assert(switch_bank(a,0));
        assert(fread(a->rules,1,sizeof a->rules,ctrl)==sizeof a->rules);
        for(int x=0;x<3;x++) for(int y=0;y<3;y++) for(int d=-1;d<=1;d+=2) {
            int first=0,next=0,hit=0;
            for(int gap=100;gap<=380 && !hit;gap+=20) {
                reset(d,gap);
                Book *b=&a->book;
                b->pauseLeft=b->current=b->previous=0;
                memset(b->input,0,sizeof b->input);
                int seq=0,source=0,hp=0;
                for(int t=0;t<150;t++) {
                    int k=!t?keys[x]:0;
                    if(!seq && b->contactType==2) {
                        source=b->contactState;
                        if(!first) first=source;
                        k=keys[y];seq=1;
                    }
                    update(&m,(int[]){k,0},(int[]){k,0});
                    int slot=move_index(a->state);
                    int state=b->current?tech_current(b)->id:slot<0?0:a->motion.attack[slot];
                    if(seq==1 && state && state!=source) {
                        next=state;seq=2;
                    }
                    if(seq==2 && hp>a[1].hp) {hit=gap;break;}
                    hp=a[1].hp;
                    if(!state) break;
                }
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\n",i,x,y,d,first,next,hit);
        }
    }
    fclose(ctrl);
}
