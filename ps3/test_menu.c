#include "menu.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>

int main(int argc,char **argv) {
    assert(argc==2);
    for(int mode=0;mode<OPTIONS;mode++) {
        Menu m={.mode=mode,.seed=42};
        defaults(&m.cfg);
        assert(m.cfg.value[ROUNDS]==1);
        move_menu(&m,OK);
        if(m.screen==RULES) {
            if(mode==TRAINING) {
                move_menu(&m,DOWN);move_menu(&m,RIGHT);
                move_menu(&m,DOWN);move_menu(&m,LEFT);
                assert(m.infinitePower && m.regen && !m.training);
                move_menu(&m,DOWN);
            }
            move_menu(&m,RIGHT);
            move_menu(&m,NEXT);
            move_menu(&m,OK);
        }
        assert(m.screen==PICK);
        move_menu(&m,LEFT);
        assert(m.cursor[0]==8);
        for(int i=0;i<8 && m.screen==PICK;i++) {
            move_menu(&m,RANDOM);
            move_menu(&m,OK);
        }
        assert(m.filled[0]==member_count(&m,0) && m.filled[1]==member_count(&m,1));
        if(m.screen==STAGE) {
            move_menu(&m,RIGHT); move_menu(&m,OK);
        }
        assert(m.screen==READY && m.stage>=0 && m.stage<29);
        move_menu(&m,BACK);
        for(int i=0;i<12 && m.screen!=HOME;i++) move_menu(&m,BACK);
        assert(m.screen==HOME);
        puts(modes[mode]);
    }
    Menu teams={.mode=VERSUS};
    move_menu(&teams,OK);
    assert(teams.screen==RULES && member_count(&teams,0)==1);
    move_menu(&teams,RIGHT);
    assert(member_count(&teams,0)==2);
    move_menu(&teams,RIGHT);
    assert(member_count(&teams,0)==3);
    move_menu(&teams,NEXT);
    assert(member_count(&teams,0)==4 && member_count(&teams,1)==1);
    Menu m={0};
    assert(limit[ROUNDS]==5);
    assert(limit[KID_AURA]==2);
    defaults(&m.cfg);
    move_menu(&m,SELECT);
    assert(m.screen==SETTINGS);
    for(int row=0;row<MAP1;row++) {
        int old=m.cfg.value[row];
        for(int j=0;j<limit[row];j++) move_menu(&m,RIGHT);
        assert(old==m.cfg.value[row] && valid(&m.cfg));
        move_menu(&m,DOWN);
    }
    for(int i=0;i<2;i++) {
        move_menu(&m,OK);assert(m.screen==MAPPING && m.player==i);
        move_menu(&m,RIGHT);assert(valid(&m.cfg) && m.cfg.map[i][0]==1);
        move_menu(&m,START);move_menu(&m,DOWN);
    }
    move_menu(&m,OK);assert(m.screen==TEST_PAD);
    move_menu(&m,SELECT);assert(m.screen==SETTINGS);
    assert(m.cfg.value[KID_AURA]);
    m.cfg.value[KID_AURA]=0;
    assert(m.cfg.value[MIST_LIGHT]==3 && limit[MIST_LIGHT]==4);
    unsigned char old[36]={'M','B','C',4};
    memcpy(old+4,m.cfg.value,15);
    memcpy(old+19,m.cfg.map,16);
    for(int i=0;i<35;i++) old[35]^=old[i];
    Settings migrated;
    FILE *legacy=fopen(argv[1],"wb");
    assert(legacy && fwrite(old,1,sizeof old,legacy)==36 && !fclose(legacy));
    assert(settings_file(&migrated,argv[1],0) && !memcmp(&migrated,&m.cfg,sizeof migrated));
    for(int i=0;i<3;i++) {
        legacy=fopen(argv[1],"wb");
        old[35]^=1;
        assert(fwrite(old,1,i==1?35:36,legacy)==(i==1?35:36));
        if(i==2)fputc(1,legacy);
        fclose(legacy);
        assert(!settings_file(&migrated,argv[1],0) && !memcmp(&migrated,&m.cfg,sizeof migrated));
    }
    m.cfg.value[MIST_LIGHT]=0;
    assert(settings_file(&m.cfg,argv[1],1));
    Settings loaded;
    assert(settings_file(&loaded,argv[1],0) && !memcmp(&loaded,&m.cfg,sizeof loaded));
    FILE *f=fopen(argv[1],"wb");fputs("invalid",f);fclose(f);
    assert(!settings_file(&loaded,argv[1],0) && !memcmp(&loaded,&m.cfg,sizeof loaded));
    move_menu(&m,BACK);move_menu(&m,DOWN);move_menu(&m,OK);
    assert(m.screen==EXIT_CONFIRM);move_menu(&m,OK);assert(m.quit);
    puts("settings, mapping, file, exit OK");
}
