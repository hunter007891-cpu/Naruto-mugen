#include "menu.h"
#include <stdio.h>
#include <string.h>
#include "paths.h"
#include <stdlib.h>
#include <dirent.h>
#include "def.h"
Catalog catalog;
static int by_key(const void *a,const void *b) {
    const Mod *x=a,*y=b;
    if(!!x->def[0]!=!!y->def[0]) return x->def[0]?1:-1;
    return strcmp(x->def[0]?x->def:x->key,y->def[0]?y->def:y->key);
}
// Only small metadata is read on startup. Folders are independent, and partially
// copied caches lack a valid marker and cannot occupy an index.
static void scan_group(int stage) {
    const char *root=stage?ROOT "mods/stages":ROOT "mods/chars";
    DIR *dir=opendir(root);
    if(!dir) return;
    Mod *list=stage?catalog.stages:catalog.chars;
    int *n=stage?&catalog.maps:&catalog.fighters;
    int limit=stage?MAP_LIMIT-BASE_MAPS:MOD_LIMIT;
    struct dirent *ent;
    while((ent=readdir(dir))) {
        const char *key=ent->d_name;
        if(!*key || *key=='.' || strlen(key)>32 ||
           strspn(key,"abcdefghijklmnopqrstuvwxyzABCDEFGHIJKLMNOPQRSTUVWXYZ0123456789_-")!=strlen(key)) continue;
        char path[192];
        snprintf(path,sizeof path,"%s/%.32s/info.bin",root,key);
        FILE *f=fopen(path,"rb");
        if(!f) {catalog.rejected++;continue;}
        char tag[4];
        Mod item={0};
        int ok=fread(tag,1,4,f)==4 && !memcmp(tag,stage?"MAP1":"CHR1",4)
            && fread(item.name,1,64,f)==64 && item.name[0];
        fclose(f);
        if(ok && !stage) {
            // Check only the four-byte CNS format before accepting an extra.
            snprintf(path,sizeof path,"%s/%.32s/m.bin",root,key);
            f=fopen(path,"rb");
            ok=f && !fseek(f,194*4,SEEK_SET) && fread(tag,1,4,f)==4 && !memcmp(tag,"CNS\002",4);
            if(f) fclose(f);
        }
        if(!ok) {catalog.rejected++;continue;}
        strcpy(item.key,key);item.name[63]=0;
        if(*n<limit) list[(*n)++]=item;
        else {
            // Keep the same first N entries regardless of filesystem order.
            int last=0;
            for(int j=1;j<limit;j++) if(by_key(list+j,list+last)>0) last=j;
            if(by_key(&item,list+last)<0) list[last]=item;
            if(stage) catalog.overflow++;
            else catalog.rejected++;
        }
    }
    closedir(dir);
    qsort(list,*n,sizeof *list,by_key);
}
// Scan loose PC folders in USRDIR/chars and USRDIR/stages, including batch folders.
static void scan_raw(const char *path,int stage,int depth) {
    DIR *d=opendir(path);
    if(!d) return;
    struct dirent *e;
    while((e=readdir(d))) {
        const char *s=e->d_name;
        if(!plain_segment(s)) continue;
        Mod item={0};
        int len=snprintf(item.def,sizeof item.def,"%s/%s",path,s);
        if(len<0 || len>=(int)sizeof item.def) continue;
        if(depth<4 && regular_path(item.def,1)) {scan_raw(item.def,stage,depth+1);continue;}
        const char *ext=strrchr(s,'.');
        if(!ext || strcasecmp(ext,".def") || !regular_path(item.def,0)) continue;
        Def info;
        if(!read_def(item.def,&info,stage)) {catalog.rejected++;continue;}
        strcpy(item.name,info.name);
        int *count=stage?&catalog.maps:&catalog.fighters;
        Mod *list=stage?catalog.stages:catalog.chars;
        int limit=stage?MAP_LIMIT-BASE_MAPS:MOD_LIMIT;
        if(*count<limit) list[(*count)++]=item;
        else {
            int last=0;
            for(int j=1;j<limit;j++) if(by_key(list+j,list+last)>0) last=j;
            if(by_key(&item,list+last)<0) list[last]=item;
            if(stage) catalog.overflow++; else catalog.rejected++;
        }
    }
    closedir(d);
}
void scan_catalog(void) {
    memset(&catalog,0,sizeof catalog);
    scan_group(0);scan_group(1);
    scan_raw(ROOT "chars",0,0);
    scan_raw(ROOT "stages",1,0);
    qsort(catalog.chars,catalog.fighters,sizeof(Mod),by_key);
    qsort(catalog.stages,catalog.maps,sizeof(Mod),by_key);
}
int pages(void) {return 1+(catalog.fighters+BASE_ROSTER-1)/BASE_ROSTER;}
int page_size(int page) {
    if(page<0 || page>=pages()) return 0;
    int remaining=BASE_ROSTER+catalog.fighters-page*BASE_ROSTER;
    return remaining>BASE_ROSTER?BASE_ROSTER:remaining;
}
// The random cell stays at 134 even on the last partial page.
static int move_cell(int page,int cell,int horizontal,int vertical) {
    int count=page_size(page);
    if(count==BASE_ROSTER)
        return ((cell/9+vertical+15)%15)*9+(cell%9+horizontal+9)%9;
    int pos=cell==BASE_ROSTER?count:cell;
    if(vertical) {
        int rows=(count+8)/9;
        int row=pos==count?rows:pos/9;
        row=(row+vertical%(rows+1)+rows+1)%(rows+1);
        if(row==rows) return BASE_ROSTER;
        pos=row*9+(pos==count?0:pos%9);
        if(pos>=count) pos=count-1;
    }
    pos=(pos+horizontal+count+1)%(count+1);
    return pos==count?BASE_ROSTER:pos;
}
int fighter_at(int page,int cell) {
    if(page<0 || page>=pages() || cell<0 || cell>BASE_ROSTER) return -1;
    if(!page || cell==BASE_ROSTER) return cell;
    int i=(page-1)*BASE_ROSTER+cell;
    return i<catalog.fighters?FIRST_MOD+i:-1;
}
int map_count(void) {return BASE_MAPS+catalog.maps;}
const char *mod_path(char *out,int stage,int id,const char *file) {
    int i=id-(stage?BASE_MAPS:FIRST_MOD);
    if(i<0 || i>=(stage?catalog.maps:catalog.fighters)) {out[0]=0;return out;}
    snprintf(out,128,ROOT "mods/%s/%s/%s",stage?"stages":"chars",
             stage?catalog.stages[i].key:catalog.chars[i].key,file);
    return out;
}

