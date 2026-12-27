#pragma once
// Bounded, read-only evaluator. Invalid syntax and unknown triggers fail closed.
typedef struct {const char *s;Actor *p;int state,ok,visual,anim,tick;} Eval;
static int vm_expr(Eval *e,int level);
static int vm_atom(Eval *e,int depth) {
    if(depth>18 || !e->ok) {e->ok=0;return 0;}
    Actor *p=e->p;
    char op=*e->s;
    if(op=='!' || op=='-' || op=='+') {
        e->s++;int a=vm_atom(e,depth+1);
        return op=='!'?!a:op=='-'?-a:a;
    }
    if(op=='(') {
        e->s++;int a=vm_expr(e,depth+1);
        if(*e->s!=')') e->ok=0;else e->s++;
        return a;
    }
    if(isdigit((unsigned char)op)) {
        char *end;long n=strtol(e->s,&end,10);e->s=end;
        if(n>10000000) e->ok=0;
        return e->ok?(int)n:0;
    }
    const char *word=e->s;
    while(isalnum((unsigned char)*e->s) || *e->s=='_') e->s++;
    size_t len=e->s-word;
#define VM_IS(x) (len==sizeof(x)-1 && !memcmp(word,x,len))
    if(VM_IS("command")) {
        int neg=*e->s=='!';
        if(neg) e->s++;
        if(strncmp(e->s,"=\"",2)) {e->ok=0;return 0;}
        word=e->s+2;const char *end=strchr(word,'"');
        if(!end) {e->ok=0;return 0;}
        e->s=end+1;
        int known=0;
        for(int i=0;i<p->cmd.count;i++) {
            MugenCommand *c=p->cmd.commands+i;
            if(strlen(c->name)!=(size_t)(end-word) || strncmp(c->name,word,end-word)) continue;
            known=1;
            if(c->active) return !neg;
        }
        if(!known) e->ok=0;
        return neg;
    }
    if((VM_IS("ifelse") || VM_IS("abs") || VM_IS("min") || VM_IS("max")) && *e->s=='(') {
        e->s++;
        int a=vm_expr(e,depth+1);
        if(VM_IS("abs")) a=abs(a);
        else {
            if(*e->s!=',') {e->ok=0;return 0;}
            e->s++;
            int b=vm_expr(e,depth+1);
            if(VM_IS("ifelse")) {
                if(*e->s!=',') {e->ok=0;return 0;}
                e->s++;
                int c=vm_expr(e,depth+1);
                a=a?b:c;
            } else a=VM_IS("min")?(a<b?a:b):(a>b?a:b);
        }
        if(*e->s!=')') {e->ok=0;return 0;}
        e->s++;return a;
    }
    // Only one active actor per side, including in sequential team fights.
    if(VM_IS("numpartner")) return 0;
    if((VM_IS("var") || VM_IS("sysvar")) && *e->s=='(') {
        e->s++;
        int i=vm_expr(e,depth+1);
        if((unsigned)i>=(VM_IS("sysvar")?5u:60u) || *e->s!=')') {e->ok=0;return 0;}
        e->s++;return VM_IS("sysvar")?p->cmd.sysvars[i]:p->cmd.vars[i];
    }
    if(VM_IS("helper") && *e->s=='(') {
        e->s++;
        int id=vm_expr(e,depth+1);
        if(id<=0 || strncmp(e->s,"),movehit",9)) {e->ok=0;return 0;}
        e->s+=9;
        return p->book.helperHit==id && p->book.helperType==1;
    }
    if(VM_IS("numhelper")) {
        int id=-1,count=0;
        if(*e->s=='(') {
            e->s++;
            id=vm_expr(e,depth+1);
            if(*e->s!=')' || id<0) {e->ok=0;return 0;}
            e->s++;
        }
        Technique *current=tech_current(&p->book);
        if(current && current->direct) for(int j=1;j<current->count;j++) {
            const Part *a=current->part+j;
            if(a->kind==1 && p->book.tick>=a->start && p->book.tick<a->start+a->duration &&
               (id<0 || id==a->id)) count++;
        }
        // Only live instances owned by this actor. Smoke is an effect.
        Book *book=&p->book;
        for(int j=0;j<LIVE_PARTS;j++) {
            const struct FreeShot *f=book->freeShot+j;
            if(f->move<1 || f->move>book->count) continue;
            const Technique *m=book->list+f->move-1;
            if(f->part<0 || f->part>=m->count) continue;
            const Part *a=m->part+f->part;
            if(a->kind!=SMOKE && (id<0 || a->id==id)) count++;
        }
        return count;
    }
    if(e->visual && VM_IS("anim")) return e->anim;
    if(e->visual && VM_IS("time")) return e->tick;
    if(VM_IS("power")) return p->power;
    if(VM_IS("life")) return p->hp;
    if(VM_IS("lifemax")) return game.life;
    if(VM_IS("time")) return p->book.current?p->book.tick:p->elapsed;
    if(VM_IS("stateno")) return e->state;
    if(VM_IS("ctrl")) return !p->book.current && p->state<=JUMP;
    if(VM_IS("roundstate")) return game.over?3:2;
    if(VM_IS("ailevel")) return 0;
    if(VM_IS("movecontact")) return p->book.contactType>0;
    if(VM_IS("movehit")) return p->book.contactType==2;
    if(VM_IS("moveguarded")) return p->book.contactType==3;
    if(VM_IS("statetype")) return p->y||p->vy?'a':p->crouch?'c':'s';
    if(VM_IS("movetype")) return p->state==HURT?'h':p->book.current || move_index(p->state)>=0?'a':'i';
    if(len==1 && strchr("sacihl",*word)) return *word;
#undef VM_IS
    e->ok=0;return 0;
}
static int vm_apply(Eval *e,int min,int depth);
static int vm_tail(Eval *e,int min,int depth,int a) {
    while(e->ok) {
        static const char *ops[]={"||","&&","&","!=","<=",">=","=","<",">","+","-","*","/","%"};
        static const int rank[]={1,2,2,3,3,3,3,3,3,4,4,5,5,5};
        int i=0;
        while(i<14 && strncmp(ops[i],e->s,strlen(ops[i]))) i++;
        if(i==14 || rank[i]<min) break;
        e->s+=strlen(ops[i]);
        // Equality can compare against an interval with independently open
        // ends. A parenthesised scalar still follows normal precedence.
        if((i==3 || i==6) && (*e->s=='[' || *e->s=='(')) {
            Eval probe=*e;
            int open=*probe.s++=='(';
            int lo=vm_expr(&probe,depth+1);
            if(probe.ok && *probe.s==',') {
                probe.s++;
                int hi=vm_expr(&probe,depth+1);
                if(!probe.ok || (*probe.s!=']' && *probe.s!=')')) {e->ok=0;return 0;}
                int in=(open?a>lo:a>=lo) && (*probe.s==')'?a<hi:a<=hi);
                a=i==3?!in:in;
                e->s=probe.s+1;
                continue;
            }
            if(!open || !probe.ok || *probe.s!=')') {e->ok=0;return 0;}
            // Reuse the parsed scalar and consume its multiplicative/additive tail.
            // A second recursive parse here would be exponential for nested equalities.
            e->s=probe.s+1;
            int b=vm_tail(e,rank[i]+1,depth+1,lo);
            a=i==3?a!=b:a==b;
            continue;
        }
        int b=vm_apply(e,rank[i]+1,depth+1);
        if(!e->ok || (!b && i>=12)) {e->ok=0;return 0;}
        int64_t n=0;
        switch(i) {
            case 0:n=a||b;break;case 1:case 2:n=a&&b;break;
            case 3:n=a!=b;break;case 4:n=a<=b;break;case 5:n=a>=b;break;
            case 6:n=a==b;break;case 7:n=a<b;break;case 8:n=a>b;break;
            case 9:n=(int64_t)a+b;break;case 10:n=(int64_t)a-b;break;
            case 11:n=(int64_t)a*b;break;case 12:n=a/b;break;case 13:n=a%b;break;
        }
        if(n>10000000 || n< -10000000) {e->ok=0;return 0;}
        a=n;
    }
    return a;
}
static int vm_apply(Eval *e,int min,int depth) {
    int a=vm_atom(e,depth);
    return vm_tail(e,min,depth,a);
}
static int vm_expr(Eval *e,int level) {return vm_apply(e,1,level);}
static int vm_initial_value(Actor *p,int state,const char *expr,int *out) {
    Eval e={expr,p,state,1,0,0,0};
    int value=vm_expr(&e,0);
    if(!e.ok || *e.s || value<0 || value>1000000) return 0;
    *out=value;
    return 1;
}
static int vm_test(Actor *p,int state,const char *expr) {
    Eval e={expr,p,state,1,0,0,0};
    int result=vm_expr(&e,0);
    return result && e.ok && !*e.s;
}
static int overlay_test(Actor *p,int state,int anim,int tick,const char *expr) {
    Eval e={expr,p,state,1,1,anim,tick};
    int result=vm_expr(&e,0);
    return result && e.ok && !*e.s;
}
static void cmd_sample(Actor *p,int held,int dir) {
    if(!p->cmd.count) return;
    int now=(held&3)|((held&(dir>0?LEFT:RIGHT))?4:0)|((held&(dir>0?RIGHT:LEFT))?8:0);
    const int keys[]={OK,RANDOM,HELP,PREV,NEXT,FAST_RIGHT,R3};
    for(int j=0;j<7;j++) if(held&keys[j]) now|=16<<j;
    cmd_tick(&p->cmd,now,game.hitstop>0 || p->freeze>0);
}
// Preserve file order within each negative state. One command transition per tick.
static int cmd_dispatch(Actor *p,int dir) {
    CommandSet *set=&p->cmd;
    if(!set->used || p->state==HURT || p->state==KO) return 0;
    int k=move_index(p->state);
    int state=p->book.current?tech_current(&p->book)->id:k>=0?p->motion.attack[k]:p->y?50:p->crouch?11:p->state==WALK?20:0;
    for(int phase=-3;phase<=0;phase++) for(int i=0;i<set->used;i++) {
        MugenRule *r=set->rules+i;
        if(r->source!=(phase?phase:state) || r->slot<0 || !set->commands[r->command].active ||
           !vm_test(p,state,r->conditions)) continue;
        if(r->tech) {
            if(start_tech(p,p->book.list[r->slot].key,dir)<=0) continue;
        } else {
            int old=p->book.current;
            p->book.current=0;
            if(!strike(p,r->slot)) {p->book.current=old;continue;}
            p->dir=dir;
        }
        // Two definitions may have the same name but different input sequences.
        // Consume the alternatives together so the next tick cannot repeat one press.
        for(int j=0;j<set->count;j++)
            if(!strcmp(set->commands[j].name,set->commands[r->command].name))
                set->commands[j].active=0;
        return 1;
    }
    return 0;
}
