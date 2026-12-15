#include "fight.h"
#include <assert.h>
#include <stdio.h>
int main(void) {
    Menu m={.screen=FIGHT,.mode=VERSUS,.filled={1,1}};
    defaults(&m.cfg);
    int held[2]={0};
    game.second=1;
    game.time=600;
    for(int i=0;i<2;i++) {
        Actor *a=game.p+i;
        a->scale=3;a->hp=1000;a->x=400+i*80;
        a->frames[0]=(Frame){.time=16,.nh=1,.hurt={{-12,-48,12,0}}};
        a->frames[1]=(Frame){.time=16,.na=1,.attack={{10,-40,25,-15}}};
        for(int j=0;j<8;j++) a->count[j]=1;
        a->first[LIGHT]=a->active[LIGHT]=1;
    }
    assert(step_fight(&m,OK,0,held)==1);
    assert(game.p[1].hp==895);
    for(int i=0;i<22;i++) step_fight(&m,0,0,held);
    assert(game.p[1].hp==895);
    held[0]=BACK;
    assert(step_fight(&m,0,OK,held)==1);
    assert(game.p[0].hp==990);
    int t=game.time;
    step_fight(&m,START,0,held);
    assert(game.paused && game.time==t);
    step_fight(&m,SELECT,0,held);
    assert(m.screen==HOME);
    puts("AIR hit, single damage, mirrored guard, pause and exit OK");
}
