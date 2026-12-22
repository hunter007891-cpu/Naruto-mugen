#pragma once
// Fixed-size parser for direct imports. Reject a whole nonliteral field;
// never read the first number out of a trigger or arithmetic expression.
static int raw_vector(const char *s,int *out,int n,int lo,int hi) {
    for(int j=0;j<n;j++) {
        char *end;
        long v=strtol(s,&end,10);
        if(end==s || v<lo || v>hi || (j+1==n?*end!=0:*end!=',')) return 0;
        out[j]=(int)v;
        s=end+1;
    }
    return 1;
}
static int raw_palette(HitPalette *t,const char *key,const char *v) {
    if(!strcmp(key,"time")) return raw_vector(v,&t->time,1,0,3600);
    if(!strcmp(key,"invertall")) return raw_vector(v,&t->invert,1,0,1);
    if(!strcmp(key,"color")) return raw_vector(v,&t->color,1,0,256);
    if(!strcmp(key,"mul")) return raw_vector(v,t->mul,3,0,1024);
    if(!strcmp(key,"add")) return raw_vector(v,t->add,3,-1024,1024);
    if(!strcmp(key,"sinadd")) {
        int a[4];
        if(!raw_vector(v,a,4,-1024,1024) || a[3]<=0) return 0;
        memcpy(t->wave,a,sizeof t->wave);t->period=a[3];return 1;
    }
    return 0;
}
static void raw_impacts(Actor *p) {
    ImpactSet *a=&p->book.impacts;
    a->count=a->frames=0;
    for(int i=0;i<raw.n;i++) {
        RawState *s=raw.states+i;
        if(!s->palette.time && s->blockPause[0]<0) continue;
        if(s->hitDefs!=1 || s->badPalette || a->count==IMPACT_RULES) {
            p->cmd.skipped++;
            continue;
        }
        int j=a->count++;
        for(;j && a->rules[j-1].state>s->id;j--) a->rules[j]=a->rules[j-1];
        a->rules[j]=(ImpactRule){.state=s->id,.fx=s->palette,
            .guardPause=s->blockPause[0],.guardTarget=s->blockPause[1]};
    }
}
