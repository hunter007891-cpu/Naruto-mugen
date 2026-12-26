// Play actual inputs against a neutral target. Source-zero routes are
// CMD starters, not ChangeStates from the previous character's attack.
#define main roster_main
#include "test_roster.c"
#undef main

int main(void) {
    Menu m={.mode=TRAINING,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    game.life=10000;
    FILE *f=fopen("controllers.bin","rb");assert(f);
    puts("slot\tbutton\tside\tgap\tstarter\tcontact\tchain\tend");
    for(int id=0;id<134;id++) {
        decode(a,stdin);
        if(id!=23 && id!=93) continue;
        a->fighter=id;assert(switch_bank(a,0));
        assert(!fseek(f,id*sizeof a->rules,SEEK_SET) && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
        for(int side=-1;side<=1;side+=2) for(int k=0;k<6;k++) for(int gap=120;gap<=600;gap+=40) {
            reset(side,gap);
            Book *b=&a->book;b->current=b->previous=b->tick=b->pauseLeft=0;
            memset(b->input,0,sizeof b->input);
            int btn=(int[]){OK,RANDOM,HELP}[k%3],first=0,chain=0,end=0,hit=0;
            if(k>=3) {action(a,JUMP);a->y=-60;a->subY=-60000;a->vy=-5000;}
            for(int t=0;t<180;t++) {
                int key=!t?btn:!chain && b->helperHit?(k==2?OK:btn):0;
                update(&m,(int[]){key,0},(int[]){key,0});
                Technique *move=tech_current(b);
                int j=move_index(a->state);
                int state=move?move->id:j>=0?a->motion.attack[j]:0;
                if(!t)first=state;
                if(state && state!=first)chain=state;
                if(q->hp<10000)hit=1;
                if(!state && !a->vy && !a->y) {end=t+1;break;}
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,k,side,gap,first,hit,chain,end);
            assert(first && end);
            if(id==93)assert(first==(k>=3?2600:2200+100*k));
        }
    }
    fclose(f);
}
