// Standalone PSL1GHT regression executable. Boot this ELF only on a test
// installation. Do not include the instrumented main in a playable package.
#include "view.h"
#include "fight.h"
#include "paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <lv2/systime.h>
#include <sysutil/sysutil.h>

static uint32_t frame[W*H];
static int pick(int n) {return n<BASE_ROSTER?n:n+1;}

int main(void) {
    Menu m={.mode=TRAINING,.filled={1,1}};
    defaults(&m.cfg);
    scan_catalog();
    FILE *out=fopen(ROOT "load-test.tsv","w");
    if(!out) return 1;
    if(!init_view()) {fputs("init failed\n",out);fclose(out);return 2;}
    int count=BASE_ROSTER+catalog.fighters,fail=0;
    int pads[]={0,0};
    fprintf(out,"P1\tP2\tmap\tphase\tstatus\tdetail\tmicroseconds\n");
    for(int i=0;i<count;i+=2) {
        m.screen=READY;
        m.picks[0][0]=pick(i);m.picks[1][0]=pick((i+1)%count);
        m.stage=(i/2)%map_count();
        uint64_t start=sysGetSystemTime();
        int phase;
        for(phase=0;phase<LOAD_COUNT;phase++) {
            sysUtilCheckCallback();
            if(!load_fight_phase(&m,phase,0,prepare_stage)) break;
        }
        int ok=phase==LOAD_COUNT && m.screen==FIGHT && game.p[0].fighter==m.picks[0][0]
               && game.p[1].fighter==m.picks[1][0] && game.introLength>0;
        if(ok) render(frame,&m,0,pads,0);
        else ++fail;
        fprintf(out,"%d\t%d\t%d\t%d\t%s\t%s\t%llu\n",m.picks[0][0],m.picks[1][0],
                m.stage,phase,ok?"ok":"failed",m.loadDetail?m.loadDetail:"-",
                (unsigned long long)(sysGetSystemTime()-start));
        fflush(out);
        release_battle();
    }
    fprintf(out,"end\t%d\t%d\n",count,fail);
    fclose(out);
    close_view();
    return fail!=0;
}
