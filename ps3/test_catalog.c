#include "menu.h"
#include <string.h>
#include <assert.h>
#include <stdio.h>
#include <sys/stat.h>
#include "paths.h"

static void add(const char *group,int id,const char *tag) {
    char dir[256],path[280],name[64]={0};
    snprintf(dir,sizeof dir,ROOT "mods/%s/%04d",group,id);
    assert(!mkdir(dir,0700));
    snprintf(path,sizeof path,"%s/info.bin",dir);
    snprintf(name,sizeof name,"Test %d",id);
    FILE *f=fopen(path,"wb");
    assert(f && fwrite(tag,1,4,f)==4 && fwrite(name,1,sizeof name,f)==64);
    fclose(f);
    if(!strcmp(tag,"CHR1")) {
        snprintf(path,sizeof path,"%s/m.bin",dir);
        f=fopen(path,"wb");
        assert(f && !fseek(f,194*4,SEEK_SET) && fwrite("CNS\002",1,4,f)==4);
        fclose(f);
    }
}
int main(void) {
    scan_catalog();
    assert(pages()==1 && fighter_at(0,133)==133 && fighter_at(1,0)<0);
    add("chars",0,"CHR1");
    scan_catalog();
    assert(pages()==2 && fighter_at(1,0)==FIRST_MOD && fighter_at(1,1)<0);
    Menu m={.screen=PICK,.mode=TRAINING};
    move_menu(&m,NEXT);
    move_menu(&m,RIGHT);
    assert(m.cursor[0]==BASE_ROSTER);
    move_menu(&m,LEFT);
    move_menu(&m,OK);
    assert(m.picks[0][0]==FIRST_MOD);
    for(int i=1;i<27;i++) add("chars",i,"CHR1");
    scan_catalog();
    assert(catalog.fighters==27 && fighter_at(1,26)==FIRST_MOD+26);
    move_menu(&m,NEXT);
    for(int j=0;j<26;j++) move_menu(&m,RIGHT);
    move_menu(&m,OK);
    assert(m.screen==STAGE && m.picks[1][0]==FIRST_MOD+26);
    move_menu(&m,BACK);
    assert(m.side==1 && m.page[1]==1 && m.cursor[1]==26);
    move_menu(&m,BACK);
    assert(!m.side && m.page[0]==1 && !m.cursor[0]);
    for(int i=27;i<135;i++) add("chars",i,"CHR1");
    add("chars",135,"MAP1");
    for(int i=19;i>=0;i--) add("stages",i,"MAP1");
    scan_catalog();
    assert(pages()==3 && fighter_at(2,0)==FIRST_MOD+134);
    assert(page_size(2)==1 && page_size(1)==134 && !page_size(3));
    move_menu(&m,NEXT);move_menu(&m,OK);
    assert(m.picks[0][0]==FIRST_MOD+134);
    assert(catalog.rejected==1 && catalog.overflow==1 && map_count()==48);
    assert(!strcmp(catalog.stages[18].key,"0018"));
    puts("134 / 135, batch 27, page 3, bad tag and 49th map OK");
}
