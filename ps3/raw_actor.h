#pragma once
#include "sff.h"
#include "UniversalCharLoader.h"
#include "profile_cache.h"
// Per-load workspace. No state numbers, sprites or sounds are shared in battle.
typedef struct {int group,number;} SoundId;
typedef struct {
    int animVar,animGate,animExpected;
    int helper,bind,bx,by,arm,disarm;
    int id,anim,damage,guard,stun,pause,speed,vx,vy,airx,airy,shake,gain,air;
    SoundId sound[3];
    int targetPause,firstHit,firstElement,hitPeriod,hitElements,hitDefs;
    int heal,divisor,healAt,healEnd,exitTick;
    int next[3],onGuard[3],start[3];
    HitPalette palette;
    int badPalette,blockPause[2],firstWindow,numWindows,badWindows;
} RawState;
enum { RAW_WINDOWS=512 };
typedef struct {int source,index,value;char condition[384],expr[192];} InitialSet;
typedef struct {char expr[384];int x,y,sx,sy,anim;} BoundRule;
static struct {
    char names[9][64],unsupported[64][32];
    int kinds,initCount;
    InitialSet init[64];
    int visualCount,onlyAdd,loop;
    BoundRule visual[96];
    U8 selector[512];
    RawState states[1536];
    int windowCount;
    HitWindow windows[RAW_WINDOWS];
    int events;
    struct {int state,tick,element;SoundId sound;} play[CUE_MAX];
    int giantFwd,giantBack;
    int n,used,giant[3],start[2][3],special[9],cost[9],pose[10],frames;
    Frame decoded[SFF_MAX];
    int seen[SFF_MAX];
    // During a single load, many AIR rows reference the same SFF pixels.
    struct {unsigned source,offset,bytes;} bookPixels[SFF_MAX];
    int bookUsed;
} raw;
static int raw_int(const char *p,int low,int high,int fallback) {
    char *end;
    long n=strtol(p,&end,10);
    return end!=p && (!*end || *end==',') && n>=low && n<=high?(int)n:fallback;
}
static int fixed_num(const char *p,int mul,int fallback) {
    char *end;
    double x=strtod(p,&end);
    return end!=p && (!*end || *end==',') && x>=-100 && x<=100?(int)(x*mul):fallback;
}
static void compact_line(char *p) {
    char *d=p;
    for(;*p;p++) if(!isspace((unsigned char)*p)) *d++=tolower((unsigned char)*p);
    *d=0;
}
static RawState *raw_state(int id) {
    for(int j=0;j<raw.n;j++) if(raw.states[j].id==id) return raw.states+j;
    return NULL;
}
static void raw_sound(SoundId *s,const char *v) {
    if(*v=='s') sscanf(v+1,"%5d,%5d",&s->group,&s->number);
}
typedef struct {
    char kind[32],value[192],trig[5][320],name[64],sequence[64];
    int vel,unknownTrigger,invalid,varIndex;
    int image,sx,sy,attached,persistent,onTop;
    int child,childId,origin,px,py,position,moveType;
    HitWindow hit;
} Block;
#include "MugenCombatAnalyzer.h"
#include "raw_forms.h"
#include "raw_impact.h"
#include "raw_windows.h"
// Parse only an entire literal predicate. Never treat an expression,
// e.g. Time = 0 && Var(2), as a literal keyframe.
static int literal_tick(const char *s,int *element) {
    int n;char tail;
    *element=0;
    if(!strcmp(s,"&(1)") || !strcmp(s,"&(!time)")) return 0;
    if(sscanf(s,"&(time=%4d%c",&n,&tail)==2 && tail==')' && !strchr(s+2,'(') &&
       n>=0 && n<=480 && strchr(s,')')[1]==0) return n;
    if(sscanf(s,"&(animelem=%4d%c",&n,&tail)==2 && tail==')' &&
       n>0 && n<=256 && strchr(s,')')[1]==0) {*element=n;return 0;}
    return -1;
}
// Accept a whole literal schedule only. Unknown predicates never arm
// additional hits. An element refers to a 1-based AIR row.
static void raw_schedule(RawState *st,const Block *b) {
    st->hitElements=st->hitPeriod=0;
    if(++st->hitDefs!=1 || *b->trig[0] || b->unknownTrigger) return;
    int period=0,phase=-1,used=0;
    const char *expr=b->trig[1];
    if(!*b->trig[2] && !*b->trig[3] && !*b->trig[4]) {
        if(sscanf(expr,"&(timemod=%3d,%3d)%n",&period,&phase,&used)!=2 || !used) {
            used=0;
            if(sscanf(expr,"&(time%%%3d=%3d)%n",&period,&phase,&used)!=2) used=0;
        }
        if(used && !expr[used] && period>0 && period<=480 && phase>=0 && phase<period) {
            st->firstHit=phase;st->hitPeriod=period;st->firstElement=0;
            return;
        }
    }
    unsigned mask=0;
    for(int i=1;i<5;i++) {
        const char *v=b->trig[i];
        if(!*v) continue;
        if(strncmp(v,"&(",2)) return;
        v+=2;
        for(;;) {
            int el=0;used=0;
            if(sscanf(v,"animelem=%2d%n",&el,&used)!=1 || !used || el<1 || el>30) return;
            mask|=1u<<(el-1);v+=used;
            if(!strcmp(v,")")) break;
            if(strncmp(v,"||",2)) return;
            v+=2;
        }
    }
    if(mask && (mask&(mask-1))) st->hitElements=(int)mask;
}
// Store a complete literal PlaySnd schedule or none of it. A rejected
// condition must not accidentally become the voice at tick zero.
static void raw_play_schedule(const Block *b,const RawState *st) {
    SoundId id;char tail;
    const char *v=b->value+(*b->value=='s');
    if(b->unknownTrigger || sscanf(v,"%5d,%5d%c",&id.group,&id.number,&tail)!=2 ||
       id.group<0 || id.number<0) return;
    int ticks[96],elements[96],n=0;
    int span=480,used=0,period=0,phase=0;
    if(*b->trig[0]) {
        if(sscanf(b->trig[0],"&(time<%3d)%n",&span,&used)!=1 || !used ||
           b->trig[0][used] || span<1 || span>480) return;
    }
    used=0;
    if(sscanf(b->trig[1],"&(timemod=%3d,%3d)%n",&period,&phase,&used)==2 &&
       used && !b->trig[1][used]) {
        // Only bounded repeats, with a literal end and no other groups.
        if(!*b->trig[0] || *b->trig[2] || *b->trig[3] || *b->trig[4] ||
           period<1 || phase<0 || phase>=period) return;
        for(int t=phase;t<span;t+=period) {
            if(n>=96)return;
            ticks[n]=t;elements[n++]=0;
        }
    } else {
        if(*b->trig[0])return;
        for(int g=1;g<=4;g++) {
            if(!*b->trig[g])continue;
            int el,t=literal_tick(b->trig[g],&el);
            if(t<0)return;
            int j=0;
            while(j<n && (ticks[j]!=t || elements[j]!=el))j++;
            if(j==n){ticks[n]=t;elements[n++]=el;}
        }
    }
    if(n>CUE_MAX-raw.events)return;
    for(int i=0;i<n;i++) {
        int k=raw.events++;
        raw.play[k].state=st->id;raw.play[k].sound=id;
        raw.play[k].tick=ticks[i];raw.play[k].element=elements[i];
    }
}
static void parse_block(Block *b,RawState *st,int cmd) {
    if(!strcmp(b->kind,"command") && *b->name) {
        char sequence[64]={0};
        int n=0;
        for(char *t=b->sequence;*t;t++) if(!strchr("~$/",*t)) sequence[n++]=*t;
        const char *prefix[]={"d,df,f,","d,db,b,","d,f,","d,b,","d,"};
        for(int i=0;i<5;i++) {
            unsigned len=strlen(prefix[i]);
            if(!strncmp(sequence,prefix[i],len) && n==len+1 && sequence[len]>='a' && sequence[len]<='c') {
                int key=(i==4?6:3*(i%2))+sequence[len]-'a';
                strcpy(raw.names[key],b->name);
            }
        }
        return;
    }
    if(!st && !cmd && strstr(b->trig[0],"stateno=3401||stateno=3420||stateno=3421")
        && !strcmp(b->kind,"changestate")) {
        for(int j=0;j<3;j++) {
            char key[]="command=\"a\"";key[9]+=j;
            if(strstr(b->trig[1],key)) raw.giant[j]=raw_int(b->value,1,999999,0);
        }
    }
    if(!st && !cmd) return;
    if(st && !b->unknownTrigger && !*b->trig[2] && !*b->trig[3] && !*b->trig[4]) {
        int el,t=literal_tick(b->trig[1],&el);
        // Local state 3440 overrides [Velocity] for the playable giants.
        if(st->id==3440 && !strcmp(b->kind,"velset") && !el && !t) {
            if(!strcmp(b->trig[0],"&(command=\"holdfwd\")") && b->vel>0) raw.giantFwd=b->vel;
            if(!strcmp(b->trig[0],"&(command=\"holdback\")") && b->vel<0) raw.giantBack=b->vel;
        }
        if(!*b->trig[0] && !el && t>=0) {
            if(!strcmp(b->kind,"helper") && !t && b->origin && b->child>0 &&
               b->childId==b->child && b->position && !b->px && !b->py)
                st->helper=st->helper?-1:b->child;
            if(!strcmp(b->kind,"bindtoroot") && !strcmp(b->trig[1],"&(1)") && b->position) {
                st->bind=1;st->bx=b->px;st->by=b->py;
            }
            if(!strcmp(b->kind,"statetypeset") && t>0) {
                if(b->moveType=='a') st->arm=t;
                if(b->moveType=='i') st->disarm=t;
            }
        }
        if(!strcmp(b->kind,"changeanim") && !el && !t && !st->animVar) {
            int v,k,expected,n=0,end=0;
            if(sscanf(b->value,"anim+(var(%2d))%n",&v,&n)==1 && n && !b->value[n] && (unsigned)v<60 &&
               sscanf(b->trig[0],"&(var(%2d)=%6d)%n",&k,&expected,&end)==2 && end &&
               !b->trig[0][end] && (unsigned)k<60) {
                st->animVar=v+1;st->animGate=k+1;st->animExpected=expected;
            }
        }
    }
    // A timed self-heal is valid without an attacking Clsn1. Only
    // unconditional literal controllers enter this fast path.
    if(st && !*b->trig[0] && !*b->trig[2] && !*b->trig[3] && !*b->trig[4]) {
        int el,at=literal_tick(b->trig[1],&el);
        if(!strcmp(b->kind,"changestate") && !strcmp(b->value,"0") && !el && at>0)
            st->exitTick=at;
        if(!strcmp(b->kind,"lifeadd") && !st->heal && !el && !strchr(b->value,',')) {
            int divisor=!strncmp(b->value,"lifemax/",8);
            int amount=raw_int(b->value+(divisor?8:0),1,999,0);
            int end=at+1,parsed=0,x,y;
            if(sscanf(b->trig[1],"&(time>=%4d)%n",&x,&parsed)==1 && parsed && !b->trig[1][parsed]) {
                at=x;end=480;
            } else if(sscanf(b->trig[1],"&(time=[%4d,%4d])%n",&x,&y,&parsed)==2 && parsed && !b->trig[1][parsed]) {
                at=x;end=y+1;
            }
            if(at>0 && at<end && end<=480 && amount) {
                st->heal=amount;st->divisor=divisor;st->healAt=at;st->healEnd=end;
            }
        }
    }
    if(st && !strcmp(b->kind,"playsnd")) {
        int prior=raw.events;
        raw_play_schedule(b,st);
        if(prior<raw.events && st->sound[0].group<0) raw_sound(st->sound,b->value);
    }
    if(st && !strcmp(b->kind,"hitdef")) {
        if(!st->hitDefs) st->firstWindow=raw.windowCount;
        if(!st->badWindows && !collect_elements(st,b)) {
            st->badWindows=1;raw.windowCount=st->firstWindow;st->numWindows=0;
        }
        raw_schedule(st,b);
    }
    if(st && !strcmp(b->kind,"hitdef") && !*b->trig[2] && !*b->trig[3] && !*b->trig[4]) {
        int element,tick=literal_tick(b->trig[1],&element);
        if(tick>=0) {st->firstHit=tick;st->firstElement=element;}
    }
    if(st && !strcmp(b->kind,"velset") && strstr(b->trig[1],"time=0")) st->speed=b->vel;
    if(strcmp(b->kind,"changestate")) return;
    int to=raw_int(b->value,1,999999,0);
    if(!to) return;
    for(int group=1;group<=2 && b->trig[group][0];group++) {
        char t[660];snprintf(t,sizeof t,"%s&%s",b->trig[0],b->trig[group]);
        if(strstr(t,"ailevel>") || strstr(t,"random") || strstr(t,"var(2)=1") ||
           strstr(t,"var(5)=1") || strstr(t,"var(59)=1") || strstr(t,"numhelper")) continue;
        char *cost=strstr(t,"power>=");
        if(cmd && (!strstr(t,"ctrl") || (!cost && strstr(t,"command=\"holddown\"")))) continue;
        if(cmd && cost) {
            for(int j=0;j<9;j++) {
                char simple[]="command=\"a\"";simple[9]+=j%3;
                int crouch=j>=6 && strstr(t,"command=\"holddown\"") && strstr(t,simple);
                char name[90];snprintf(name,sizeof name,"command=\"%s\"",raw.names[j]);
                if((crouch || (*raw.names[j] && strstr(t,name))) && !raw.special[j]) {
                    raw.special[j]=to;
                    raw.cost[j]=raw_int(cost+7,1,9000,0);
                    if(!raw.cost[j]) raw.cost[j]=strtol(cost+7,NULL,10);
                }
            }
            continue;
        }
        for(int j=0;j<3;j++) {
            char cond[]="command=\"a\"";cond[9]+=j;
            if(!strstr(t,cond)) continue;
            if(cmd) {
                int air=!!strstr(t,"statetype=a");
                if(!raw.start[air][j]) raw.start[air][j]=to;
            } else if(st && (strstr(t,"movehit") || strstr(t,"movecontact"))) {
                if(!st->next[j]) st->next[j]=to;
                if(strstr(t,"movecontact") && !st->onGuard[j]) st->onGuard[j]=to;
                char *when=strstr(t,"time>=");
                if(when) st->start[j]=strtol(when+6,NULL,10);
            }
        }
    }
}
static void overlay_rule(const Block *,int);
static void script_file(FILE *f,Actor *p,int cmd) {
    char line[1024];
    RawState *s=NULL;
    Block b={0};
    int head=0,source=cmd?-1:-99;
    for(int lines=0;lines<100000 && fgets(line,sizeof line,f);lines++) {
        char *k=clean(line);compact_line(k);
        if(*k=='[') {
            if(source>=-3) {graph_edge(&p->cmd,&b,source);initial_controller(p,&b,source);overlay_rule(&b,source);}
            parse_block(&b,s,cmd);
            memset(&b,0,sizeof b);head=0;
            if(!strcmp(k,"[command]")) strcpy(b.kind,"command");
            if(!strncmp(k,"[statedef",9)) {
                s=NULL;
                int n;
                source=sscanf(k+9,"%6d",&n)==1?n:-99;
                if(!cmd && sscanf(k+9,"%6d",&n)==1 && n>=0 && !raw_state(n) && raw.n<1536) {
                    s=raw.states+raw.n++;s->id=n;s->anim=-1;s->stun=12;
                    s->palette=(HitPalette){.mul={256,256,256},.color=256};
                    s->blockPause[0]=s->blockPause[1]=-1;
                    for(int j=0;j<3;j++) s->sound[j].group=-1;
                    head=1;
                }
            }
            continue;
        }
        char *v=assignment(k);
        if(!v) continue;
        if(!cmd && !s && source< -3 && strncmp(k,"trigger",7) && strcmp(k,"value") && strcmp(k,"type")) {
            int n=fixed_num(v,4000,0);
            if(!strcmp(k,"xscale") && n>0 && n<=12000) p->motion.sx=n;
            if(!strcmp(k,"yscale") && n>0 && n<=12000) p->motion.sy=n;
            if(!strcmp(k,"walk.fwd") && n>0) p->motion.forward=n;
            if(!strcmp(k,"walk.back") && n<0) p->motion.back=-n;
            if(!strcmp(k,"jump.fwd") && n>0) p->poses.jumpFwd=n;
            if(!strcmp(k,"jump.back") && n<0) p->poses.jumpBack=n;
            if(!strcmp(k,"yaccel") && n>0) p->motion.gravity=n;
            if(!strcmp(k,"jump.neu") && strchr(v,',')) p->motion.jump=fixed_num(strchr(v,',')+1,4000,-36000);
            if(!strcmp(k,"ground.front") && n>0) p->motion.front=n/1000;
            if(!strcmp(k,"ground.back") && n>0) p->motion.rear=n/1000;
            if(!strcmp(k,"height") && n>0) p->motion.height=n/1000;
            continue;
        }
        if(head && s) {
            if(!strcmp(k,"anim")) {
                int base,index,n=0;
                if(sscanf(v,"%6d+(var(%2d))%n",&base,&index,&n)==2 && n && !v[n] &&
                   (unsigned)index<60 && base>=0) {
                    s->anim=base;s->animVar=index+1;
                    if((unsigned)base<sizeof raw.selector) raw.selector[base]=index+1;
                    continue;
                }
                char *offset=strstr(v,"+var(");
                if(offset) {
                    pose_selector(v);
                    int index,n=0;
                    if(sscanf(offset,"+var(%2d)%n",&index,&n)==1 && n && !offset[n] && (unsigned)index<60) {
                        s->animVar=index+1;*offset=0;
                    }
                }
                s->anim=raw_int(v,0,999999,-1);
            }
            if(!strcmp(k,"poweradd")) s->gain=raw_int(v,-9000,9000,0);
            if(!strcmp(k,"type")) s->air=!strcmp(v,"a");
            continue;
        }
        if(!strcmp(k,"type")) {
            snprintf(b.kind,sizeof b.kind,"%.31s",v);
            if(!strcmp(v,"hitdef")) {
                b.hit.stun=12;b.hit.recover=1;
                b.hit.fx=(HitPalette){.mul={256,256,256},.color=256};
                b.hit.sound[0][0]=b.hit.sound[3][0]=-1;
            }
            if(!head && source>=-3 && strcmp(v,"hitdef") && strcmp(v,"velset") &&
               strcmp(v,"playsnd") && strcmp(v,"changestate") && strcmp(v,"selfstate")) {
                int j=0;
                while(j<raw.kinds && strcmp(b.kind,raw.unsupported[j])) j++;
                if(j==raw.kinds && j<64) strcpy(raw.unsupported[raw.kinds++],b.kind);
            }
        }
        if(!strcmp(k,"anim")) b.image=raw_int(v,1,999999,0);
        if(!strcmp(k,"bindtime")) b.attached=!strcmp(v,"-1");
        if(!strcmp(k,"removetime")) b.persistent=!strcmp(v,"-1");
        if(!strcmp(k,"ontop")) b.onTop=!strcmp(v,"1");
        if(!strcmp(k,"scale") && strchr(v,',')) {
            b.sx=fixed_num(v,1000,0);b.sy=fixed_num(strchr(v,',')+1,1000,0);
        }
        if(!strcmp(k,"id")) b.childId=raw_int(v,1,999999,0);
        if(!strcmp(k,"stateno")) b.child=raw_int(v,1,999999,0);
        if(!strcmp(k,"postype")) b.origin=!strcmp(v,"p1");
        if(!strcmp(k,"movetype")) b.moveType=v[0];
        if(!strcmp(k,"pos")) {
            int n=0;
            b.position=sscanf(v,"%6d,%6d%n",&b.px,&b.py,&n)==2 && n && !v[n];
        }
        if(!strcmp(k,"v")) b.varIndex=raw_int(v,0,59,-1)+1;
        if(!strcmp(k,"value")) {
            if(strlen(v)>=sizeof b.value) {b.invalid=1;b.value[0]=0;}
            else strcpy(b.value,v);
            if(s && !strcmp(b.kind,"changeanim")) pose_selector(v);
        }
        if(!strcmp(k,"name")) snprintf(b.name,sizeof b.name,"%.63s",v);
        if(!strcmp(k,"command")) snprintf(b.sequence,sizeof b.sequence,"%.63s",v);
        if(!strcmp(k,"x")) b.vel=fixed_num(v,4000,0);
        if(!strncmp(k,"trigger",7)) {
            int g=!strcmp(k+7,"all")?0:raw_int(k+7,1,4,-1);
            if(g<0) b.unknownTrigger=1;
            if(g>=0) {
                size_t n=strlen(b.trig[g]);
                // Each trigger line is a separate AND clause, even if it contains OR.
                if(n+strlen(v)+4<=sizeof b.trig[g]) {
                    char *out=b.trig[g]+n;
                    *out++='&';*out++='(';memcpy(out,v,strlen(v));out+=strlen(v);
                    *out++=')';*out=0;
                } else {strcpy(b.trig[g],"&unknown");p->cmd.skipped++;}
            }
        }
        if(!s || strcmp(b.kind,"hitdef")) continue;
        window_field(&b,k,v);
        char *y=strchr(v,',');
        if(!strncmp(k,"palfx.",6) && !raw_palette(&s->palette,k+6,v)) s->badPalette=1;
        if(!strcmp(k,"guard.pausetime") && !raw_vector(v,s->blockPause,2,0,90)) {
            s->blockPause[0]=s->blockPause[1]=-1;
            p->cmd.skipped++;
        }
        if(!strcmp(k,"damage")) {s->damage=raw_int(v,0,999,0);s->guard=y?raw_int(y+1,0,999,0):0;}
        if(!strcmp(k,"pausetime")) {
            s->pause=raw_int(v,0,120,0);
            s->targetPause=y?raw_int(y+1,0,120,s->pause):s->pause;
        }
        if(!strcmp(k,"ground.hittime")) s->stun=raw_int(v,0,300,12);
        if(!strcmp(k,"ground.velocity")) {s->vx=fixed_num(v,4000,0);s->vy=y?fixed_num(y+1,4000,0):0;}
        if(!strcmp(k,"air.velocity")) {s->airx=fixed_num(v,4000,0);s->airy=y?fixed_num(y+1,4000,0):0;}
        if(!strcmp(k,"envshake.time")) s->shake=raw_int(v,0,90,0);
        if(!strcmp(k,"hitsound")) raw_sound(s->sound+1,v);
        if(!strcmp(k,"guardsound")) raw_sound(s->sound+2,v);
    }
    if(source>=-3) {graph_edge(&p->cmd,&b,source);initial_controller(p,&b,source);overlay_rule(&b,source);}
    parse_block(&b,s,cmd);
}
static int raw_pixels(Frame *r,int g,int i,Actor *p) {
    if(g<0) {r->w=r->h=1;return 1;}
    int id=sprite_id(g,i);
    if(id<0) return 0;
    Frame *a=raw.decoded+id;
    if(!raw.seen[id]) {
        int w,h;
        if(!decode_sprite(id,&w,&h)) return 0;
        int left=w,right=0,top=h,bottom=0,pitch=w;
        for(int y=0;y<h;y++) for(int x=0;x<w;x++) if(stage_pixel(y*w+x)&255) {
            if(x<left) left=x;
            if(x>=right) right=x+1;
            if(y<top) top=y;
            bottom=y+1;
        }
        if(!bottom) {r->w=r->h=1;return 1;}
        w=right-left;h=bottom-top;
        if(w*h>5000000-raw.used) return 0;
        *a=(Frame){.offset=raw.used*4,.w=w,.h=h,.x=sprites.rec[id].x-left,.y=sprites.rec[id].y-top};
        // Large indexed effects need only their visible rectangle. Expand
        // directly from the shared index plane into this fighter's atlas.
        for(int y=0;y<h;y++) {
            int at=(y+top)*pitch+left;
            uint32_t *dst=p->pixels+raw.used+y*w;
            if(bigIndexed) for(int x=0;x<w;x++) dst[x]=stage_pixel(at+x);
            else memcpy(dst,rgba+at,w*4);
        }
        raw.used+=w*h;raw.seen[id]=1;
    }
    r->w=a->w;r->h=a->h;r->offset=a->offset;
    r->x+=r->flip?a->x-a->w:-a->x;r->y-=a->y;
    return 1;
}
// AIR collision defaults last until the next declaration. Local boxes last one frame.
typedef struct {int n;Rect r[16];} Boxes;
static int air_action(FILE *f,int anim,Actor *p,Frame *out,int limit) {
    if(anim<0) return 0;
    rewind(f);
    int found=0,n=0,kind=0;
    raw.loop=0;raw.onlyAdd=1;
    Boxes defaults[2]={0},local[2]={{-1,{{0}}},{-1,{{0}}}},*boxes=NULL;
    char line[1024];
    while(fgets(line,sizeof line,f)) {
        char *s=clean(line);compact_line(s);
        if(*s=='[') {
            if(found) break;
            int id;
            found=sscanf(s,"[beginaction%6d",&id)==1 && id==anim;
        } else if(found && !strncmp(s,"clsn",4) && (s[4]=='1'||s[4]=='2')) {
            kind=s[4]-'1';
            if(strchr(s,':')) {
                boxes=strstr(s,"default")?defaults+kind:local+kind;
                boxes->n=0;
            } else if(boxes && strchr(s,'=')) {
                int l,t,r,b;
                if(boxes->n>=16 || sscanf(strchr(s,'=')+1,"%6d,%6d,%6d,%6d",&l,&t,&r,&b)!=4) return 0;
                boxes->r[boxes->n++]=(Rect){l<r?l:r,t<b?t:b,l<r?r:l,t<b?b:t};
            }
        } else if(found) {
            if(!strcmp(s,"loopstart")) {raw.loop=n;continue;}
            int g,i,x,y,t;char flip=0;
            if(sscanf(s,"%6d,%6d,%6d,%6d,%6d,%c",&g,&i,&x,&y,&t,&flip)<5 || !t) continue;
            if(n>=limit || t>32767) return 0;
            const char *blend=strrchr(s,',');
            if(!blend || strcmp(blend,",a")) raw.onlyAdd=0;
            Frame *r=out+n++;
            *r=(Frame){.x=x,.y=y,.time=t<0?8:t,.flip=flip=='h'};
            if(!raw_pixels(r,g,i,p)) return 0;
            for(int j=0;j<2;j++) {
                Boxes *q=local[j].n<0?defaults+j:local+j;
                memcpy(j?r->hurt:r->attack,q->r,q->n*sizeof(Rect));
                if(j) r->nh=q->n;else r->na=q->n;
                local[j].n=-1;
            }
            if(t<0) {raw.loop=n-1;break;}
        }
    }
    return n;
}
// WAV entries are addressed by (group, sample) in this folder's own SND.
static int pcm(FILE *f,SoundId id,int16_t *out,int capacity,int rate) {
    U8 r[24];
    if(id.group<0 || !get_at(f,0,r,24) || memcmp(r,"ElecbyteSnd",11)) return 0;
    unsigned n=le32(r+16),off=le32(r+20);
    for(unsigned i=0;i<n && i<8192 && off;i++) {
        if(!get_at(f,off,r,16)) break;
        if(le32(r+8)!=(unsigned)id.group || le32(r+12)!=(unsigned)id.number) {off=le32(r);continue;}
        unsigned size=le32(r+4);
        if(size<44 || size>sizeof packed || !get_at(f,off+16,packed,size) ||
           memcmp(packed,"RIFF",4) || memcmp(packed+8,"WAVE",4)) break;
        unsigned hz=0,channels=0,bytes=0;
        for(unsigned j=12;j+8<=size;) {
            U8 *c=packed+j+8;
            unsigned len=le32(c-4);
            if(len>size-j-8) return 0;
            if(!memcmp(c-8,"fmt ",4) && len>=16 && le16(c)==1) {
                channels=le16(c+2);hz=le32(c+4);bytes=le16(c+14)/8;
            }
            if(!memcmp(c-8,"data",4) && hz>=4000 && hz<=192000 &&
               (channels==1 || channels==2) && (bytes==1 || bytes==2)) {
                int k=0;
                for(;k<capacity;k++) {
                    unsigned x=(uint64_t)k*hz/rate*channels*bytes;
                    if(x+bytes>len) break;
                    out[k]=bytes==1?((int)c[x]-128)*256:(int16_t)le16(c+x);
                }
                return k;
            }
            j+=8+len+(len&1);
        }
        break;
    }
    return 0;
}
static int portrait_from_sff(int side,uint32_t *dst,int w,int h,int hud) {
    int iw,ih;
    // The Battle Climax screenpack keeps both HUD panels in 9000,95.
    // A character without this layout uses its own small portrait.
    if(hud && w==240 && h==138 && decode_sprite(sprite_id(9000,95),&iw,&ih) &&
       iw==1280 && ih==168) {
        int ox=402+(side?240:0);
        for(int y=0;y<h;y++) for(int x=0;x<w;x++) dst[y*w+x]=stage_pixel(y*iw+ox+x);
        return 1;
    }
    if(!decode_sprite(sprite_id(9000,hud || w<=43?0:1),&iw,&ih) &&
       !decode_sprite(sprite_id(9000,0),&iw,&ih) && !decode_sprite(sprite_id(0,0),&iw,&ih)) return 0;
    memset(dst,0,w*h*4);
    // The PC screenpack uses one indexed atlas for both panels. Sample it
    // through the SFF palette, without allocating a multi-megabyte RGBA copy.
    int id=sprite_id(9000,1);
    if(!hud && w>43 && id>=0 && iw>=2*w && ih>=h) {
        int ox=sprites.rec[id].x+(side?-w+1:-1),oy=sprites.rec[id].y;
        if(ox>=0 && ox+w<=iw && oy>=0 && oy+h<=ih) {
            for(int y=0;y<h;y++) for(int x=0;x<w;x++)
                dst[y*w+x]=stage_pixel((oy+y)*iw+ox+x);
            return 1;
        }
    }
    int rw=w,rh=ih*w/iw;
    if(rh>h) {rw=iw*h/ih;rh=h;}
    for(int y=0;y<rh;y++) for(int x=0;x<rw;x++) {
        unsigned c=stage_pixel((y*ih/rh)*iw+(side?rw-1-x:x)*iw/rw);
        dst[(y+(h-rh)/2)*w+x+(w-rw)/2]=(hud || w>43)?c:c>>8;
    }
    return 1;
}
int raw_face(int id,int side,unsigned *dst,int w,int h) {
    const char *path=source_def(0,id);
    Def def;char file[384];
    if(!path || !read_def(path,&def,0) || !resolve_def(file,path,def.sprite) || !sff_open(file)) return 0;
    load_act(path,&def);
    int ok=portrait_from_sff(side,dst,w,h,0);
    sff_close();return ok;
}
static int raw_slot(const Actor *p,int id) {
    if(id>0) for(int k=0;k<13;k++) if(p->motion.attack[k]==id) return k;
    return -1;
}
static int import_attack(Actor *p,FILE *air,int k,int id) {
    RawState *s=raw_state(id);
    if(!s || !s->damage || raw_slot(p,id)>=0 || p->motion.attack[k]) return 0;
    Frame *r=p->frames+raw.frames;
    int count=air_action(air,s->anim,p,r,36),active=0;
    for(int j=0;j<count;j++) active|=r[j].na;
    if(!count || !active) return 0;
    int state=k<2?LIGHT+k:EXTRA1+k-2;
    p->first[state]=raw.frames;raw.frames+=count;p->count[state]=count;p->active[state]=active;
    p->motion.attack[k]=id;
    p->motion.hit[k].damage=s->damage;p->motion.hit[k].chip=s->guard;
    p->motion.hit[k].pause=s->pause;p->motion.hit[k].stun=s->stun;
    p->motion.impact[k].ground=p->motion.impact[k].guard=s->vx;p->motion.impact[k].speed=s->speed;
    p->motion.reaction[k].launch=s->vy;p->motion.reaction[k].airX=s->airx;
    p->motion.reaction[k].airY=s->airy;p->motion.reaction[k].shake=s->shake;
    p->gain[k]=s->gain>0?s->gain:0;
    return 1;
}
static RawState *raw_bound(const RawState *s) {
    if(!s || s->damage || s->helper<=0 || s->air) return NULL;
    RawState *a=raw_state(s->helper);
    return a && a->bind && a->damage && a->arm && a->disarm>a->arm && a->disarm<=480?a:NULL;
}
static int raw_animations(Actor *p,FILE *air) {
    int poses[8]={0,20,41,130,-1,-1,5000,5110};
    if((!raw.start[0][0] || !raw_state(raw.start[0][0])) && raw.giant[0]==3430)
        memcpy(raw.start[0],raw.giant,sizeof raw.giant);
    if(raw.start[0][0]==3430) {
        int giant[8]={3450,3460,3465,3470,-1,-1,3450,3465};
        memcpy(poses,giant,sizeof poses);
        if(raw.giantFwd) p->poses.jumpFwd=raw.giantFwd;
        if(raw.giantBack) p->poses.jumpBack=raw.giantBack;
    }
    for(int i=0;i<8;i++) {
        if(poses[i]<0) continue;
        Frame *r=p->frames+raw.frames;
        int n=air_action(air,initial_pose(p,poses[i]),p,r,36);
        if(!n && !i && initial_pose(p,0)==0) n=air_action(air,1,p,r,36);
        if(!n && !i) return 0;
        p->loopStart[i]=n?(raw.loop<n?raw.loop:0):p->loopStart[IDLE];
        p->first[i]=n?raw.frames:0;p->count[i]=n?n:p->count[0];raw.frames+=n;
    }
    int rules=0;
    for(int a=0;a<2;a++) for(int j=0;j<3;j++) {
        int id=raw.start[a][j];
        import_attack(p,air,a?10+j:j,id);
        int k=raw_slot(p,id);
        if(k<0) continue;
        U8 *r=p->rules[rules++];
        r[0]=(k+1)<<4;r[1]=1<<j;r[2]=1+a;r[12]=r[13]=255;
    }
    for(int j=0;j<9;j++) {
        int cost=raw.cost[j],k=cost>=2000?5:4;
        // The two legacy starter slots only consume one HitDef.
        // Preserve timed re-arming by loading those specials as techniques.
        RawState *move=raw_state(raw.special[j]);
        if(move && !move->air && cost>0 && (move->hitElements || move->hitPeriod)) continue;
        if(cost>=0 && cost<=9000 && import_attack(p,air,k,raw.special[j])) {
            p->motion.cost[k-4]=cost;
            p->recipe[k-4]=j+1;
        }
    }
    for(int pass=0;pass<13;pass++) {
        int added=0;
        for(int k=0;k<13;k++) {
            RawState *s=raw_state(p->motion.attack[k]);
            if(!s || !s->id) continue;
            for(int j=0;j<3;j++) {
                int t=s->next[j],slot=raw_slot(p,t);
                if(!t) continue;
                if(slot<0) {
                    for(int q=k>=10?10:3;q<(k>=10?13:10);q++) if(q!=4 && q!=5 && !p->motion.attack[q]) {
                        added+=import_attack(p,air,q,t);break;
                    }
                    slot=raw_slot(p,t);
                }
                if(slot>=0 && s->start[j]>=0 && s->start[j]<=127)
                    p->motion.script[k].link[j]=(slot+1)|((raw_slot(p,s->onGuard[j])+1)<<8)|s->start[j]*0x01010000;
            }
        }
        if(!added) break;
    }
    if(raw.start[0][0]==3430 && p->count[GUARD]) {
        Frame *guard=p->frames+p->first[GUARD];
        for(int j=0;j<raw.frames;j++) if(!p->frames[j].nh && guard->nh) {
            p->frames[j].nh=guard->nh;memcpy(p->frames[j].hurt,guard->hurt,sizeof guard->hurt);
        }
    }
    int intro=initial_intro();
    for(int j=0;j<3;j++) {
        int track=j?7+j:0,anim=j==1?100:j==2?500:intro;
        RawState *s=raw_state(anim);
        if(s && s->anim>=0) anim=s->anim;
        int a=j*24;
        int n=air_action(air,anim,p,p->art+a,24);
        p->artFirst[track]=a;
        int pos=raw.pose[0];
        for(int i=0;i<n;i++) {
            Frame *r=p->art+a+i;
            int pixels=r->w*r->h;
            if(pixels>375000-pos) {n=0;break;}
            memcpy(p->artPixels+pos,p->pixels+r->offset/4,pixels*4);
            r->offset=pos*4;pos+=pixels;
        }
        p->artCount[track]=n;
        if(n) raw.pose[0]=pos;
    }
    // Same AIR action order as poses.bin. Keep decoded pixels local to this fighter.
    {
        int giant=raw.start[0][0]==3430;
        static const int ids[REST]={10,11,12,40,41,42,43,44,47,100,500,501,20,110,7015};
        PoseSet *bank=&p->poses;
        int used=0;
        for(int j=giant?WALK_BACK:0;j<=WALK_BACK;j++) {
            if(j>=REST && j!=WALK_BACK) continue;
            int first=j*32;
            Frame *out=bank->frames+first;
            int anim=j==WALK_BACK?(giant?3461:21):ids[j];
            int n=air_action(air,initial_pose(p,anim),p,out,32);
            if(j==WALK_BACK) {
                // raw_pixels already copied this fighter's RGBA to its body
                // atlas. Reuse it, even when a giant exceeds the pose buffer.
                bank->walkBody=1;
                bank->loop[j]=raw.loop<n?raw.loop:0;
                bank->count[j]=n;
                bank->first[j]=first;
                for(int t=0;t<n;t++) bank->length[j]+=out[t].time;
                continue;
            }
            int bytes=0;
            for(int t=0;t<n;t++) bytes+=out[t].w*out[t].h;
            if(bytes>375000-used) continue;
            bank->loop[j]=raw.loop<n?raw.loop:0;
            bank->count[j]=n;
            bank->first[j]=first;
            for(int t=0;t<n;t++) {
                Frame *r=out+t;
                int size=r->w*r->h;
                memcpy(bank->pixels+used,p->pixels+r->offset/4,size*4);
                r->offset=used*4;used+=size;
                bank->length[j]+=r->time;
            }
        }
    }
    return rules>0 || raw_bound(raw_state(raw.start[0][0]))!=NULL;
}
#include "raw_tech.h"
#include "raw_overlay.h"
static int raw_load(Actor *p,const char *path,int side) {
    Def d;char file[384];
    if(!universal_def(path,&d,NULL)) return 0;
    memset(p,0,sizeof *p);memset(&raw,0,sizeof raw);raw.used=1;
    p->motion.sx=p->motion.sy=4000;p->motion.forward=p->motion.back=12000;
    p->motion.jump=-36000;p->motion.gravity=1760;p->motion.friction=850;
    p->motion.front=p->motion.rear=p->motion.airFront=p->motion.airRear=52;
    p->motion.height=220;p->motion.edge[0]=0x434e5302;p->scale=1;
    for(int j=0;j<=d.count;j++) {
        if(!resolve_def(file,path,j?d.states[j-1]:d.cmd)) return 0;
        FILE *f=fopen(file,"rb");
        if(!f) return 0;
        if(!j) command_file(f,&p->cmd);
        script_file(f,p,!j);fclose(f);
    }
    if(common_path(file,path,d.common)) {
        FILE *shared=fopen(file,"rb");
        if(shared) {script_file(shared,p,0);fclose(shared);}
    }
    if(!resolve_def(file,path,d.sprite) || !sff_open(file)) return 0;
    load_act(path,&d);
    initial_form(p);
    portrait_from_sff(side,p->portrait,240,138,1);
    FILE *air=resolve_def(file,path,d.air)?fopen(file,"rb"):NULL;
    int ok=air && raw_animations(p,air);
    if(ok) for(int j=0;j<9;j++) raw_technique(p,air,j);
    if(ok) {
        link_commands(p,air);raw_impacts(p);read_overlays(p,air);
        if(!p->rules[0][0]) {
            ok=0;
            for(int i=0;i<p->cmd.used;i++)
                if(p->cmd.rules[i].target==raw.start[0][0] && p->cmd.rules[i].slot>=0) ok=1;
        }
    }
    if(air) fclose(air);
    sff_close();
    // Overwrite only our own per-player diagnostic, never a file inside chars/.
    FILE *report=fopen(side?ROOT "player2.log":ROOT "player1.log","wb");
    if(report) {
        fprintf(report,"%s\t%s\tstates=%d\tcmd=%d\tedges=%d\tskipped=%d\telements=%d\n",
                ok?"PARCIAL":"INCOMPATIVEL",path,raw.n,p->cmd.count,p->cmd.used,p->cmd.skipped,p->book.windows.count);
        for(int i=0;i<raw.kinds;i++) fprintf(report,"SEM_CONTROLADOR\t%s\n",raw.unsupported[i]);
        for(int i=0;i<p->cmd.used;i++) {
            const MugenRule *r=p->cmd.rules+i;
            fprintf(report,"%s\t%d -> %d\t%s\t%s\n",r->slot<0?"SEM_DESTINO":"CANDIDATO",
                    r->source,r->target,p->cmd.commands[r->command].text,r->conditions);
        }
        fclose(report);
    }
    if(!ok) return 0;
    FILE *snd=resolve_def(file,path,d.sound)?fopen(file,"rb"):NULL;
    raw_tech_audio(p,snd);
    if(snd) {
        for(int k=0;k<13;k++) {
            RawState *s=raw_state(p->motion.attack[k]);
            if(!s || !s->id) continue;
            for(int j=0;j<3;j++) p->length[k*3+j]=pcm(snd,s->sound[j],p->clips[k*3+j],8000,16000);
        }
        RawState *intro=raw_state(initial_intro());
        if(intro) p->introSamples=pcm(snd,intro->sound[0],p->introPCM,96000,12000);
        fclose(snd);
    }
    return 1;
}
