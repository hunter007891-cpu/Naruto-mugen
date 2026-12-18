#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Actor *a=game.p;
    Menu m={.mode=VERSUS,.screen=FIGHT};
    decode(a+1,stdin);
    int poses[POSES]={0},success=0;
    for(int i=0;i<139;i++) {
        assert(load_poses(a,i));
        for(int k=0;k<POSES;k++) poses[k]+=a->poses.count[k]>0 && i<134;
    }
    for(int j=0;j<POSES;j++) printf("%d ",poses[j]);
    puts("AIR profiles per track");
    for(int i=0;i<134;i++) {
        decode(a,stdin);a->fighter=i;
        if(i==117 || i==110) {
            int buttons[]={OK,RANDOM,HELP,BACK,BACK};
            for(int j=i==117?0:4;j<(i==117?4:5);j++) {
                reset(1,240);
                assert(form_input(a,buttons[j]) && a->form==134+j && a->book.current);
                while(a->book.current) advance_tech(a);
                assert(a->power==(i==117?6000:8500));
                assert(form_input(a,BACK));
                for(int t=0;t<600 && a->form;t++) update(&m,(int[]){0,0},(int[]){0,0});
                assert(!a->form && !a->book.current);
                printf("form %d OK\n",134+j);
            }
        }
        if(i) continue;
        assert(switch_bank(a,0));
        FILE *ctrl=fopen("controllers.bin","rb");assert(ctrl && fread(a->rules,1,sizeof a->rules,ctrl)==sizeof a->rules);fclose(ctrl);
        for(int d=-1;d<=1;d+=2) {
            for(int gap=100;gap<400;gap+=10) {
                reset(d,gap);
                a->book.pauseLeft=a->book.current=a->book.previous=0;
                memset(a->book.input,0,sizeof a->book.input);
                int seq=0;
                for(int t=0;t<120;t++) {
                    int k=!t?HELP:0;
                    if(seq==0 && a->book.contactState==400) {k=HELP;seq=1;}
                    if(seq==1 && a->book.helperHit==415) {k=HELP;seq=2;}
                    update(&m,(int[]){k,0},(int[]){k,0});
                    if(seq==2 && a->book.contactState==420) {seq=3;break;}
                }
                if(seq==3) {printf("400 -> 410 -> helper 415 -> 420 hit at %d side %d\n",gap,d);success++;break;}
                if(gap%50==0) printf("gap %d got %d\n",gap,seq);
            }
        }
    }
    assert(success==2);
}
