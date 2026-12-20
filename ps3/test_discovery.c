#include "menu.h"
#include "paths.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
#include <sys/stat.h>

// No generated index. Exercise nested folders and case-sensitive filesystems.
static void save(const char *path,const char *text) {
    FILE *f=fopen(path,"wb");
    assert(f && fputs(text,f)>=0 && !fclose(f));
}
static void character(const char *path,const char *name) {
    char def[512];
    snprintf(def,sizeof def,"\xef\xbb\xbf[Info]\nDisplayName=\"%s\"\n[Files]\n"
        "cmd=./Sub/Moves.cmd\ncns=sub/main.CNS\nst0=Sub/main.cns\n"
        "sprite=Art.sff\nanim=Walk.air\nsound=missing.snd\n",name);
    save(path,def);
}
int main(void) {
    assert(!mkdir(ROOT "chars",0700));
    assert(!mkdir(ROOT "chars/Pack",0700));
    assert(!mkdir(ROOT "chars/Pack/SUB",0700));
    assert(!mkdir(ROOT "data",0700));
    character(ROOT "chars/Pack/first.DEF","First");
    character(ROOT "chars/Pack/second.def","Second");
    save(ROOT "chars/Pack/SUB/moves.CMD","[Command]\n");
    save(ROOT "chars/Pack/SUB/main.cns","[Statedef 0]\n");
    save(ROOT "chars/Pack/walk.air","[Begin Action 0]\n");
    save(ROOT "chars/Pack/art.SFF","invalid");
    scan_catalog();
    assert(catalog.fighters==0 && catalog.rejected==2);
    unsigned char h[80]="ElecbyteSpr";
    h[15]=2;
    FILE *f=fopen(ROOT "chars/Pack/art.SFF","wb");
    assert(f && fwrite(h,1,80,f)==80 && !fclose(f));
    scan_catalog();
    assert(catalog.fighters==2 && !strcmp(catalog.chars[0].name,"First"));
    save(ROOT "data/select.def","[Characters]\npack\\second.def, random\n");
    scan_catalog();
    assert(!strcmp(catalog.chars[0].name,"Second"));
    save(ROOT "chars/Pack/second.def","[Files]\nsprite=../Pack/art.SFF\ncmd=SUB/moves.CMD\ncns=SUB/main.cns\nanim=walk.air\n");
    scan_catalog();
    assert(catalog.fighters==1 && catalog.rejected==1);
    assert(!rename(ROOT "chars/Pack/first.DEF",ROOT "chars/Pack/first.old"));
    scan_catalog();
    assert(!catalog.fighters);
    puts("BOM, subfolders, case, invalid SFF, optional sound, order, traversal and removal OK");
}
