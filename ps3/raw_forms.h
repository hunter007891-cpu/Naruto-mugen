#pragma once
// Load-time initialization only. Do not carry mode variables or animation
// offsets from the previous fighter. No names or roster IDs enter this path.
static int vm_test(Actor *,int,const char *);
static void initial_controller(Actor *p,const Block *b,int source) {
    if(strcmp(b->kind,"varset") || (source!=-3 && source!=-2 && source!=190 && source!=191)) return;
    int index=b->varIndex-1,value=raw_int(b->value,-1000000,1000000,1000001);
    if((unsigned)index>=60 || value>1000000 || strchr(b->value,',') || b->unknownTrigger || b->invalid) return;
    if(raw.initCount>=64) {p->cmd.skipped++;return;}
    InitialSet *v=raw.init+raw.initCount;
    v->source=source;v->index=index;v->value=value;
    int n=snprintf(v->condition,sizeof v->condition,"(%s)&&(",*b->trig[0]?b->trig[0]+1:"1");
    int groups=0;
    for(int i=1;i<=4;i++) if(*b->trig[i]) {
        if(n<0 || n>=(int)sizeof v->condition) {p->cmd.skipped++;return;}
        n+=snprintf(v->condition+n,sizeof v->condition-n,"%s(%s)",groups++?"||":"",b->trig[i]+1);
    }
    if(!groups || n<0 || n+2>(int)sizeof v->condition) {p->cmd.skipped++;return;}
    strcpy(v->condition+n,")");raw.initCount++;
}
// Remember only explicit AIR selectors. Never add an offset merely because
// the character has an action with a similar number.
static void pose_selector(const char *s) {
    int id,index,n=0;
    if(sscanf(s,"%6d+var(%2d)%n",&id,&index,&n)==2 && n && !s[n] &&
       (unsigned)id<sizeof raw.selector && (unsigned)index<60) raw.selector[id]=index+1;
    n=0;
    if(sscanf(s,"ifelse((velx)=0,41,ifelse((velx)>0,42,43))+var(%2d)%n",&index,&n)==1 &&
       n && !s[n] && (unsigned)index<60)
        for(int i=41;i<=43;i++) raw.selector[i]=index+1;
}
static int initial_pose(Actor *p,int id) {
    int v=(unsigned)id<sizeof raw.selector?raw.selector[id]:0;
    return v?id+p->cmd.vars[v-1]:id;
}
static void initial_form(Actor *p) {
    int intro=raw_state(191)?191:190;
    p->hp=game.life>0?game.life:1000;
    // The intro and first control tick are separate. Negative states run
    // before the intro controller and again on entry to the standing state.
    int phases[]={-3,-2,intro,-3,-2};
    for(int j=0;j<5;j++) for(int k=0;k<raw.initCount;k++) {
        InitialSet *v=raw.init+k;
        if(v->source==phases[j] && vm_test(p,j<3?intro:0,v->condition))
            p->cmd.vars[v->index]=v->value;
    }
    for(int i=0;i<raw.n;i++) {
        RawState *s=raw.states+i;
        if(s->anim>=0 && s->animVar && (!s->animGate || p->cmd.vars[s->animGate-1]==s->animExpected))
            s->anim+=p->cmd.vars[s->animVar-1];
    }
    // Select the original mode-specific normals before filling limited AIR
    // slots. A rule must match the actual typed button, posture and variables.
    for(int air=0;air<2;air++) for(int key=0;key<3;key++) {
        p->y=air?-1:0;
        for(int j=0;j<p->cmd.used;j++) {
            MugenRule *r=p->cmd.rules+j;
            MugenCommand *c=p->cmd.commands+r->command;
            if(r->source!=-1 || r->cost || !strstr(r->conditions,"ctrl") ||
               c->name[0]!='a'+key || c->name[1] || !raw_state(r->target)) continue;
            c->active=1;
            int matches=vm_test(p,air?50:0,r->conditions);
            c->active=0;
            if(matches) {raw.start[air][key]=r->target;break;}
        }
    }
    p->hp=p->y=0;
}
