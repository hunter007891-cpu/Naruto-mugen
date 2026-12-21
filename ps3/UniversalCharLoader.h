#pragma once
#include "def.h"
// Only data files named by the fighter may be read. System states are
// resolved in the folder first, then in the game's shared data directory.
static inline int common_path(char out[384],const char *def,const char *ref) {
    if(!*ref) return 0;
    if(resolve_def(out,def,ref)) return 1;
    if(!strncasecmp(ref,"data/",5) || !strncasecmp(ref,"data\\",5)) ref+=5;
    if(resolve_def(out,ROOT "data/shared.def",ref)) return 1;
    // Leave a user's data/common1.cns untouched when installing the update.
    return !strcasecmp(ref,"common1.cns") && resolve_def(out,ROOT "pc399/shared.def",ref);
}
static inline int universal_def(const char *path,Def *d,FILE *log) {
    char file[384];
    if(!read_def(path,d,0)) {
        if(log) fprintf(log,"INCOMPLETO\t%s\tDEF, CMD, CNS, AIR ou SFF ausente\n",path);
        return 0;
    }
    for(int i=0;i<d->count;i++) if(!resolve_def(file,path,d->states[i])) {
        if(log) fprintf(log,"INCOMPLETO\t%s\t%s\n",path,d->states[i]);
        return 0;
    }
    if(!resolve_def(file,path,d->sprite)) return 0;
    FILE *s=fopen(file,"rb");
    unsigned char h[80];
    int ok=s && fread(h,1,sizeof h,s)==sizeof h && !memcmp(h,"ElecbyteSpr",11) && (h[15]==1 || h[15]==2);
    if(s) fclose(s);
    if(!ok) {
        if(log) fprintf(log,"INCOMPATIVEL\t%s\tSFF invalido\n",path);
        return 0;
    }
    if(log) {
        fprintf(log,"PARCIAL\t%s\t%s\tSFFv%d\testados=%d\n",path,d->name,h[15],d->count);
        const char *optional[]={d->sound,d->pal,d->common};
        for(int i=0;i<3;i++) if(*optional[i] && !(i==2?common_path(file,path,optional[i]):resolve_def(file,path,optional[i])))
            fprintf(log,"AUSENTE\t%s\t%s\n",path,optional[i]);
    }
    return 1;
}