const char *modes[]={"ARCADE","VERSUS","TEAM ARCADE","TEAM VERSUS","TEAM CO-OP",
    "SURVIVAL","SURVIVAL CO-OP","TREINO","ESPECTADOR","OPCOES","SAIR"};
const char *buttons[]={"X","CIRCULO","QUADRADO","TRIANGULO","L1","R1","L2","R2"};
const char *setting_names[]={"Dificuldade","Vida","Tempo","Velocidade","Vida 1 vs 2",
    "Derrota ao perder aliado","Som","Volume geral","Musica","Efeitos","Animacoes",
    "Repeticao do direcional","Analogico esquerdo","Rounds","Cauda Naruto infantil","Controle 1","Controle 2",
    "Testar controles","Restaurar padroes","Carregar","Salvar","Voltar"};
const int limit[]={8,27,12,19,21,2,2,21,21,21,2,3,2,5,2};
void defaults(Settings *cfg) {
    *cfg=(Settings){{0,7,11,9,10,0,1,20,15,16,1,1,1,1,1},{{0,1,2,3,4,5,6,7},{0,1,2,3,4,5,6,7}}};
}
int valid(const Settings *cfg) {
    for(int i=0;i<MAP1;i++) if(cfg->value[i]>=limit[i]) return 0;
    for(int p=0;p<2;p++) {
        int mask=0;
        for(int i=0;i<8;i++) {
            if(cfg->map[p][i]>=8) return 0;
            mask|=1<<cfg->map[p][i];
        }
        if(mask!=255) return 0;
    }
    return 1;
}
int settings_file(Settings *cfg,const char *path,int save) {
    unsigned char bytes[sizeof(Settings)+5]={'M','B','C',4};
    if(save) {
        if(!valid(cfg)) return 0;
        memcpy(bytes+4,cfg,sizeof *cfg);
        for(unsigned i=0;i<sizeof bytes-1;i++) bytes[sizeof bytes-1]^=bytes[i];
    }
    FILE *fp=fopen(path,save?"wb":"rb");
    if(!fp) return 0;
    int ok=save?fwrite(bytes,sizeof bytes,1,fp):fread(bytes,sizeof bytes,1,fp);
    if(fclose(fp) || !ok) return 0;
    if(save) return 1;
    unsigned char check=0;
    for(unsigned i=0;i<sizeof bytes;i++) check^=bytes[i];
    Settings tmp;
    memcpy(&tmp,bytes+4,sizeof tmp);
    if(check || memcmp(bytes,"MBC\4",4) || !valid(&tmp)) return 0;
    *cfg=tmp;
    return 1;
}
int cpu_opponent(int mode) {
    return mode==ARCADE || mode==TEAM_ARCADE || mode==COOP ||
           mode==SURVIVAL || mode==SURV_COOP;
}
int member_count(const Menu *m,int s) {
    return m->team[s]==SINGLE?1:m->count[s];
}
int control_owner(const Menu *m) {
    if(m->screen!=PICK) return 0;
    if(m->mode==COOP || m->mode==SURV_COOP) return m->filled[0]==1;
    return m->side && (m->mode==VERSUS || m->mode==TEAM_VS);
}
int playable(int i) {return i>=0 && i<=134;}
static int roll(Menu *m,int n) {
    m->seed=m->seed*1664525u+1013904223u;
    return (m->seed>>8)%n;
}
static int random_fighter(Menu *m) {
    int i=roll(m,BASE_ROSTER+catalog.fighters);
    return i<BASE_ROSTER?i:i+1;
}
static int has_rules(int mode) {
    return mode==ARCADE || mode==VERSUS || mode==TEAM_ARCADE || mode==TEAM_VS || mode==SURVIVAL ||
           mode==TRAINING || mode==WATCH;
}
static void start_mode(Menu *m) {
    m->side=m->row=0;
    for(int s=0;s<2;s++) {
        m->page[s]=m->filled[s]=0; m->count[s]=2;
        m->team[s]=(m->mode>=TEAM_ARCADE && m->mode<=SURV_COOP)?SIMUL:SINGLE;
    }
    m->cursor[0]=0; m->cursor[1]=11;
    m->stage=m->mode==TRAINING?3:0;
    m->screen=has_rules(m->mode)?RULES:PICK;
}
static void undo_pick(Menu *m) {
    if(cpu_opponent(m->mode)) m->filled[1]=0;
    if(!m->filled[m->side] && m->side) m->side=0;
    if(m->filled[m->side]) {
        int side=m->side;
        int id=m->picks[side][--m->filled[side]];
        m->page[side]=id<FIRST_MOD?0:1+(id-FIRST_MOD)/BASE_ROSTER;
        m->cursor[side]=id<FIRST_MOD?id:(id-FIRST_MOD)%BASE_ROSTER;
    }
    else m->screen=has_rules(m->mode)?RULES:HOME;
}
static void choose(Menu *m) {
    int s=m->side;
    int index=fighter_at(m->page[s],m->cursor[s]);
    m->picks[s][m->filled[s]++]=index==134?random_fighter(m):index;
    if(m->filled[s]<member_count(m,s)) return;
    if(cpu_opponent(m->mode)) {
        m->filled[1]=member_count(m,1);
        for(int i=0;i<m->filled[1];i++) m->picks[1][i]=random_fighter(m);
        m->stage=roll(m,map_count());
        m->screen=READY;
    } else if(!s) m->side=1;
    else m->screen=STAGE;
}

