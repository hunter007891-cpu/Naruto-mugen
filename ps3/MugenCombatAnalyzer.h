#pragma once
// Read original case before the legacy parser normalizes CNS identifiers.
static void command_file(FILE *f,CommandSet *set) {
    char line[1024],name[64]={0},text[96]={0};
    int section=0,tm=15,buf=1,defaultTime=15,defaultBuffer=1;
    // Apply the character's remap before mapping logical buttons to the pad.
    // Keep directions uppercase. Never remap B (back) as b (attack).
    const char *buttons="abcxyzs";
    char remap[]="abcxyzs";
    rewind(f);
    for(int n=0;n<100000 && fgets(line,sizeof line,f);n++) {
        char *k=clean(line);
        if(*k=='[') {section=!strcasecmp(k,"[remap]");continue;}
        if(!section) continue;
        char *v=assignment(k);
        if(!v || strlen(k)!=1 || strlen(v)!=1) continue;
        const char *from=strchr(buttons,*k);
        if(from && strchr(buttons,*v)) remap[from-buttons]=*v;
    }
    section=0;
    rewind(f);
    for(int n=0;n<100000;n++) {
        char *k=fgets(line,sizeof line,f)?clean(line):NULL;
        if(!k || *k=='[') {
            if(section==1 && *name && *text) {
                for(char *t=text;*t;t++) {
                    const char *from=strchr(buttons,*t);
                    if(from) *t=remap[from-buttons];
                }
                if(set->count<CMD_LIMIT && cmd_compile(set->commands+set->count,text,tm,buf)) {
                    if(!strcmp(text,"F,F") && !set->dashWindow) set->dashWindow=tm;
                    strcpy(set->commands[set->count++].name,name);
                }
                else set->skipped++;
            }
            if(!k) break;
            section=!strcasecmp(k,"[command]")?1:!strcasecmp(k,"[defaults]")?2:0;
            tm=defaultTime;buf=defaultBuffer;*name=*text=0;
            continue;
        }
        if(!section) continue;
        char *v=assignment(k);
        if(!v) continue;
        if(section==2) {
            if(!strcasecmp(k,"command.time")) defaultTime=raw_int(v,1,600,15);
            if(!strcasecmp(k,"command.buffer.time")) defaultBuffer=raw_int(v,1,120,1);
        } else if(!strcasecmp(k,"name") && strlen(v)<sizeof name) {
            strcpy(name,v);compact_line(name);
        } else if(!strcasecmp(k,"command")) {
            char *p=v;
            for(char *q=v;*q;q++) if(!isspace((unsigned char)*q)) *p++=*q;
            *p=0;
            if(strlen(v)<sizeof text) strcpy(text,v);
        } else if(!strcasecmp(k,"time")) tm=raw_int(v,1,600,15);
        else if(!strcasecmp(k,"buffer.time")) buf=raw_int(v,1,120,1);
    }
    rewind(f);
}
// One edge per trigger group. triggerall is AND, numbered groups are OR.
static void graph_edge(CommandSet *set,Block *b,int source) {
    if(strcmp(b->kind,"changestate") && strcmp(b->kind,"selfstate")) return;
    int to=raw_int(b->value,1,999999,0);
    int air=0,ground=0,endAt=0;
    if(!to) {
        // Split only a complete literal dispatch. Keep all the other triggers
        // on BOTH targets so a failed condition cannot select the other arm.
        if(sscanf(b->value,"ifelse(statetype=a,%6d,%6d)%n",&air,&ground,&endAt)!=2 ||
           !endAt || b->value[endAt] || air<=0 || ground<=0) {set->skipped++;return;}
    }
    for(int g=1;g<5;g++) {
        if(!*b->trig[g]) continue;
        char expr[680];
        snprintf(expr,sizeof expr,"(%s)&(%s)",b->trig[0][0]?b->trig[0]+1:"1",b->trig[g]+1);
        if(!strstr(expr,"command=\"")) continue;
        // A controller may accept several inputs (e.g. a || b || c).
        // Index every positive command; the VM evaluates the whole predicate.
        for(int i=0;i<set->count;i++) {
            char token[80];
            snprintf(token,sizeof token,"command=\"%s\"",set->commands[i].name);
            if(!strstr(expr,token)) continue;
            for(int branch=0;branch<(to?1:2);branch++) {
                if(set->used==MUGEN_RULES) {set->skipped++;return;}
                MugenRule *r=set->rules+set->used;
                *r=(MugenRule){.source=source,.command=i,.target=to?to:branch?ground:air,.slot=-1};
                int n=snprintf(r->conditions,sizeof r->conditions,"%s%s",expr,
                    to?"":branch?"&(statetype!=a)":"&(statetype=a)");
                if(n<0 || n>=(int)sizeof r->conditions) {set->skipped++;continue;}
                set->used++;
                const char *power=strstr(expr,"power>=");
                if(power) {
                    long floor=strtol(power+7,NULL,10);
                    if(floor>=0 && floor<=9000) r->cost=(int)floor;
                }
            }
        }
    }
}
