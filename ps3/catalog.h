#pragma once
// Base slot 134 is the random cell. In battle it is reserved for Tobi's cached form.
enum {BASE_ROSTER=134, FIRST_MOD=135, BASE_MAPS=29, MAP_LIMIT=48, MOD_LIMIT=4096};
typedef struct { char key[33],name[64],def[176]; } Mod;
typedef struct {
    int fighters,maps,overflow,rejected;
    Mod chars[MOD_LIMIT],stages[MAP_LIMIT-BASE_MAPS];
} Catalog;
extern Catalog catalog;
void scan_catalog(void);
int pages(void);
int page_size(int page);
int fighter_at(int page,int cell);
int map_count(void);
const char *mod_path(char *out,int stage,int id,const char *file);
static inline const char *source_def(int stage,int id) {
    int i=id-(stage?BASE_MAPS:FIRST_MOD);
    if(i<0 || i>=(stage?catalog.maps:catalog.fighters)) return 0;
    const Mod *m=stage?catalog.stages+i:catalog.chars+i;
    return m->def[0]?m->def:0;
}
int raw_face(int id,int side,unsigned *dest,int width,int height);
