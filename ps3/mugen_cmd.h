#pragma once
#include <stdint.h>
#include <string.h>
#include <ctype.h>
#include <stdlib.h>
// Logical D-pad: U,D,B,F, then a b c x y z s. B and b are distinct.
enum { CMD_LIMIT=192, CMD_STEPS=20, MUGEN_RULES=384 };
typedef struct {uint16_t press,hold,release,charge;unsigned char wide,strict;} InputStep;
typedef struct {
    char name[64],text[96];
    InputStep steps[CMD_STEPS];
    int count,time,buffer,next,age,active,latched;
} MugenCommand;
typedef struct {
    int source,target,command,slot,cost,tech;
    char conditions[384];
} MugenRule;
typedef struct {unsigned offset;int16_t w,h,x,y,time,flip;} BoundFrame;
typedef struct {
    int x,y,sx,sy,delay,count,length,prefix;
    BoundFrame frames[24];
} BoundLayer;
typedef struct {
    BoundLayer layer[16+13]; // 16 movement tracks followed by normal attacks
    MugenCommand commands[CMD_LIMIT];
    MugenRule rules[MUGEN_RULES];
    int baseMotions,dashWindow;
    int count,used,prev,held[11],vars[60],sysvars[5],unknown,skipped;
} CommandSet;
static inline int cmd_symbol(char c) {
    const char *keys="UDBFabcxyzs";
    const char *at=strchr(keys,c);
    return c && at?1<<(at-keys):0;
}
static inline int cmd_compile(MugenCommand *c,const char *text,int time,int buffer) {
    if(!*text || strlen(text)>=sizeof c->text || time<1 || time>600 || buffer<1 || buffer>120) return 0;
    c->count=0;c->time=time;c->buffer=buffer;
    strcpy(c->text,text);
    const char *p=text;
    do {
        if(c->count>=CMD_STEPS) return 0;
        InputStep *s=&c->steps[c->count++];
        *s=(InputStep){0};
        for(;;) {
            int mode=0,mask=0;
            while(*p && strchr("/~>$",*p)) {
                if(*p=='/') mode=1;
                if(*p=='$') s->wide=1;
                if(*p=='>') s->strict=1;
                if(*p=='~') {
                    mode=2;
                    while(isdigit((unsigned char)p[1])) {
                        int n=10*s->charge+*++p-'0';
                        if(n>600) return 0;
                        s->charge=n;
                    }
                }
                p++;
            }
            if(!(mask=cmd_symbol(*p))) return 0;
            p++;
            if((mask&3) && (*p=='F' || *p=='B')) mask|=cmd_symbol(*p++);
            if(mode==1) s->hold|=mask;
            else if(mode==2) s->release|=mask;
            else s->press|=mask;
            if(*p!='+') break;
            p++;
        }
        if(!*p) return 1;
        if(*p++!=',') return 0;
    } while(*p);
    return 0;
}
static inline int cmd_match(const InputStep *s,int now,int prev,const int *held) {
    int need=s->press|s->hold,dir=need&15;
    if((now&need)!=need || (dir && !s->wide && (now&15)!=dir)) return 0;
    if(s->release) {
        if((prev&s->release)!=s->release) return 0;
        // ~D requires down itself. ~$D also permits a diagonal.
        if((s->release&15) && !s->wide && (prev&15)!=(s->release&15)) return 0;
        if((now&s->release)==s->release && (!(s->release&15) || s->wide || (prev&15)==(now&15))) return 0;
        for(int j=0;j<11;j++) if((s->release>>j&1) && held[j]<s->charge) return 0;
    }
    if(s->press && (prev&s->press)==s->press &&
       (!(s->press&15) || s->wide || (prev&15)==dir)) return 0;
    return 1;
}
// Motion timing still runs during impact. Save completions for the first
// actionable tick, without adding time to the CMD's normal buffer.
static inline void cmd_tick(CommandSet *b,int now,int stopped) {
    for(int i=0;i<b->count;i++) {
        MugenCommand *c=b->commands+i;
        if(!stopped) {
            if(c->active) c->active--;
            if(c->latched) {c->active=c->buffer;c->latched=0;}
        }
        if(c->next && ++c->age>c->time) c->next=0;
        InputStep *s=&c->steps[c->next];
        if(!cmd_match(s,now,b->prev,b->held)) {
            // Releasing Down again starts a fresh roll after an incomplete one.
            if(c->next && c->steps[0].release && cmd_match(c->steps,now,b->prev,b->held)) {
                c->age=0;
                c->next=1;
                if(c->count>2 && cmd_match(c->steps+1,now,b->prev,b->held)) c->next++;
            } else if(s->strict && (now&~b->prev)) c->next=0;
            continue;
        }
        if(!c->next) c->age=0;
        c->next++;
        // A direction and a different button can arrive in one pad sample.
        // Never let the same edge satisfy repeated taps such as F,F or a,a.
        if(c->next<c->count && (s->release || (!(s->press&~15) &&
            !((s[1].hold|s[1].press|s[1].release)&15))) &&
            cmd_match(s+1,now,b->prev,b->held)) c->next++;
        if(c->next==c->count) {
            if(stopped) c->latched=1; else c->active=c->buffer;
            c->next=0;
        }
    }
    for(int i=0;i<11;i++) b->held[i]=(now>>i&1)?(b->held[i]>=600?600:b->held[i]+1):0;
    b->prev=now;
}
static inline void cmd_update(CommandSet *b,int now) {cmd_tick(b,now,0);}
