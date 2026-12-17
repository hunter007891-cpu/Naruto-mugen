// Exercise the release data with the same input queue and contact code as the console.
#define main roster_test
#include "test_roster.c"
#undef main

static int connects(int dir,int gap,const char *route) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    int held[2]={0};
    Actor *a=game.p;
    reset(dir,gap);
    int step=0,key=0;
    for(int t=0;t<150;t++) {
        if(!t || (a->spent && !a->blocked && a->depth==step)) {
            if(t && !route[++step]) return a->combo>=step;
            key=route[step]=='X'?OK:route[step]=='Q'?RANDOM:HELP;
        }
        update(&m,(int[]){key,0},held);
        key=0;
        if(a->state==IDLE || a->depth>step || (step && game.p[1].state!=HURT)) return 0;
    }
    return 0;
}
int main(void) {
    decode(game.p+1,stdin);
    game.p[1].fighter=100;
    for(int i=0;i<135;i++) {
        int id=word(stdin,4);
        Actor *a=game.p;
        decode(a,stdin);
        a->fighter=id;
        adjust_size(a);
        printf("%d",id);
        for(int n=0;n<81;n++) {
            char route[5]={0};
            int code=n;
            for(int j=0;j<4;j++,code/=3) route[j]="XQT"[code%3];
            if((i<122 || i==134) && (route[0]==route[1] || route[1]==route[2] || route[2]==route[3])) continue;
            for(int length=4;length>=3;length--) {
                if(i>=122 && i<134 && strchr(route,'T')) continue;
                route[length]=0;
                if(length==3 && n>=27) break;
                for(int gap=100;gap<=680;gap+=20) {
                    if(connects(1,gap,route) && connects(-1,gap,route)) {
                        printf(" %s:%d",route,gap);
                        break;
                    }
                }
            }
        }
        puts("");
    }
    return 0;
}
