// Exercise actual edge input through update, including mirrored directions.
// A route only gets another button after the port reports contact.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Menu m={.mode=TRAINING,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    game.life=10000;
    FILE *f=fopen("controllers.bin","rb");assert(f);
    puts("slot\tsequence\tside\tgap\tfirst\tsecond\tthird\tfourth\tdamage\tend");
    for(int id=0;id<134;id++) {
        decode(a,stdin);
        if(id!=48 && id!=93) continue;
        a->fighter=id;assert(switch_bank(a,0));
        assert(!fseek(f,id*sizeof a->rules,SEEK_SET) && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
        int btn[]={OK,RANDOM,HELP},special[]={1,2,4,5,6,7,9};
        for(int side=-1;side<=1;side+=2) for(int k=0;k<(id==48?37:30);k++) for(int gap=80;gap<=560;gap+=40) {
            reset(side,gap);
            Book *b=&a->book;b->current=b->previous=b->tick=b->pauseLeft=0;
            memset(b->input,0,sizeof b->input);
            int states[4]={0},index=0,end=0,armed=1;
            if(k>=27 && k<30) {action(a,JUMP);a->y=-60;a->subY=-60000;a->vy=-5000;}
            for(int t=0;t<850;t++) {
                int key=0,held=0;
                if(k>=30) {
                    int s=special[k-30],dir=s>=7?DOWN:((s<=3)==(side>0)?RIGHT:LEFT);
                    if(t==0)held=DOWN;
                    if(t==1)held=DOWN|dir;
                    if(t==2) {key=btn[(s-1)%3];held=dir|key;}
                } else if(armed && (index<3 || (index==3 && states[2]==2420 && b->tick>=16)) && (!index || b->helperHit || b->contactState)) {
                    held=key=btn[k>=27?k-27:k/(index==0?9:index==1?3:1)%3];
                    armed=0;
                }
                update(&m,(int[]){key,0},(int[]){held,0});
                Technique *move=tech_current(b);
                if(move && index<4 && (!index || states[index-1]!=move->id)) {
                    states[index++]=move->id;armed=1;
                }
                if(t>=2 && !move && !a->vy && !a->y) {end=t+1;break;}
            }
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,k,side,gap,states[0],states[1],states[2],states[3],10000-q->hp,end);
            assert(states[0] && end);
            if(k<30)assert(states[0]==(id==93?2000:15000)+(k>=27?600:200+100*(k/9)));
            else assert((states[0]==(int[]){17000,17200,1100,17300,17500,18000,18200}[k-30]));
        }
    }
    fclose(f);
}
