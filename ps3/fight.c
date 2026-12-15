#include "fight.h"
#include "paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
Fight game;
_Static_assert(sizeof(Frame)==116,"AIR record size");
static int load(Actor *p,int id) {
    char path[128];
    snprintf(path,sizeof path,ROOT "p%d.gz",id);
    gzFile f=gzopen(path,"rb");
    if(!f) return 0;
    int n=0,ok=gzread(f,p,36)==36 && p->scale && p->scale<=5 && p->count[0];
    for(int i=0;ok && i<8;i++) {
        p->first[i]=n;
        if(p->count[i]>36) ok=0;
        else n+=p->count[i];
    }
    if(ok) ok=gzread(f,p->frames,n*sizeof(Frame))==n*sizeof(Frame);
    int len=ok?gzread(f,p->pixels,sizeof p->pixels):0;
    gzclose(f);
    if(len<=0) return 0;
    snprintf(path,sizeof path,ROOT "a%d.gz",id);
    f=gzopen(path,"rb");
    if(!f) return 0;
    ok=gzread(f,p->name,sizeof p->name)==sizeof p->name;
    for(int i=0;ok && i<6;i++) {
        if(i%3==0) ok=gzread(f,p->gain+i/3,4)==4;
        ok=ok && gzread(f,p->length+i,4)==4 && p->length[i]<=8000 &&
            gzread(f,p->clips[i],2*p->length[i])==2*p->length[i];
    }
    gzclose(f);
    if(!ok) return 0;
    for(int i=0;i<8;i++) {
        p->active[i]=0;
        for(int j=0;j<p->count[i];j++) {
            Frame *r=p->frames+p->first[i]+j;
            if(r->w<=0||r->h<=0||r->offset>len||r->w*r->h>(len-r->offset)/4||
               r->na<0||r->na>6||r->nh<0||r->nh>6||r->time<=0) return 0;
            p->active[i]|=r->na;
        }
    }
    for(int i=1;i<8;i++) if(!p->count[i]) {
        int alt=i==LIGHT && p->count[HEAVY]?HEAVY:i==HEAVY?LIGHT:IDLE;
        p->first[i]=p->first[alt];p->count[i]=p->count[alt];p->active[i]=p->active[alt];
    }
    return 1;
}
static void action(Actor *p,int state) {
    p->state=state;p->index=p->first[state];
    p->age=p->elapsed=p->spent=0;
}
static int enter(Menu *m,int i,int slot) {
    Actor *p=game.p+i;
    if(!load(p,m->picks[i][slot])) return 0;
    char path[128];
    snprintf(path,sizeof path,ROOT "h%d.gz",m->picks[i][slot]);
    gzFile f=gzopen(path,"rb");
    if(!f) return 0;
    int ok=1;
    for(int y=0;y<138;y++) {
        uint32_t row[480];
        if(gzread(f,row,sizeof row)!=sizeof row) {ok=0; break;}
        memcpy(p->portrait+240*y,row+(i?0:240),240*4);
    }
    gzclose(f);
    if(!ok) return 0;
    p->slot=slot;p->x=640+game.stage.start[i];p->dir=i?-1:1;
    p->cue=p->power=0;p->trail=p->hp=game.life;p->y=p->vy=p->flash=0;
    action(p,IDLE);
    return 1;
}
int begin_fight(Menu *m,int second) {
    char path[128];
    snprintf(path,sizeof path,ROOT "y%d",m->stage);
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    int ok=fread(&game.stage,sizeof game.stage,1,f)==1;
    game.floor=game.stage.floor;
    game.ticks=0;
    if(game.stage.width<=0||game.stage.height<=0||game.stage.maxZoom<=0) ok=0;
    fclose(f);
    int t=m->cfg.value[TIME];
    game.life=300+100*m->cfg.value[LIFE];
    game.time=m->mode==TRAINING?0:60*(t==11?999:t==10?99:10*t);
    game.endTick=game.paused=game.over=game.clock=game.hitstop=0;
    game.delay=INTRO_TICKS;game.second=second;
    if(!ok || !enter(m,0,0) || !enter(m,1,0)) return 0;
    m->screen=FIGHT;
    return 1;
}
static void advance(Actor *p,int key,int held,int dir) {
    if(p->flash) p->flash--;
    else if(p->trail>p->hp) p->trail-=5;
    if(p->trail<p->hp) p->trail=p->hp;
    if(p->y||p->vy) {
        p->y+=p->vy;p->vy+=2;
        if(p->y>=0) p->y=p->vy=0;
    }
    int a=p->state;
    p->elapsed++;
    if(++p->age>=p->frames[p->index].time) {
        p->age=0;
        if(++p->index>=p->first[a]+p->count[a]) {
            if(a==LIGHT||a==HEAVY) {
                if(p->elapsed>=12) action(p,IDLE);
                else p->index--;
            } else p->index=p->first[a];
        }
    }
    if(a==HURT && p->elapsed>=12) action(p,IDLE);
    if(p->state>=LIGHT) return;
    p->dir=dir;
    if(!p->y && key&(OK|RANDOM)) {
        int strong=!!(key&RANDOM);
        p->cue=1+3*strong;
        p->power+=p->gain[strong];
        if(p->power>9000) p->power=9000;
        action(p,strong?HEAVY:LIGHT);
        return;
    }
    if(!p->y && key&UP) p->vy=-30;
    int dx=!!(held&RIGHT)-!!(held&LEFT);
    int state=p->y||p->vy?JUMP:held&BACK?GUARD:dx?WALK:IDLE;
    if(state!=p->state) action(p,state);
    if(state!=GUARD) p->x+=dx*8;
}
static Rect world(Actor *p,Rect b) {
    int s=p->scale,x=p->x,y=p->y;
    return (Rect){x+s*(p->dir>0?b.l:-b.r),y+s*b.t,x+s*(p->dir>0?b.r:-b.l),y+s*b.b};
}
static int contact(Actor *p,Actor *q) {
    if((p->state!=LIGHT && p->state!=HEAVY)||p->spent) return 0;
    Frame *a=p->frames+p->index,*b=q->frames+q->index;
    int fallback=!p->active[p->state] && p->elapsed==6;
    for(int i=0;i<a->na+fallback;i++) {
        Rect r=world(p,fallback?(Rect){0,-45,48,-9}:a->attack[i]);
        for(int j=0;j<(b->nh?b->nh:1);j++) {
            Rect h=world(q,b->nh?b->hurt[j]:(Rect){-14,-52,14,0});
            if(r.l<=h.r && r.r>=h.l && r.t<=h.b && r.b>=h.t) {
                p->spent=1;
                p->cue=(p->state==HEAVY?3:0)+(q->state==GUARD?3:2);
                return q->state==GUARD?10:p->state==HEAVY?168:105;
            }
        }
    }
    return 0;
}
static int update(Menu *m,int *key,int *held) {
    if(game.delay) {game.delay--;return -1;}
    if(game.hitstop) {game.hitstop--;return -1;}
    Actor *p=game.p;
    int dir=p[0].x<p[1].x?1:-1;
    for(int i=0;i<2;i++) {
        int d=i?-dir:dir,k=key[i],h=held[i];
        if(m->mode==WATCH || (i && (m->mode==TRAINING?m->training==2:cpu_opponent(m->mode)||!game.second))) {
            int level=m->mode==WATCH?m->watch:m->cfg.value[DIFF];
            m->seed=m->seed*1664525u+1013904223u;
            h=abs(p[0].x-p[1].x)>84?(d>0?RIGHT:LEFT):0;
            k=!h && (m->seed>>24)<6+level*4?(m->seed&256?OK:RANDOM):0;
        } else if(i && m->mode==TRAINING && m->training<2) {
            k=0;h=m->training?BACK:0;
        }
        advance(p+i,k,h,d);
    }
    int damage[2]={contact(p+1,p),contact(p,p+1)};
    int timeup=game.time && !--game.time;
    for(int i=0;i<2;i++) {
        Actor *a=p+i;
        if(damage[i]) {
            a->hp-=damage[i];a->flash=8;game.hitstop=4;
            a->x-=a->dir*25;
            if(a->state!=GUARD) action(a,HURT);
            if(a->hp<=0 && m->mode==TRAINING) a->hp=game.life;
            if(a->hp<=0) {
                a->hp=0;action(a,KO);
                if(a->slot+1<m->filled[i] && enter(m,i,a->slot+1)) game.delay=INTRO_TICKS;
                else game.over=1;
            }
        }
        if(a->x<65) a->x=65;
        if(a->x>1215) a->x=1215;
    }
    if(!p[0].y && !p[1].y && abs(p[0].x-p[1].x)<62) {
        int x=(p[0].x+p[1].x)/2;
        if(x<96) x=96;
        if(x>1184) x=1184;
        p[0].x=x-dir*31;p[1].x=x+dir*31;
    }
    if(timeup) game.over=1;
    return damage[0]||damage[1]?1:-1;
}
int step_fight(Menu *m,int k1,int k2,int *held) {
    game.p[0].cue=game.p[1].cue=0;
    int keys[]={k1,k2};
    if((k1|k2)&SELECT) {m->screen=HOME;return 2;}
    if(game.over) {
        if(game.endTick<96) game.endTick++;
        if(k1&(START|OK)) begin_fight(m,game.second);
        return -1;
    }
    if((k1|k2)&START) game.paused^=1;
    if(game.paused) return -1;
    game.ticks++;
    game.clock+=11+m->cfg.value[SPEED];
    int effect=-1;
    while(game.clock>=20 && !game.over) {
        game.clock-=20;
        int e=update(m,keys,held);
        if(e>=0) effect=e;
        keys[0]=keys[1]=0;
    }
    return effect;
}
