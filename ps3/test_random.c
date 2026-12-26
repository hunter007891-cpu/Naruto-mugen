#include "menu.h"
#include <assert.h>
#include <stdio.h>
// Both routes into Random, without reading a particular machine's mods.
int main(void) {
    for(int extras=0;extras<=27;extras+=27) {
        catalog.fighters=extras;
        catalog.maps=extras?MAP_LIMIT-BASE_MAPS:0;
        int seen[BASE_ROSTER+28]={0},maps[MAP_LIMIT]={0};
        for(int i=0;i<65536;i++) {
            Menu m={.mode=TRAINING,.screen=PICK,.seed=i};
            for(int side=0;side<2;side++) {
                if((i+side)&1) move_menu(&m,RANDOM);
                else m.cursor[side]=BASE_ROSTER;
                move_menu(&m,OK);
                int id=m.picks[side][0];
                assert(id>=0 && id!=BASE_ROSTER && id<FIRST_MOD+extras);
                seen[id]++;
            }
            assert(m.screen==STAGE);
            move_menu(&m,RANDOM);
            assert(m.stage>=0 && m.stage<map_count());
            maps[m.stage]++;
            move_menu(&m,OK);
            assert(m.screen==READY);
        }
        for(int i=0;i<FIRST_MOD+extras;i++) assert((i==BASE_ROSTER)==!seen[i]);
        for(int i=0;i<map_count();i++) assert(maps[i]);
        printf("65536 Random selections, %d fighters, %d maps, no slot 134 OK\n",BASE_ROSTER+extras,map_count());
    }
}