// Return 0 for movement, 1 for confirmation, 2 for cancel.
int move_menu(Menu *m,int key) {
    int dx=!!(key&RIGHT)-!!(key&LEFT),dy=!!(key&DOWN)-!!(key&UP);
    int step=dx+!!(key&NEXT)-!!(key&PREV);
    int accept=key&(OK|START), back=key&BACK;
    m->status=0;
    if(m->help) {m->help=0;return 2;}
    if(m->screen==TEST_PAD) {
        if(key&SELECT) m->screen=SETTINGS;
        return 0;
    }
    if(key&L3) {m->cfg.value[SOUND]^=1;return 1;}
    if(key&R3) {m->cfg.value[MOTION]^=1;return 1;}
    if(key&HELP) {m->help=1;return 1;}
    if(key&SELECT && m->screen==HOME) {m->mode=OPTIONS;key=OK;accept=1;}
    switch(m->screen) {
    case HOME:
        if(back) m->screen=EXIT_CONFIRM;
        else if(accept) {
            if(m->mode==OPTIONS) {m->screen=SETTINGS;m->row=0;}
            else if(m->mode==EXIT_GAME) m->screen=EXIT_CONFIRM;
            else start_mode(m);
        } else if(key&RANDOM) m->mode=roll(m,9);
        else m->mode=(m->mode+11+dy+step+3*(!!(key&FAST_RIGHT)-!!(key&FAST_LEFT)))%11;
        break;
    case EXIT_CONFIRM:
        if(back) m->screen=HOME;
        else if(accept) m->quit=1;
        break;
    case RULES:
        if(back) m->screen=HOME;
        else if(accept) m->screen=PICK;
        else if(m->mode==TRAINING) {
            m->row=(m->row+3+dy)%3;
            if(!m->row) m->training=(m->training+4+dx)%4;
            else if(dx && m->row==1) m->infinitePower^=1;
            else if(dx) m->regen^=1;
        }
        else if(m->mode==WATCH) m->watch=(m->watch+8+dx+dy)%8;
        else {
            if(dy) m->row^=1;
            int r=m->row;
            m->team[r]=(m->team[r]+3+dx)%3;
            if(m->team[r]==SIMUL) m->count[r]=2;
            if(m->team[r]==TURNS) {
                if(dx || m->count[r]<3) m->count[r]=3;
                if(key&(NEXT|PREV)) m->count[r]=7-m->count[r];
            }
        }
        break;
    case PICK: {
        int *slot=&m->cursor[m->side];
        if(back) undo_pick(m);
        else if(accept && fighter_at(m->page[m->side],*slot)>=0) choose(m);
        else if(pages()>1 && (key&(PREV|NEXT))) {
            m->page[m->side]=(m->page[m->side]+pages()+(key&NEXT?1:-1))%pages();
            *slot=0;
        } else if(key&RANDOM) {
            int i=random_fighter(m);
            m->page[m->side]=i<FIRST_MOD?0:1+(i-FIRST_MOD)/BASE_ROSTER;
            *slot=i<FIRST_MOD?i:(i-FIRST_MOD)%BASE_ROSTER;
        }
        else {
            int jump=5*(!!(key&FAST_RIGHT)-!!(key&FAST_LEFT));
            *slot=move_cell(m->page[m->side],*slot,step,dy+jump);
        }
        break;
    }
    case STAGE:
        if(back) {m->screen=PICK;undo_pick(m);}
        else if(accept) m->screen=READY;
        else if(key&RANDOM) m->stage=roll(m,map_count());
        else m->stage=(m->stage+map_count()+step+dy+5*(!!(key&FAST_RIGHT)-!!(key&FAST_LEFT)))%map_count();
        break;
    case READY:
        if(back) {
            if(cpu_opponent(m->mode)) {m->screen=PICK;undo_pick(m);}
            else m->screen=STAGE;
        } else if(accept) start_mode(m);
        else if(key&SELECT) m->screen=HOME;
        break;
    case SETTINGS: {
        if(back) {m->screen=HOME;break;}
        m->row=(m->row+RETURN+1+dy+10*(!!(key&FAST_RIGHT)-!!(key&FAST_LEFT)))%(RETURN+1);
        int r=m->row;
        if(r<MAP1) {
            int delta=step+(accept!=0);
            m->cfg.value[r]=(m->cfg.value[r]+limit[r]+delta)%limit[r];
        } else if(accept) {
            if(r==MAP1 || r==MAP2) {m->player=r-MAP1;m->screen=MAPPING;m->row=0;}
            if(r==TEST) m->screen=TEST_PAD;
            if(r==DEFAULTS) {defaults(&m->cfg);m->status=1;}
            if(r==SAVE || r==LOAD) m->status=r;
            if(r==RETURN) m->screen=HOME;
        }
        break;
    }
    case MAPPING: {
        if(back || (key&START)) {m->screen=SETTINGS;m->row=MAP1+m->player;break;}
        m->row=(m->row+8+dy)%8;
        uint8_t *map=m->cfg.map[m->player];
        int target=(map[m->row]+8+step+(accept!=0))%8;
        for(int i=0;i<8;i++) if(map[i]==target) {
            map[i]=map[m->row];map[m->row]=target;break;
        }
        break;
    }
    }
    return back?2:accept?1:0;
}
