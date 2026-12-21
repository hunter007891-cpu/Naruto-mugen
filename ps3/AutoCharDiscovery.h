#pragma once
// Optional select.def only affects ordering of automatically discovered folders.
// Keep prepared extras before loose imports, including across rescans.
static void order_imports(void) {
    FILE *f=fopen(ROOT "data/select.def","rb");
    if(!f) return;
    int section=0,first=0;
    while(first<catalog.fighters && !catalog.chars[first].def[0]) first++;
    char line[512];
    for(int n=0;first<catalog.fighters && n<4096 && fgets(line,sizeof line,f);n++) {
        char *v=clean(line);
        if(*v=='[') {section=!strcasecmp(v,"[characters]");continue;}
        if(!section) continue;
        v[strcspn(v,",")]=0;v=clean(v);
        if(!*v || !strcasecmp(v,"randomselect")) continue;
        for(char *t=v;*t;t++) if(*t=='\\') *t='/';
        for(int j=first;j<catalog.fighters;j++) {
            const char *rel=catalog.chars[j].def+strlen(ROOT "chars/");
            if(strcasecmp(rel,v) && (strncasecmp(rel,v,strlen(v)) || rel[strlen(v)]!='/')) continue;
            Mod item=catalog.chars[j];
            memmove(catalog.chars+first+1,catalog.chars+first,(j-first)*sizeof item);
            catalog.chars[first++]=item;
            break;
        }
    }
    fclose(f);
}
// Scan loose PC folders in USRDIR/chars and USRDIR/stages, including batch folders.
static FILE *discoveryLog;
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
        if(!(stage?read_def(item.def,&info,1):universal_def(item.def,&info,discoveryLog))) {catalog.rejected++;continue;}
        strcpy(item.name,info.name);
        // Some stage DEFs use a single grid glyph as their label.
        if(stage && info.name[0] && !info.name[1])
            snprintf(item.name,sizeof item.name,"%.*s",(int)(ext-s),s);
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
    discoveryLog=fopen(ROOT "import.log","wb");
    scan_raw(ROOT "chars",0,0);
    scan_raw(ROOT "stages",1,0);
    if(discoveryLog) fclose(discoveryLog);
    discoveryLog=NULL;
    qsort(catalog.chars,catalog.fighters,sizeof(Mod),by_key);
    order_imports();
    qsort(catalog.stages,catalog.maps,sizeof(Mod),by_key);
}
