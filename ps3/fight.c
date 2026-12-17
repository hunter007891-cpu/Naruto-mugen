#include "fight.h"
#include <stddef.h>
#include "paths.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
Fight game;
static int bound_position(int v,int min,int max);
// DEF camera bounds allow scrolling only where the panorama has artwork.
static int wall(int side) {
    int edge=640+game.stage.left+(side>0?game.stage.width:0);
    if(!game.stage.width) return side<0?0:1280;
    if(side<0) return edge>game.stage.minX?edge:game.stage.minX;
    return edge<1280+game.stage.maxX?edge:1280+game.stage.maxX;
}
static int chidori(const Actor *p) {
    return p->state==SPECIAL && p->fighter>=11 && p->fighter<=21 && (p->motion.attack[4]==1000 || p->motion.attack[4]==17000);
}
_Static_assert(sizeof(game.p[0].motion)==357*4,"motion record size");
_Static_assert(sizeof(Frame)==276,"AIR record size");
static int load_cast(Actor *p,int id) {
    char path[128];
    int local=id>=FIRST_MOD;
    static unsigned char compressed[600000];
    CastData *a=&p->cast;
    gzFile in=gzopen(local?mod_path(path,0,id,"casts.gz"):ROOT "casts.gz","rb");
    if(!in) return 0;
    int ok=gzseek(in,(local?0:id)*sizeof *a,SEEK_SET)>=0 && gzread(in,a,sizeof *a)==sizeof *a;
    gzclose(in);
    if(!ok || a->n<0 || a->n>16 || a->bytes<0 || a->bytes>(int)sizeof p->atlas) return 0;
    FILE *bank=fopen(local?mod_path(path,0,id,"casts.bin"):ROOT "casts.bin","rb");
    if(!bank) return 0;
    int used=0;
    // A repeated image in two clips shares one allocation and decompression.
    int keys[408],locations[408],seen=0;
    for(int t=0;t<17 && ok;t++) {
        Track *s=a->tracks+t;
        if(s->count<0 || s->count>24) {ok=0;break;}
        for(int i=0;i<s->count;i++) {
            EffectFrame *r=s->frame+i;
            if(r->w<1 || r->h<1 || r->w>384 || r->h>384 || r->time<=0 || r->off<0) {ok=0;break;}
            int j=0;
            while(j<seen && keys[j]!=r->off) j++;
            if(j<seen) {r->off=locations[j];continue;}
            uint32_t n;
            uLongf bytes=4*r->w*r->h;
            if(used+r->w*r->h>900000 || fseek(bank,r->off,SEEK_SET) ||
               fread(&n,4,1,bank)!=1 || n>sizeof compressed || fread(compressed,1,n,bank)!=n ||
               uncompress((Bytef *)(p->atlas+used),&bytes,compressed,n)!=Z_OK || bytes!=4u*r->w*r->h) {
                ok=0;break;
            }
            keys[seen]=r->off;locations[seen++]=used;
            r->off=used;used+=r->w*r->h;
        }
    }
    fclose(bank);
    p->shot=(Flight){0};
    return ok;
}
static int entry_error(int id,int line,int detail) {
    FILE *debug=fopen(ROOT "entry-error.txt","w");
    if(debug) {fprintf(debug,"fighter %d line %d detail %d",id,line,detail);fclose(debug);}
    return 0;
}
static int load_entries(Actor *p,int id) {
    char path[128];
    int local=id>=FIRST_MOD;
    uint32_t entry[2];
    FILE *f=fopen(local?mod_path(path,0,id,"entries.bin"):ROOT "entries.bin","rb");
    if(!f) return 0;
    static Bytef compressed[1600000],raw[1600000];
    int ok=!fseek(f,local?0:id*8,SEEK_SET) && fread(entry,1,8,f)==8 &&
        entry[1]<=sizeof compressed && !fseek(f,entry[0],SEEK_SET) && fread(compressed,1,entry[1],f)==entry[1];
    fclose(f);
    uLongf size=sizeof raw;
    if(!ok) return entry_error(id,__LINE__,entry[1]);
    int status=uncompress(raw,&size,compressed,entry[1]);
    if(status!=Z_OK || size<40) return entry_error(id,__LINE__,status);
    memcpy(p->artCount,raw,40);
    int n=0;
    for(int i=0;i<10;i++) {
        if((unsigned)p->artCount[i]>24) return entry_error(id,__LINE__,p->artCount[i]);
        p->artFirst[i]=n;n+=p->artCount[i];
    }
    unsigned split=40+n*sizeof(Frame);
    if(size<split || size-split>sizeof p->artPixels) return entry_error(id,__LINE__,size);
    memcpy(p->art,raw+40,split-40);
    memcpy(p->artPixels,raw+split,size-split);
    for(int i=0;i<n;i++) {
        Frame *r=p->art+i;
        if(r->w<=0 || r->h<=0 || r->offset>size-split ||
           r->w*r->h>(size-split-r->offset)/4 || (unsigned)r->na>16) return entry_error(id,__LINE__,i);
    }
    return 1;
}
static int load(Actor *p,int id) {
    char path[128];
    if(id>=FIRST_MOD) mod_path(path,0,id,"m.bin");
    else snprintf(path,sizeof path,ROOT "m%d.bin",id);
    FILE *cfg=fopen(path,"rb");
    if(!cfg) return 0;
    int validMotion=fread(&p->motion,sizeof p->motion,1,cfg)==1;
    fclose(cfg);
    if(!validMotion || p->motion.sx<=0 || p->motion.sy<=0 || p->motion.gravity<=0) return 0;
    if(id>=FIRST_MOD) mod_path(path,0,id,"p.gz");
    else snprintf(path,sizeof path,ROOT "p%d.gz",id);
    gzFile f=gzopen(path,"rb");
    if(!f) return 0;
    int n=0,ok=gzread(f,p,80)==80 && p->scale && p->scale<=5 && p->count[0];
    for(int i=0;ok && i<ACTIONS;i++) {
        p->first[i]=n;
        if(p->count[i]>36) ok=0;
        else n+=p->count[i];
    }
    if(ok) ok=gzread(f,p->frames,n*sizeof(Frame))==n*sizeof(Frame);
    int len=ok?gzread(f,p->pixels,sizeof p->pixels):0;
    gzclose(f);
    if(id==134) id=90;
    if(len<=0 || !load_entries(p,id)) return 0;
    if(id>=FIRST_MOD) mod_path(path,0,id,"a.gz");
    else snprintf(path,sizeof path,ROOT "a%d.gz",id);
    f=gzopen(path,"rb");
    if(!f) return 0;
    ok=gzread(f,p->name,sizeof p->name)==sizeof p->name;
    FILE *bank=fopen(id>=FIRST_MOD?mod_path(path,0,id,"voices.pcm"):ROOT "voices.pcm","rb");
    if(!bank) {gzclose(f);return 0;}
    for(int i=0;ok && i<39;i++) {
        uint32_t offset;
        if(i%3==0) ok=gzread(f,p->gain+i/3,4)==4;
        ok=ok && gzread(f,p->length+i,4)==4 && p->length[i]<=8000 &&
            gzread(f,&offset,4)==4 && !fseek(bank,offset,SEEK_SET) &&
            fread(p->clips[i],2,p->length[i],bank)==p->length[i];
    }
    fclose(bank);
    gzclose(f);
    if(!ok) return 0;
    for(int i=0;i<ACTIONS;i++) {
        p->active[i]=0;
        for(int j=0;j<p->count[i];j++) {
            Frame *r=p->frames+p->first[i]+j;
            if(r->w<=0||r->h<=0||r->offset>len||r->w*r->h>(len-r->offset)/4||
               r->na<0||r->na>16||r->nh<0||r->nh>16||r->time<=0) return 0;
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
    p->vx=0;
    p->cancel=p->warped=p->bufferTime=p->blocked=p->buffered=0;
    p->shortDash=p->launchWait=0;
    if(move_index(state)<0) p->depth=0;
    int k=move_index(state);
    if(k>=0) p->vx=p->dir*p->motion.impact[k].speed;
    p->state=state;p->index=p->first[state];
    p->age=p->elapsed=p->spent=0;
}
static void adjust_size(Actor *p) {
    if(p->fighter==132) {
        p->motion.sx=p->motion.sx*4/5;p->motion.sy=p->motion.sy*4/5;
        p->motion.front=p->motion.front*4/5;p->motion.rear=p->motion.rear*4/5;
        p->motion.height=p->motion.height*4/5;
    }
}
static int enter(Menu *m,int i,int slot) {
    Actor *p=game.p+i;
    memset((char*)p+offsetof(Actor,fxAge),0,offsetof(Actor,first)-offsetof(Actor,fxAge));
    p->shot=(Flight){0};
    int selected=m->picks[i][slot],base=selected==134?90:selected;
    if(!load(p,selected) || !load_cast(p,base)) return 0;
    if(selected==134) {
        memset(&p->cast,0,sizeof p->cast);
        p->artCount[8]=p->artCount[9]=0;
    }
    char path[128];
    if(base>=FIRST_MOD) mod_path(path,0,base,"h.gz");
    else snprintf(path,sizeof path,ROOT "h%d.gz",base);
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
    FILE *events=fopen(base>=FIRST_MOD?mod_path(path,0,base,"events.bin"):ROOT "events.bin","rb");
    if(!events) return 0;
    unsigned entry[15];
    ok=!fseek(events,(base>=FIRST_MOD?0:base)*sizeof entry,SEEK_SET) && fread(entry,sizeof entry,1,events)==1;
    for(int j=0;ok && j<7;j++) {
        unsigned n=p->eventLength[j]=entry[j*2+1];
        ok=n<=sizeof p->samples[j] && !fseek(events,(base>=FIRST_MOD?1:134)*sizeof entry+entry[j*2],SEEK_SET)
            && fread(p->samples[j],1,n,events)==n;
    }
    fclose(events);
    if(!ok) return 0;
    p->introShake=entry[14];
    p->dash=p->charging=p->tap=p->tapTime=0;
    p->guards=p->guardTime=p->event=0;
    p->barrage=p->summon=p->inputTime=p->turn=0;
    p->warpLock=0;p->fighter=m->picks[i][slot];p->freeze=p->fxAge=p->tactic=p->hold=p->cooldown=0;
    p->slot=slot;p->x=640+game.stage.start[i];p->dir=i?-1:1;
    p->shift=p->steps=p->stun=p->combo=p->comboTicks=p->cue=p->power=0;p->trail=p->hp=game.life;p->subX=p->subY=p->y=p->vy=p->flash=0;
    adjust_size(p);
    if(m->mode==TRAINING) p->power=9000;
    action(p,IDLE);
    return 1;
}
// Keep the selection intact so the next round starts in the selected form.
static int transform(Menu *m,int side) {
    Actor *a=game.p+side;
    if(a->power<3000 || a->state>WALK || a->y || a->vy || a->shot.active ||
       a->shot.casting || a->summon || a->barrage || a->freeze) return 0;
    int form=next_form(a->fighter);
    if(form<0) return 0;
    int cost=3000;
    int slot=a->slot,original=m->picks[side][slot];
    int hp=a->hp,trail=a->trail,power=a->power,x=a->x,dir=a->dir;
    m->picks[side][slot]=form;
    int ok=enter(m,side,slot);
    m->picks[side][slot]=original;
    if(!ok && !enter(m,side,slot)) {m->screen=HOME;return 0;}
    a->x=x;a->dir=dir;a->hp=hp;a->trail=trail;a->power=power-(ok?cost:0);
    if(ok) {a->event=1;game.shake=6;}
    return ok;
}
static void start_intro(void) {
    int duration=120;
    for(int i=0;i<2;i++) {
        Actor *p=game.p+i;
        int art=0;
        for(int j=0;j<p->artCount[0];j++) art+=p->art[j].time;
        int voice=4+72*i+(p->eventLength[0]+199)/200;
        if(art>duration) duration=art;
        if(voice>duration) duration=voice;
    }
    game.delay=game.introLength=duration+76;
}
int begin_fight(Menu *m,int second) {
    char path[128];
    if(m->stage<0 || m->stage>=map_count()) return 0;
    if(m->stage>=BASE_MAPS) mod_path(path,1,m->stage,"camera.bin");
    else snprintf(path,sizeof path,ROOT "y%d",m->stage);
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    int ok=fread(&game.stage,sizeof game.stage,1,f)==1;
    if(!ok) {fclose(f);return 0;}
    int extra=m->stage>=BASE_MAPS?0:game.stage.width/(m->stage==28?3:5);
    game.stage.left-=extra;
    game.stage.width+=2*extra;
    game.stage.minX-=extra;
    game.stage.maxX+=extra;
    game.floor=game.stage.floor;
    game.ticks=game.fraction=game.pending[0]=game.pending[1]=0;
    if(game.stage.width<=0||game.stage.height<=0||game.stage.maxZoom<=0) ok=0;
    fclose(f);
    int t=m->cfg.value[TIME];
    game.life=300+100*m->cfg.value[LIFE];
    game.time=m->mode==TRAINING?0:TIMER_TICKS*(t==11?999:t==10?99:10*t);
    game.finished=game.wins[0]=game.wins[1]=0;
    game.endTick=game.paused=game.over=game.clock=game.shake=game.hitstop=0;
    game.second=second;game.result=ROUND_KO;
    if(!ok || !enter(m,0,0) || !enter(m,1,0)) {
        memset(&game,0,sizeof game);return 0;
    }
    start_intro();
    m->screen=FIGHT;
    return 1;
}
static void queue_button(Actor *p,int key) {
    int button=key&OK?1:key&RANDOM?2:key&HELP?3:0;
    if(button) {p->buffered=button;p->bufferTime=7;}
}
static void choreography(Actor *p,int k) {
    Actor *other=p==game.p?game.p+1:game.p;
    int t=p->elapsed+1;
    if(p->fighter==119 && k==3 && t==7) p->helperX=other->x;
    // CNS time 0 follows the startup, and AnimElem 4 begins after 25 ticks.
    if(k==4 && p->fighter==83 && t==66) p->vx=p->dir*100000;
    if(k==4 && p->fighter==90 && t==58) {
        p->x=other->x;p->subX=0;p->warped=1;
    }
    if(k==4 && p->fighter==70 && t>=71 && t<=281) p->vx=p->dir*80000;
    if(k==4 && p->fighter<=1 && (p->motion.attack[k]==1050 || p->motion.attack[k]==17050)) {
        p->vx=p->frames[p->index].na && !p->spent?p->dir*34000:0;
        return;
    }
    if(k==5 && p->fighter==9 && t>=32) p->vx=t<42?p->dir*80000:0;
    if(k==4 && p->fighter==115 && t>=35)
        p->vx=p->spent?0:p->dir*(t>=39?24000:6000);
    if(chidori(p) && (t>=71 || p->frames[p->index].na)) {
        p->vx=!p->spent && (t<=72 || p->frames[p->index].na) && t<=150?p->dir*(p->shortDash?24000:40000):0;
        return;
    }
    if(p->motion.script[k].warp==t) {
        if(k==1 && (p->warpLock || abs(other->x-p->x)>240)) return;
        int gap=p->motion.script[k].dx-p->motion.front-other->motion.front;
        int min=p->motion.front+other->motion.rear;
        if(gap<min) gap=min;
        int target=other->x+p->dir*gap;
        // Limit the destination to the stage, retaining clearance behind P2.
        if(target<wall(-1)+p->motion.rear) target=wall(-1)+p->motion.rear;
        if(target>wall(1)-p->motion.rear) target=wall(1)-p->motion.rear;
        if((target-other->x)*p->dir>=min) {
            if(k==1) p->warpLock=90;
            p->x=target;p->subX=p->vx=0;p->warped=1;
            if(p->motion.script[k].dy) {
                p->y=other->y+p->motion.script[k].dy;
                p->subY=p->y*1000;p->vy=0;
            }
        }
    }
    if(p->warped && p->motion.script[k].turn==t) p->dir=-p->dir;
    if(p->motion.script[k].velocity==t) {
        p->vx=p->dir*p->motion.script[k].vx;
        if(k>=10 || p->warped) p->vy=p->motion.script[k].vy;
    }
}
static int strike(Actor *p,int k) {
    if(k<0 || k>=13) return 0;
    if(k==1 && p->motion.script[k].warp && p->warpLock) return 0;
    int state=k<2?LIGHT+k:EXTRA1+k-2;
    int cost=(k==4 || k==5)?p->motion.cost[k-4]:0;
    if(!p->count[state] || cost>p->power) return 0;
    p->power-=cost;
    if(!cost) p->power+=p->gain[k];
    if(p->power>9000) p->power=9000;
    p->cue=1+3*k;
    if((k==4 || k==5) && p->eventLength[k+1]) p->event=k+2;
    action(p,state);
    if(k>=10) p->vy=0;
    choreography(p,k);
    return 1;
}
static void advance(Actor *p,int key,int held,int dir) {
    int wasCharging=p->charging;
    p->charging=0;
    if(p->tapTime && !--p->tapTime) p->tap=0;
    if(p->dash) p->dash--;
    if(p->warpLock) p->warpLock--;
    if(p->flash) p->flash--;
    else if(p->trail>p->hp) p->trail-=5;
    if(p->trail<p->hp) p->trail=p->hp;
    if(p->y||p->vy) {
        p->subY+=p->vy;p->vy+=p->motion.gravity;
        p->y=p->subY/1000;
        if(p->subY>=0) p->subY=p->y=p->vy=0;
    }
    if(p->vx) {
        p->subX+=p->vx;
        p->x+=p->subX/1000;
        p->subX%=1000;
        if(!p->y && !p->vy) p->vx=(int64_t)p->vx*p->motion.friction/1000;
    }
    // Hold the opening pose until the launched target rises into the
    // 4055 swing. Time out if another hit changes the trajectory.
    if(p->fighter==133 && p->state==LIGHT && p->depth && p->elapsed==0) {
        Actor *q=game.p+(p==game.p);
        if(q->vy<0 && q->y>-500 && p->launchWait++<28) return;
    }
    if(p->barrage) return;
    if(p->summon && p->summon<35) {
        if(p->state==HURT) p->summon=0;
        else return;
    }
    if(p->shot.casting) return;

    int a=p->state;
    int current=move_index(a);
    if(current>=0) {
        Actor *other=p==game.p?game.p+1:game.p;
        key|=p->cancel;p->cancel=0;
        if(p->spent && !p->blocked && p->depth<4 && current!=4 && current!=5) {
            if((key&UP) && !p->y && other->state==HURT && (other->vy<0 || other->y<0)) {
                action(p,JUMP);p->vy=p->motion.jump;p->event=2;
                if(other->stun<other->elapsed+22) other->stun=other->elapsed+22;
                return;
            }
            if(!p->y && (key&(PREV|NEXT)) && strike(p,key&NEXT?5:4)) {
                p->depth++;
                if(chidori(p) && (key&R3)) p->shortDash=1;
                return;
            }
            if(!p->y && (((key&FAST_RIGHT) && p->cast.state && !p->shot.active && p->power>=p->cast.cost)
                || ((key&L3) && p->fighter<=1 && !p->summon && p->power>=3000 && p->artCount[2]))) {
                action(p,IDLE);current=-1;
            }
        }
        if(current<0) goto free_input;
        queue_button(p,key);
        if(p->spent && p->buffered) {
            int edge=p->motion.script[current].link[p->buffered-1];
            if(!edge && current<4 && p->buffered==1) edge=p->motion.edge[current];
            // Add mixed grounded follow-ups after a confirmed hit.
            if(current<2 && !p->blocked && !p->y && p->buffered==2-current && p->depth<2)
                edge=2-current;
            // Grounded launch routes use only attacks present in the current DEF.
            if(!edge && !p->blocked && !p->y && current<2 && p->buffered==3 &&
               p->count[EXTRA1] && p->depth<2) edge=3;
            // Alternate starters and end in a distinct B/C branch when available.
            if(!p->blocked && !p->y && current!=4 && current!=5 && current<10 &&
               p->depth<4 && !edge) {
                int button=p->buffered-1;
                int route[3][3]={{0,6,7},{1,7,6},{2,8,9}};
                for(int j=0;j<3;j++) {
                    int k=route[button][(j+(p->depth>=2?1:0))%3];
                    if(k!=current && p->active[k<2?LIGHT+k:EXTRA1+k-2]) {
                        edge=k+1;
                        break;
                    }
                }
            }
            if(p->fighter>=122 && p->fighter<134 && !p->blocked && current<2 && p->buffered<=2 && p->depth<2)
                edge=p->buffered;
            if(edge && p->depth<4 && (edge<0 || !p->blocked) && strike(p,abs(edge)-1)) {
                p->depth++;
                // Close a small gap after knockback, without moving through the defender.
                int gap=(other->x-p->x)*p->dir-p->motion.front-other->motion.front;
                if(gap>0 && gap<160 && !p->y && !other->y && !p->warped)
                    p->x+=p->dir*(gap>40?40:gap);
                return;
            }
        }
        if(p->bufferTime && !--p->bufferTime) p->buffered=0;
    }
    p->elapsed++;
    if(current>=0) choreography(p,current);
    // Hold the active AIR element through the dash. Recovery begins on
    // contact or at the wall, even when a jumper crossed behind us.
    if(chidori(p) && p->frames[p->index].na) {
        if(!p->spent && p->elapsed<(p->shortDash?88:150) && (p->dir>0 || p->x>wall(-1)+p->motion.front) &&
           (p->dir<0 || p->x<wall(1)-p->motion.front)) return;
        p->vx=0;
        p->age=p->frames[p->index].time;
    }
    int slow=(p->fighter==45 || p->fighter==65) && current>=0 && p->elapsed%4==0;
    if(!slow && ++p->age>=p->frames[p->index].time) {
        p->age=0;
        if(++p->index>=p->first[a]+p->count[a]) {
            if(current==4 && p->fighter==115 && p->elapsed<126 && !p->spent)
                p->index-=2;
            else if(current==4 && p->fighter==70 && p->elapsed<280 && !p->spent &&
               p->x>wall(-1)+p->motion.rear && p->x<wall(1)-p->motion.rear) p->index--;
            else if(current>=0) action(p,IDLE);
            else p->index=p->first[a];
        } else if(current>=0) {
            // Arm each HitDef once, even if hitstop holds its first tick.
            int element=p->index-p->first[a];
            if(element<31 && (p->motion.mask[current]&(1u<<element))) p->spent=0;
        }
    }
    if(a==HURT && p->elapsed>=p->stun) action(p,IDLE);
    if(p->state>=LIGHT) return;
free_input:
    p->dir=dir;
    if(p->y<0 && (key&(OK|RANDOM|HELP))) {
        // Fuu has distinct aerial starters on B and C.
        int k=!p->count[AIR1]?(key&RANDOM?11:key&HELP?12:10):10;
        if(strike(p,k)) return;
    }
    if(!p->y && !p->vy) {
        if((key&L3) && p->fighter<=1 && !p->summon && p->power>=3000 && p->artCount[2]) {
            action(p,IDLE);p->power-=500;p->barrage=1;p->cue=1;
            return;
        }
        if((key&FAST_LEFT) && p->fighter<=1 && !p->summon && p->power>=1000) {
            action(p,IDLE);p->power-=1000;p->summon=1;
            return;
        }
        if(p->cast.state && !p->shot.active && p->power>=p->cast.cost &&
           (key&FAST_RIGHT)) {
            action(p,IDLE);p->vx=0;p->power-=p->cast.cost;p->shot.casting=1;p->event=3;
            return;
        }
        int k=key&NEXT?5:key&PREV?4:key&HELP?(held&DOWN?3:2):key&RANDOM?1:key&OK?0:-1;
        if(strike(p,k)) {
            if(chidori(p) && (key&R3)) p->shortDash=1;
            return;
        }
        if(held&FAST_LEFT) {
            p->charging=1;
            if(!wasCharging && p->eventLength[4]) p->event=5;
            p->power+=p->motion.charge?p->motion.charge:10;
            if(p->power>9000) p->power=9000;
            if(p->state!=IDLE) action(p,IDLE);
            return;
        }
    }
    if(!p->y && key&UP) {p->vy=p->motion.jump;p->event=2;}
    int dx=!!(held&RIGHT)-!!(held&LEFT);
    int state=p->y||p->vy?JUMP:held&BACK?GUARD:dx?WALK:IDLE;
    if(state==WALK) {
        p->dir=dx;
        if(p->artCount[8] && (key&(dx>0?RIGHT:LEFT))) {
            if(p->tap==dx && p->tapTime) {p->dash=10;p->tapTime=p->tap=0;}
            else {p->tap=dx;p->tapTime=12;}
        }
    } else p->dash=0;
    if(state!=p->state) action(p,state);
    if(state!=GUARD && dx) {
        int speed=state==WALK || dx==dir?p->motion.forward:p->motion.back;
        if(p->dash) speed=26000;
        if(p->fighter==45 || p->fighter==65) speed=speed*3/4;
        p->subX+=dx*(!p->dash && speed>18000?18000:speed);
        p->x+=p->subX/1000;
        p->subX%=1000;
    }
}
static Rect world(Actor *p,Rect b) {
    int sx=p->motion.sx,sy=p->motion.sy,x=p->x,y=p->y;
    return (Rect){x+sx*(p->dir>0?b.l:-b.r)/1000,y+sy*b.t/1000,
                  x+sx*(p->dir>0?b.r:-b.l)/1000,y+sy*b.b/1000};
}
static void fly(Actor *p) {
    Flight *s=&p->shot;
    const CastData *a=&p->cast;
    if(s->burst && ++s->burst>120) s->burst=0;
    if(s->active) {
        s->age++;
        if(s->wait) s->wait--;
        int rate=p->fighter==27?5:7;
        if(p->fighter==86 && s->hits) rate=1;
        s->x+=s->dir*a->vx*rate/10;s->y+=a->vy*rate/10;
        if(s->age>=500 || s->x<wall(-1)*1000 || s->x>wall(1)*1000 || s->y>0) s->active=0;
    }
    if(!s->casting) return;
    if(p->state==HURT || p->state==KO) {s->casting=0;return;}
    if(s->casting==a->spawn) {
        s->active=1;s->hits=s->wait=s->age=0;s->dir=p->dir;
        s->x=(p->x+s->dir*a->x)*1000;s->y=(p->y+a->y)*1000;
    }
    if(++s->casting>a->duration) s->casting=0;
}

static int chip(int damage,int authored) {
    int minimum=(damage+19)/20;
    return authored>minimum?authored:minimum;
}
static int projectile_contact(Actor *p,Actor *q,int *recoil) {
    Flight *s=&p->shot;
    CastData *a=&p->cast;
    if(!s->active || s->wait) return 0;
    Frame *target=q->frames+q->index;
    for(int i=0;i<a->n;i++) {
        int *box=a->box[i],x=s->x/1000,y=s->y/1000;
        int l=x+(s->dir>0?box[0]:-box[2]),r=x+(s->dir>0?box[2]:-box[0]);
        for(int j=0;j<target->nh;j++) {
            Rect h=world(q,target->hurt[j]);
            if(l>h.r || r<h.l || y+box[1]>h.b || y+box[3]<h.t) continue;
            int fire=p->fighter==86 && a->state==1100;
            int slash=p->fighter==78 && a->state==3000;
            s->hits++;
            if(slash) s->wait=501;
            else if(fire && s->hits<3) s->wait=7;
            else s->active=0;
            s->burst=1;s->bx=x;s->by=y;
            if(p->eventLength[3]) p->event=4;
            *recoil=-s->dir*a->push;
            if(q->freeze<a->freeze) q->freeze=a->freeze;
            if(q->state==GUARD) return chip(a->damage,a->chip);
            if((p->fighter==53 || p->fighter==54) && a->helper==1352 && p->state!=HURT && p->state!=KO) {
                int gap=p->motion.front+q->motion.front;
                p->x=bound_position(q->x+s->dir*gap,wall(-1)+p->motion.rear,wall(1)-p->motion.rear);
                p->subX=p->vx=0;p->warped=1;p->dir=p->x<q->x?1:-1;
                *recoil=0;
            }
            q->vy=a->lift;q->stun=a->stun;
            if(fire && s->active) {q->vy=0;*recoil=0;}
            p->combo=(q->state==HURT && p->comboTicks)?p->combo+1:1;
            p->comboTicks=100;
            if(fire) return (a->damage>180?180:a->damage)/3+6;
            if(a->cost && a->damage>210) return 210;
            if(a->cost && a->damage>0 && a->damage<38) return 38;
            return a->damage;
        }
    }
    return 0;
}
static int contact(Actor *p,Actor *q,int *recoil) {
    int k=move_index(p->state);
    if(k<0 || (chidori(p) && q->y<0)) return 0;
    unsigned mask=p->motion.mask[k];
    if(mask) {
        int element=p->index-p->first[p->state];
        // A HitDef remains armed after its trigger, until it hits or is replaced.
        if(element<0 || (element<31 && !(mask&((1u<<(element+1))-1)))) return 0;

    }
    if(p->spent) return 0;
    Frame *a=p->frames+p->index,*b=q->frames+q->index;
    for(int i=0;i<a->na;i++) {
        Rect r=world(p,a->attack[i]);
        if(p->fighter==119 && k==3) {
            Rect b=a->attack[i];
            r=(Rect){p->helperX+(p->dir>0?-b.r:b.l)*24/10,20+b.t*24/10,
                     p->helperX+(p->dir>0?-b.l:b.r)*24/10,20+b.b*24/10};
        }
        for(int j=0;j<b->nh;j++) {
            Rect h=world(q,b->hurt[j]);
            if(r.l<=h.r && r.r>=h.l && r.t<=h.b && r.b>=h.t) {
                p->spent=1;
                p->cue=3*k+(q->state==GUARD?3:2);
                if(p->fighter==81 && k==5 && q->state!=GUARD && p->elapsed>45)
                    p->cue=3*7+2; // late Kimimaro hit, paired with hud.py
                p->blocked=q->state==GUARD;
                int pause=p->motion.hit[k].pause;
                int extra=p->motion.extraPause[k];
                if(extra>0) q->freeze=extra;
                if(extra<0) {p->freeze=-extra;pause+=extra;}
                if(pause>game.hitstop) game.hitstop=pause;
                *recoil=-p->dir*(q->state==GUARD?p->motion.impact[k].guard:p->motion.impact[k].ground);
                p->fxAge=1;p->fxMove=k+(p->blocked?13:0);p->fxDir=p->dir;
                p->fxX=p->x;p->fxY=p->y;p->fxTargetX=q->x;p->fxTargetY=q->y;
                if(p->blocked) {
                    int loss=chip(p->motion.hit[k].damage,p->motion.hit[k].chip);
                    return (k==4 || k==5) && loss>15?15:loss;
                }
                if(q->y<0) {
                    *recoil=-p->dir*p->motion.reaction[k].airX;
                    q->vy=p->motion.reaction[k].airY;
                } else {
                    q->vy=p->motion.reaction[k].launch;
                    int anchor=p->motion.reaction[k].anchor*p->motion.sx/1000;
                    int gap=(q->x-p->x)*p->dir;
                    if(anchor && gap>=0 && gap<anchor && pause>0) {
                        q->shift=p->dir*(anchor-gap);
                        q->steps=pause<4?pause:4;
                    }
                }
                if(game.shake<p->motion.reaction[k].shake)
                    game.shake=p->motion.reaction[k].shake;
                q->stun=p->motion.hit[k].stun;
                if(p->fighter==128 && k==1 && p->depth<2) *recoil/=4;
                if(k!=4 && k!=5 && p->depth<4 && q->stun<16) q->stun=16;
                if(p->fighter>=122 && p->fighter<134 && k<2 && p->depth<2 && q->stun<26) q->stun=26;
                if(p->fighter==133 && k==1 && q->vy<0 && q->stun<28) q->stun=28;
                p->combo=(q->state==HURT && p->comboTicks)?p->combo+1:1;
                p->comboTicks=100;
                int damage=p->motion.hit[k].damage;
                if((k==4 || k==5) && p->motion.cost[k-4]>0 && damage>0 && damage<80) {
                    int bonus=chidori(p)?12:(damage+5)/6;
                    damage+=bonus>80-damage?80-damage:bonus;
                }
                if(k==4 && p->fighter<=1 && (p->motion.attack[k]==1050 || p->motion.attack[k]==17050)) return p->fighter?118:98;
                if(k==4 && p->fighter==115) return 82;
                if((k==4 || k==5) && p->motion.cost[k-4]>0 && damage>0) {
                    int cap=k==5?215:135;
                    if(damage>cap) damage=cap;
                    if(!p->motion.mask[k] && damage<45 && !chidori(p)) damage=45;
                }
                return damage;
            }
        }
    }
    return 0;
}
static int width(const Actor *p,int side) {
    if(p->y) return p->dir==side?p->motion.airFront:p->motion.airRear;
    return p->dir==side?p->motion.front:p->motion.rear;
}
static int bound_position(int v,int min,int max) {return v<min?min:v>max?max:v;}
// Separate the two push boxes before hit testing, including wall pressure.
static void separate(Actor *p,int dir) {
    Actor *l=dir==1?p:p+1,*r=dir==1?p+1:p;
    int low=wall(-1)+width(l,-1),high=wall(1)-width(r,1);
    l->x=bound_position(l->x,low,wall(1)-width(l,1));
    r->x=bound_position(r->x,wall(-1)+width(r,-1),high);
    for(int i=0;i<2;i++) if(chidori(p+i) && p[i].elapsed>=70 && p[1-i].y<0) return;
    for(int i=0;i<2;i++) if(p[i].state==SPECIAL &&
       ((p[i].fighter==90 && p[i].elapsed>=57) ||
        (p[i].fighter==70 && p[i].elapsed>=70) ||
        (p[i].fighter==83 && p[i].elapsed>=65))) return;
    if(l->y-l->motion.height>=r->y || r->y-r->motion.height>=l->y) return;
    int gap=width(l,1)+width(r,-1);
    if(r->x-l->x<gap) {
        l->x=bound_position((l->x+r->x-gap)/2,low,high-gap);
        r->x=l->x+gap;
    }
}
// Hold decisions across ticks so approaches, retreats and jumps are continuous.
static void cpu_input(Actor *a,Actor *b,int level,unsigned roll,int d,int *key,int *held) {
    int forward=d>0?RIGHT:LEFT,back=d>0?LEFT:RIGHT;
    int gap=abs(a->x-b->x)-a->motion.front-b->motion.front;
    int room=d>0?a->x-wall(-1):wall(1)-a->x;
    *key=*held=0;
    if(a->cooldown) a->cooldown--;
    if(a->state>=LIGHT) {
        a->hold=0;
        if(a->spent && (roll>>24)<70+level*15) {
            int k=move_index(a->state);
            if(k>=0) {
                int first=(roll>>8)%3;
                for(int j=0;j<3;j++) {
                    int slot=(first+j)%3;
                    if(a->motion.script[k].link[slot]) {*key=slot==0?OK:slot==1?RANDOM:HELP;break;}
                }
            }
        }
        return;
    }
    if(a->y || a->vy) {
        *held=a->tactic;
        if(a->y<0 && gap<95 && abs(a->y-b->y)<180 && a->vy>=0) *key=OK;
        return;
    }
    // A giant's high swipe can miss a standing opponent at point blank.
    // Choose a reachable AIR box, without extending it or moving the target.
    if(a->motion.attack[0]==3430 && gap<600) {
        Frame *target=b->frames+b->index;
        for(int state=LIGHT;state<=HEAVY;state++)
        for(int j=0;j<a->count[state];j++) {
            Frame *f=a->frames+a->first[state]+j;
            for(int u=0;u<f->na;u++) for(int v=0;v<target->nh;v++) {
                Rect r=world(a,f->attack[u]),h=world(b,target->hurt[v]);
                if(r.l<=h.r && r.r>=h.l && r.t<=h.b && r.b>=h.t) {
                    *key=state==LIGHT?OK:RANDOM;
                    return;
                }
            }
        }
    }
    if(a->cast.state && !a->shot.active && a->power>=a->cast.cost && gap>250 && gap<900 &&
       (roll>>24)<18+level*3) {*key=FAST_RIGHT;return;}
    if(a->hold && !(a->tactic==forward && gap<18) && !(a->tactic==back && room<100)) {
        a->hold--;
        *held=a->tactic;
        return;
    }
    a->hold=0;
    unsigned chance=(roll>>12)%100;
    if(!a->cooldown && gap<380 && chance<15) {
        a->tactic=room>320 && (roll&256)?back:forward;
        *held=a->tactic;
        *key=UP;
        a->cooldown=75;
    } else if(!a->cooldown && gap<90 && room>300 && chance<31) {
        a->tactic=*held=back;a->hold=10+(roll>>8)%10;a->cooldown=43;
    } else if(gap>26) {
        if(gap>400 && a->motion.charge && a->power<1000 && chance>84) {
            a->tactic=*held=FAST_LEFT;a->hold=14;
        } else {
            a->tactic=*held=forward;a->hold=5;
        }
    } else if(move_index(b->state)>=0 && chance<12+level*3) {
        a->tactic=*held=BACK;a->hold=5+(roll>>8)%8;
    } else if((roll>>24)<85+level*16) {
        *key=chance<64?OK:RANDOM;
        if(a->count[SUPER] && a->power>=a->motion.cost[1]) *key=NEXT;
        else if(a->count[SPECIAL] && a->power>=a->motion.cost[0]) *key=PREV;
    }
}
// Direction is relative to the opponent when Down starts the command.
static int command(Actor *p,int key,int held,int facing) {
    if(p->inputTime && !--p->inputTime) p->turn=0;
    if(held&DOWN) {
        if(!p->inputTime) p->forward=facing>0?RIGHT:LEFT;
        p->inputTime=14;
    }
    if(!p->inputTime) return key;
    if(held&(LEFT|RIGHT)) p->turn=(held&p->forward)?1:-1;
    if(!p->turn || !(key&(OK|RANDOM|HELP))) return key;
    int back=p->turn<0;
    p->turn=p->inputTime=0;
    if(back && (key&HELP) && p->fighter<=1) return L3;
    if(back && (key&RANDOM) && p->fighter<=1) return FAST_LEFT;
    if(key&OK) return PREV|(back?R3:0);
    return key&HELP?NEXT:FAST_RIGHT;
}

// Bounded helpers share the owner's atlas and AIR boxes.
static int helpers(Actor *p,Actor *q) {
    if(!p->summon) return 0;
    if(++p->summon>180) {p->summon=0;return 0;}
    if(p->summon<35) return 0;
    int damage=0;
    for(int i=0;i<3;i++) {
        __typeof__(p->clone[0]) *c=p->clone+i;
        int state=i==1?HEAVY:LIGHT;
        if(p->summon==35) {
            static const int offset[]={240,120,-120};
            memset(c,0,sizeof *c);
            c->x=bound_position(p->x+p->dir*offset[i],wall(-1),wall(1));
            c->index=p->first[WALK];
        }
        if(c->done) {
            if(c->done<17) c->done++;
            continue;
        }
        // A direct strike can disperse a clone without hitting its owner.
        if(move_index(q->state)>=0) {
            Frame *body=p->frames+c->index,*attack=q->frames+q->index;
            for(int u=0;u<attack->na && !c->done;u++) {
                Rect r=world(q,attack->attack[u]);
                for(int v=0;v<body->nh;v++) {
                    Rect b=body->hurt[v];
                    int l=c->x+(c->dir>0?b.l:-b.r)*p->motion.sx/1000;
                    int h=c->x+(c->dir>0?b.r:-b.l)*p->motion.sx/1000;
                    if(l<=r.r && h>=r.l && b.t*p->motion.sy<=1000*(r.b-c->y) && b.b*p->motion.sy>=1000*(r.t-c->y)) {
                        c->done=1;
                        break;
                    }
                }
            }
            if(c->done) continue;
        }

        if(!c->attacking) {
            // The last clone tries to vault over the target. Never warp
            // across a wall or track the target in mid-air.
            if(c->leap>0) {
                int tick=c->leap++;
                c->x=bound_position(c->x+c->dir*11,wall(-1),wall(1));
                c->y=-tick*(32-tick);
                c->index=p->first[JUMP]+(tick-1)*p->count[JUMP]/32;
                if(tick<32) continue;
                c->leap=-1;c->index=p->first[WALK];c->time=0;
            }
            c->dir=c->x<q->x?1:-1;
            if(i==2 && !c->leap && abs(q->x-c->x)<=240 && (wall(c->dir)-q->x)*c->dir>132) {
                c->leap=1;
                continue;
            }
            if(abs(q->x-c->x)>130) {
                c->x+=c->dir*(16-i*2);
                if(++c->time>=p->frames[c->index].time) {
                    c->time=0;
                    if(++c->index>=p->first[WALK]+p->count[WALK]) c->index=p->first[WALK];
                }
                continue;
            }
            c->attacking=1;c->index=p->first[state];c->time=0;
        }
        Frame *a=p->frames+c->index,*b=q->frames+q->index;
        for(int u=0;u<a->na && !c->done;u++) {
            Rect box=a->attack[u];
            int left=c->x+(c->dir>0?box.l:-box.r)*p->motion.sx/1000;
            int right=c->x+(c->dir>0?box.r:-box.l)*p->motion.sx/1000;
            for(int v=0;v<b->nh;v++) {
                Rect h=world(q,b->hurt[v]);
                if(left<=h.r && right>=h.l && box.t*p->motion.sy<=1000*h.b && box.b*p->motion.sy>=1000*h.t) {
                    damage+=q->state==GUARD?1:1+p->motion.hit[state-LIGHT].damage/2;
                    if(q->state!=GUARD && q->stun<8) q->stun=8;
                    p->cue=3*(state-LIGHT)+(q->state==GUARD?3:2);
                    p->fxAge=1;p->fxMove=state-LIGHT+(q->state==GUARD?13:0);
                    p->fxDir=c->dir;p->fxX=c->x;p->fxY=0;
                    p->fxTargetX=q->x;p->fxTargetY=q->y;
                    c->done=1;break;
                }
            }
        }
        if(++c->time>=a->time) {
            c->time=0;
            if(++c->index>=p->first[state]+p->count[state]) c->done=1;
        }
    }
    if(p->clone[0].done>=17 && p->clone[1].done>=17 && p->clone[2].done>=17)
        p->summon=0;
    return damage;
}
// The launcher must connect with a hurtbox before either fighter leaves the ground.
static int barrage(Actor *p,Actor *q,int *push) {
    if(!p->barrage) return 0;
    int t=p->barrage++;
    if(p->state==HURT || p->state==KO) {p->barrage=0;return 0;}
    if(t<60) {
        int idx=art_index(p,2,t-1);
        if(idx<0) {p->barrage=0;return 0;}
        Frame *a=p->art+idx,*b=q->frames+q->index;
        for(int i=0;i<a->na;i++) for(int j=0;j<b->nh;j++) {
            Rect r=world(p,a->attack[i]),h=world(q,b->hurt[j]);
            if(r.l>h.r || r.r<h.l || r.t>h.b || r.b<h.t) continue;
            if(q->state==GUARD) {p->barrage=0;return 6;}
            p->power-=2500;p->barrage=61;
            p->vy=-31000;q->vy=-34000;q->stun=42;
            p->combo=1;p->comboTicks=100;p->cue=2;game.shake=4;
            *push=0;
            return 36;
        }
    } else if(t>=61) {
        if(q->state!=HURT || t>=169) {p->barrage=0;return 0;}
        for(int i=0;i<4;i++) if(t-61==barrage_hit[i]) {
            static const int lift[]={-23000,-21000,-19600,23000};
            q->stun=35;q->vy=lift[i];
            p->vy=i==3?14000:lift[i];
            game.hitstop=i==3?6:3;
            p->combo++;p->comboTicks=100;p->cue=5;game.shake=5;
            p->fxAge=1;p->fxMove=1;p->fxDir=p->dir;
            p->fxX=p->x;p->fxY=p->y;p->fxTargetX=q->x;p->fxTargetY=q->y;
            *push=i==3?p->dir*24000:0;
            return i==3?66:32;
        }
    }
    return 0;
}
static int update(Menu *m,int *key,int *held) {
    if(game.delay) {
        if(game.shake) game.shake--;
        for(int i=0;i<2;i++) if(game.delay==game.introLength-4-72*i) {
            game.p[i].event=1;
            if(game.p[i].introShake) game.shake=6;
        }
        game.delay--;
        return -1;
    }
    for(int i=0;i<2;i++) if(game.p[i].comboTicks) game.p[i].comboTicks--;
    for(int i=0;i<2;i++) {
        Actor *a=game.p+i;
        if(a->fxAge && ++a->fxAge>120) a->fxAge=0;
    }
    if(game.shake) game.shake--;
    if(game.hitstop) {
        for(int i=0;i<2;i++) {
            Actor *a=game.p+i;
            if(a->spent) {
                int d=a->x<game.p[1-i].x?1:-1;
                int input=command(a,key[i],held[i],d);
                a->cancel|=input&(PREV|NEXT|FAST_RIGHT|UP|L3|R3);
                queue_button(a,input);
            }
            if(a->steps) {
                int move=a->shift/a->steps;
                a->x=bound_position(a->x+move,wall(-1)+width(a,-1),wall(1)-width(a,1));
                a->shift-=move;
                a->steps--;
            }
        }
        game.hitstop--;
        if(game.time && !--game.time) game.over=1;
        return -1;
    }
    Actor *p=game.p;
    int dir=p[0].x<p[1].x?1:-1;
    for(int i=0;i<2;i++) {
        if(m->mode==TRAINING) {
            if(m->infinitePower) p[i].power=9000;
            if(m->regen && !p[1-i].comboTicks && p[i].state==IDLE) p[i].hp=game.life;
        }
        fly(p+i);
        if(p[i].freeze) {
            p[i].freeze--;
            if(p[i].spent) queue_button(p+i,key[i]);
            continue;
        }
        int d=i?-dir:dir,k=key[i],h=held[i];
        if(m->mode==WATCH || (i && (m->mode==TRAINING?m->training==2:cpu_opponent(m->mode)||!game.second))) {
            int level=m->mode==WATCH?m->watch:m->cfg.value[DIFF];
            m->seed=m->seed*1664525u+1013904223u;
            cpu_input(p+i,p+1-i,level,m->seed,d,&k,&h);
        } else if(i && m->mode==TRAINING && m->training<2) {
            k=0;h=m->training?BACK:0;
        }
        if((h&FAST_LEFT) && (k&HELP) && transform(m,i)) continue;
        advance(p+i,command(p+i,k,h,d),h,d);
    }
    separate(p,p[0].warped || p[1].warped?(p[0].x<p[1].x?1:-1):dir);
    if(p[0].x!=p[1].x) for(int i=0;i<2;i++)
        if(p[i].state<=GUARD && p[i].state!=WALK) p[i].dir=p[i].x<p[1-i].x?1:-1;
    int damage[2],recoil[2]={0};
    damage[0]=contact(p+1,p,recoil);
    damage[1]=contact(p,p+1,recoil+1);
    for(int i=0;i<2;i++) damage[i]+=projectile_contact(p+1-i,p+i,recoil+i);
    for(int i=0;i<2;i++) damage[i]+=helpers(p+1-i,p+i);
    for(int i=0;i<2;i++) damage[i]+=barrage(p+1-i,p+i,recoil+i);
    int timeup=game.time && !--game.time;
    for(int i=0;i<2;i++) {
        Actor *a=p+i;
        if(a->guardTime && !--a->guardTime) a->guards=0;
        if(damage[i] || recoil[i]) {
            a->hp-=damage[i];a->flash=8;

            if(a->state==GUARD) {
                a->guardTime=180;
                if(++a->guards>=5) {
                    a->guardTime=a->guards=a->freeze=0;
                    action(a,HURT);a->stun=90;game.shake=8;
                }
            } else action(a,HURT);
            a->vx=recoil[i];
            a->subX=0;
            if(a->hp<=0 && m->mode==TRAINING) a->hp=game.life;
            if(a->hp<=0) {
                a->hp=0;action(a,KO);
                if(a->slot+1<m->filled[i] && enter(m,i,a->slot+1)) start_intro();
                else game.over=1;
            }
        }
    }
    separate(p,p[0].x<p[1].x?1:-1);
    if(timeup) game.over=1;
    return damage[0]||damage[1]?1:-1;
}
static void round_end(void) {
    Actor *p=game.p;
    if(!game.endTick) {
        game.result=!p[0].hp && !p[1].hp?ROUND_DOUBLE:
            p[0].hp && p[1].hp?ROUND_TIME:ROUND_KO;
        game.hitstop=game.shake=game.delay=0;
        for(int i=0;i<2;i++) {
            Actor *a=p+i;
            a->shot=(Flight){0};
            a->barrage=a->summon=a->charging=a->freeze=a->stun=a->flash=0;
            if(!a->hp) {
                action(a,KO);
                a->subY=a->y*1000;
                a->vy=-21000;
                a->vx=a->x<p[1-i].x?-13500:13500;
            } else {
                action(a,IDLE);a->subY=a->y=a->vy=0;
            }
        }
    }
    for(int i=0;i<2;i++) {
        Actor *a=p+i;
        if(a->hp || (!a->vy && !a->subY)) continue;
        a->x=bound_position(a->x+a->vx/1000,wall(-1)+width(a,-1),wall(1)-width(a,1));
        a->subY+=a->vy;a->vy+=1550;
        a->y=a->subY/1000;
        if(a->subY>=0 || game.endTick>=80) {
            a->y=a->subY=a->vy=a->vx=0;
            game.shake=5;
            if(a->count[KO]) a->index=a->first[KO]+a->count[KO]-1;
        }
    }
    if(game.shake) game.shake--;
}
int timed_fight(Menu *m,int k1,int k2,int *held,unsigned micros) {
    game.p[0].cue=game.p[1].cue=0;
    if((k1|k2)&SELECT) {m->screen=HOME;return 2;}
    if(game.finished && game.endTick>=96 && ((k1|k2)&(START|OK|BACK))) {m->screen=HOME;return 2;}
    if(!game.over && ((k1|k2)&START)) {
        game.paused=!game.paused;
        game.pauseOwner=!!(k2&START);
        game.pauseRow=0;
        game.pending[0]=game.pending[1]=0;
        return -1;
    }
    if(game.paused) {
        int key=game.pauseOwner?k2:k1;
        if(key&BACK) game.paused=0;
        else if(key&(UP|DOWN)) game.pauseRow^=1;
        else if(key&OK) {
            game.paused=0;
            if(game.pauseRow) {m->screen=HOME;return 2;}
        }
        return -1;
    }

    game.pending[0]|=k1;game.pending[1]|=k2;
    // At most four ticks after a stall. Never advance during pause or loading.
    if(micros>66666) micros=66666;
    game.fraction+=micros*60;
    int effect=-1;
    while(game.fraction>=1000000) {
        game.fraction-=1000000;
        if(game.over) {
            round_end();
            if(!game.endTick && game.p[0].hp!=game.p[1].hp) {
                int winner=game.p[0].hp<game.p[1].hp;
                game.finished=++game.wins[winner]>m->cfg.value[ROUNDS];
            }
            if(game.finished && game.endTick>=996) {m->screen=HOME;return 2;}
            game.endTick++;
            if(game.endTick==96 && !game.finished) {
                int left=game.wins[0],right=game.wins[1];
                if(!begin_fight(m,game.second)) {m->screen=HOME;return 2;}
                game.wins[0]=left;game.wins[1]=right;
            }
            continue;
        }
        game.ticks++;
        game.clock+=11+m->cfg.value[SPEED];
        while(game.clock>=20 && !game.over) {
            game.clock-=20;
            int e=update(m,game.pending,held);
            if(e>=0) effect=e;
            game.pending[0]=game.pending[1]=0;
        }
    }
    return effect;
}
int step_fight(Menu *m,int k1,int k2,int *held) {
    return timed_fight(m,k1,k2,held,16667);
}
