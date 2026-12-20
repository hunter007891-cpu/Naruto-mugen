#pragma once
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <strings.h>
#include <ctype.h>
#include <dirent.h>
#include <sys/stat.h>
#include "paths.h"
// All references are local to the DEF directory. Never execute input text.
typedef struct {
    char name[64],sprite[160],air[160],cmd[160],sound[160],common[160],pal[160],states[24][160];
    int count;
} Def;
static char *clean(char *line) {
    if(!strncmp(line,"\xef\xbb\xbf",3)) line+=3;
    line[strcspn(line,";\r\n")]=0;
    while(isspace((unsigned char)*line)) line++;
    int n=strlen(line);
    while(n && isspace((unsigned char)line[n-1])) line[--n]=0;
    if(n>=2 && *line=='"' && line[n-1]=='"') {line[n-1]=0;line++;}
    return line;
}
static char *assignment(char *p) {
    char *eq=strchr(p,'=');
    if(!eq) return NULL;
    *eq=0;clean(p);
    return clean(eq+1);
}
static int plain_segment(const char *s) {
    return *s && *s!='.' && !strpbrk(s,"/\\:\r\n");
}
static int regular_path(const char *path,int folder) {
    struct stat st;
#ifdef __PPU__
    if(stat(path,&st)) return 0;
#else
    extern int lstat(const char *,struct stat *);
    if(lstat(path,&st)) return 0;
#endif
    return folder?S_ISDIR(st.st_mode):S_ISREG(st.st_mode);
}
static int resolve_def(char out[384],const char *def,const char *ref) {
    const char *slash=strrchr(def,'/');
    if(!slash || slash-def>=176 || !*ref || strlen(ref)>=160) return 0;
    size_t n=slash-def;
    memcpy(out,def,n);out[n]=0;
    while(*ref) {
        char part[160];
        size_t len=strcspn(ref,"/\\");
        memcpy(part,ref,len);part[len]=0;
        if(!strcmp(part,".") && ref[len]) {ref+=len+1;continue;}
        if(!plain_segment(part) || n+len+2>384) return 0;
        ref+=len;
        int dir=!!*ref;
        out[n]='/';strcpy(out+n+1,part);
        if(!regular_path(out,dir)) {
            out[n]=0;
            DIR *d=opendir(out);
            if(!d) return 0;
            struct dirent *e;
            char utf[320];
            int used=0;
            for(size_t k=0;k<len;k++) {
                unsigned char c=part[k];
                if(c>=128) {utf[used++]=192+(c>>6);c=128+(c&63);}
                utf[used++]=c;
            }
            utf[used]=0;
            int count=0;
            while((e=readdir(d))) if(!strcasecmp(e->d_name,part) || !strcasecmp(e->d_name,utf)) {
                len=strlen(e->d_name);if(n+len+2>384) {closedir(d);return 0;}
                strcpy(out+n+1,e->d_name);count++;
            }
            closedir(d);out[n]='/';
            if(count!=1 || !regular_path(out,dir)) return 0;
        }
        n+=1+len;
        if(dir) ref++;
    }
    return 1;
}
static int read_def(const char *path,Def *out,int stage) {
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    memset(out,0,sizeof *out);
    char line[512],file[384];
    int section=0;
    for(int i=0;i<4096 && fgets(line,sizeof line,f);i++) {
        char *k=clean(line);
        if(*k=='[') {
            section=!strcasecmp(k,"[info]")?1:!strcasecmp(k,stage?"[bgdef]":"[files]")?2:0;
            continue;
        }
        char *v=assignment(k);
        if(!v || !*v || strlen(v)>=160) continue;
        if(section==1 && (!strcasecmp(k,"name") || !strcasecmp(k,"displayname")))
            snprintf(out->name,64,"%.63s",v);
        if(section!=2) continue;
        if(!strcasecmp(k,stage?"spr":"sprite")) strcpy(out->sprite,v);
        else if(!strcasecmp(k,"anim")) strcpy(out->air,v);
        else if(!strcasecmp(k,"cmd")) strcpy(out->cmd,v);
        else if(!strcasecmp(k,"sound")) strcpy(out->sound,v);
        else if(!strcasecmp(k,"pal1")) strcpy(out->pal,v);
        else if(!strcasecmp(k,"stcommon")) strcpy(out->common,v);
        else if(!strcasecmp(k,"cns") || (!strncasecmp(k,"st",2) && (!k[2] || isdigit((unsigned char)k[2])))) {
            int j=0;while(j<out->count && strcasecmp(v,out->states[j])) j++;
            if(j==out->count) {if(j==24) {fclose(f);return 0;} strcpy(out->states[out->count++],v);}
        }
    }
    fclose(f);
    if(!*out->name) snprintf(out->name,64,"%.63s",strrchr(path,'/')+1);
    if(stage && (!strncasecmp(out->sprite,"stages/",7) || !strncasecmp(out->sprite,"stages\\",7)))
        memmove(out->sprite,out->sprite+7,strlen(out->sprite+7)+1);
    if(!resolve_def(file,path,out->sprite)) return 0;
    if(stage) return 1;
    return out->count && resolve_def(file,path,out->states[0]) &&
        resolve_def(file,path,out->air) && resolve_def(file,path,out->cmd);
}
