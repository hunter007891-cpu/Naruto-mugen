#include "fight.h"
#include "move_guide.h"
#include <stddef.h>
#include "paths.h"
#include "controller.h"
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <zlib.h>
Fight game;
#include "raw_actor.h"
static int bound_position(int v,int min,int max);
static int chip(int damage,int authored);
static Rect world(Actor *p,Rect b);
static void action(Actor *p,int state);
static void queue_button(Actor *,int);
#include "stance.h"
#include "retreat.h"
static int wall(int side);
static int width(const Actor *,int);
#include "recovery.h"
#include "tech_runtime.h"
// DEF camera bounds allow scrolling only where the panorama has artwork.
static int wall(int side) {
    int edge=640+game.stage.left+(side>0?game.stage.width:0);
    if(!game.stage.width) return side<0?0:1280;
    if(side<0) return edge>game.stage.minX?edge:game.stage.minX;
    return edge<1280+game.stage.maxX?edge:1280+game.stage.maxX;
}
_Static_assert(sizeof(game.p[0].motion)==357*4,"motion record size");
_Static_assert(sizeof(Frame)==276,"AIR record size");
static int load_cast(Actor *p,int id) {
    char path[128];
    int local=id>=FIRST_MOD;
    Bytef *compressed=packed; // mutually exclusive with SFF and entry decoding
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
               fread(&n,4,1,bank)!=1 || n>600000 || fread(compressed,1,n,bank)!=n ||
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
    uint32_t entry[2]={0};
    FILE *f=fopen(local?mod_path(path,0,id,"entries.bin"):ROOT "entries.bin","rb");
    if(!f) return 0;
    Bytef *compressed=packed,*raw=plane;
    int ok=!fseek(f,local?0:id*8,SEEK_SET) && fread(entry,1,8,f)==8 &&
        entry[1]<=1600000 && !fseek(f,entry[0],SEEK_SET) && fread(compressed,1,entry[1],f)==entry[1];
    fclose(f);
    uLongf size=1600000;
    if(!ok || (!local && crc32(0,compressed,entry[1])!=expected[id].entry)) return entry_error(id,__LINE__,entry[1]);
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
// Offsets belong to this open voice bank only. Multiple actions often name
// the same sample. Preserve their own gain and cursor while reading it once.
static int voice_clip(FILE *bank,Actor *p,const uint32_t offsets[39],int i) {
    uint32_t n=p->length[i];
    if(n>8000) return 0;
    if(!n) return 1;
    for(int j=0;j<i;j++) if(offsets[j]==offsets[i] && p->length[j]==n) {
        memcpy(p->clips[i],p->clips[j],n*sizeof(int16_t));
        return 1;
    }
    return !fseek(bank,offsets[i],SEEK_SET) && fread(p->clips[i],sizeof(int16_t),n,bank)==n;
}
static int load(Actor *p,int id) {
    char path[128];
    if(!p || id<0 || (id>=FIRST_MOD && id-FIRST_MOD>=catalog.fighters)) return 0;
    memset(p->rules,0,sizeof p->rules);
    FILE *program=fopen(id>=FIRST_MOD?mod_path(path,0,id,"controllers.bin"):ROOT "controllers.bin","rb");
    if(program) {
        int valid=!fseek(program,(id>=FIRST_MOD?0:id)*sizeof p->rules,SEEK_SET)
               && fread(p->rules,sizeof p->rules,1,program)==1;
        fclose(program);
        if(!valid) return 0;
    } else if(id<FIRST_MOD) return 0;
    if(id>=FIRST_MOD) mod_path(path,0,id,"m.bin");
    else snprintf(path,sizeof path,ROOT "m%d.bin",id);
    FILE *cfg=fopen(path,"rb");
    if(!cfg) return 0;
    int validMotion=fread(&p->motion,sizeof p->motion,1,cfg)==1;
    fclose(cfg);
    if(!validMotion || (id<134 && crc32(0,(Bytef *)&p->motion,sizeof p->motion)!=expected[id].motion) || p->motion.edge[0]!=0x434e5302 || p->motion.sx<=0 || p->motion.sy<=0 || p->motion.gravity<=0) return 0;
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
    if(id<134 && len>0) {
        uLong sum=crc32(0,(Bytef *)p,80);
        sum=crc32(sum,(Bytef *)p->frames,n*sizeof(Frame));
        if(crc32(sum,(Bytef *)p->pixels,len)!=expected[id].body) return 0;
    }
    if(id==134) id=90;
    if(len<=0 || !load_entries(p,id)) return 0;
    if(id>=FIRST_MOD) mod_path(path,0,id,"a.gz");
    else snprintf(path,sizeof path,ROOT "a%d.gz",id);
    f=gzopen(path,"rb");
    if(!f) return 0;
    ok=gzread(f,p->name,sizeof p->name)==sizeof p->name;
    FILE *bank=fopen(id>=FIRST_MOD?mod_path(path,0,id,"voices.pcm"):ROOT "voices.pcm","rb");
    if(!bank) {gzclose(f);return 0;}
    uint32_t offsets[39];
    for(int i=0;ok && i<39;i++) {
        if(i%3==0) ok=gzread(f,p->gain+i/3,4)==4;
        ok=ok && gzread(f,p->length+i,4)==4 && gzread(f,offsets+i,4)==4 &&
            voice_clip(bank,p,offsets,i);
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
        if(i==LIGHT || i==HEAVY) continue;
        int alt=IDLE;
        p->first[i]=p->first[alt];p->count[i]=p->count[alt];p->active[i]=p->active[alt];
    }
    return 1;
}
static void action(Actor *p,int state) {
    p->recoverState=0;
    if(state!=HURT) p->recoverAfter=0;
    if(state!=HURT) p->rebound.state=0;
    p->book.capture=p->scriptedHit=0;
    p->vx=0;
    if(state!=HURT) p->fallLock=p->fallDamage=0;
    p->jumpTravel=0;
    p->back.tick=0;
    if(state!=WALK && state!=IDLE) p->back.remaining=0;
    if(state==HURT || state==KO) p->back.fxAge[0]=p->back.fxAge[1]=0;
    p->pose=p->poseTime=p->crouch=0;
    p->book.helperPart=p->book.helperType=p->book.helperHit=0;
    if(state!=WALK && state!=JUMP) p->dash=0;
    if(state!=IDLE) p->charging=0;
    if(state>=HURT || state==LIGHT || state==HEAVY || state==GUARD) {
        p->tap=p->tapTime=p->inputTime=p->turn=p->forward=0;
        p->subX=0;
    }
    if(state==HURT || state==KO) {
        if(state==HURT) detach(p);
        p->book.pauseLeft=p->book.current=0;
        memset(p->book.input,0,sizeof p->book.input);
        p->shot.casting=0;
        p->hold=p->tactic=0;
    }
    p->book.pending=p->book.contactState=p->book.contactType=0;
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
static int read_titles(Actor *p,int id) {
    memset(p->titles,0,sizeof p->titles);
    FILE *f=fopen(ROOT "guide.bin","rb");
    if(!f) return 0;
    U8 data[24*56];
    int ok=0;
    if((unsigned)id<139 && get_at(f,id*sizeof data,data,sizeof data) && crc32(0,data,sizeof data)==expected[id].guide) {
        ok=1;
        for(int j=0;j<p->book.count;j++) for(int i=0;i<24;i++) {
            const U8 *v=data+56*i;
            if(network32(v)==(unsigned)p->book.list[j].id && network32(v+4)==(unsigned)p->book.list[j].key)
                memcpy(p->titles[j],v+8,47);
        }
    }
    fclose(f);
    return ok;
}
static const char *loadPart;
// No file, decoder or pointer to the shared workspace survives a step.
// The sole persisted value is the resolved roster index, private to this load.
static int enter_step(Menu *m,int i,int slot,int step,int *resolved) {
    loadPart="selecao";
    if(!m || (unsigned)i>=2 || (unsigned)slot>=sizeof m->picks[0]/sizeof(int) ||
       (unsigned)step>=ACTOR_STEPS) return 0;
    Actor *p=game.p+i;
    if(!step) {
        int selected=m->picks[i][slot];
        if(selected<0 || selected>=FIRST_MOD+catalog.fighters) return 0;
        const char *src=source_def(0,selected);
        int cached=src?cached_profile(src):-1;
        *resolved=cached>=0?cached:selected;
        memset(&p->back,0,offsetof(struct Retreat,pcm));
        memset((char*)p+offsetof(Actor,fxAge),0,offsetof(Actor,first)-offsetof(Actor,fxAge));
        p->shot=(Flight){0};
        memset(&p->cmd,0,sizeof p->cmd);
        p->form=p->axis=p->takeoff=p->airDash=0;
        memset(&p->poses,0,offsetof(PoseSet,frames));
        p->introSamples=p->recipe[0]=p->recipe[1]=0;
        memset(&p->book,0,offsetof(Book,bytes));
        p->book.seed=m->seed^(0x9e3779b9u*(1+*resolved+i));
        return 1;
    }
    int selected=*resolved,base=selected==134?90:selected;
    const char *src=source_def(0,selected);
    if(step<=4) {
        if(selected>=134) return 1;
        if(step==1) {
            loadPart="tech.bin";
            FILE *bank=fopen(ROOT "tech.bin","rb");
            int valid=load_book(&p->book,bank,selected);
            if(bank) fclose(bank);
            return valid;
        }
        if(step==2) {
            loadPart="comandos";
            if(!bind_pc_inputs(p,selected)) return 0;
            loadPart="poses/retreat";
            return load_poses(p,selected);
        }
        if(step==3) {
            loadPart="cues/impact/windows";
            return load_cues(&p->book,selected) && prepare_helpers(p,selected);
        }
        loadPart="guide";
        if(!read_titles(p,selected)) return 0;
        loadPart="cancel";
        FILE *links=fopen(ROOT "cancel.bin","rb");
        int valid=get_at(links,selected*640,p->book.gates,640) &&
              crc32(0,(Bytef *)p->book.gates,640)==expected[selected].gates;
        if(links) fclose(links);
        return valid;
    }
    if(step==5) {
        loadPart=src?"pasta DEF":"sprites/entradas";
        return src?raw_load(p,src,i):load(p,selected);
    }
    if(step==6) {
        loadPart="casts";
        return src || load_cast(p,base);
    }
    if(!src) {
        loadPart="retrato/eventos";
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
    }
    p->dashFX=p->dash=p->charging=p->tap=p->tapTime=0;
    p->guards=p->guardTime=p->event=0;
    p->barrage=p->summon=p->inputTime=p->turn=0;
    p->warpLock=0;p->fighter=selected;p->freeze=p->fxAge=p->tactic=p->hold=p->cooldown=0;
    p->slot=slot;p->x=640+game.stage.start[i];p->dir=i?-1:1;
    p->shift=p->steps=p->stun=p->combo=p->comboTicks=p->cue=p->power=0;p->trail=p->hp=game.life;p->subX=p->subY=p->y=p->vy=p->flash=0;
    adjust_size(p);
    if(m->mode==TRAINING) p->power=9000;
    action(p,IDLE);
    return 1;
}
static int enter(Menu *m,int i,int slot) {
    int resolved=-1;
    for(int step=0;step<ACTOR_STEPS;step++)
        if(!enter_step(m,i,slot,step,&resolved)) return 0;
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
        int voice=4+72*i+((p->introSamples?p->introSamples:p->eventLength[0])+199)/200;
        if(art>duration) duration=art;
        if(voice>duration) duration=voice;
    }
    game.delay=game.introLength=duration+76;
}
#include "raw_stage.h"
unsigned char *stage_workspace(size_t *capacity) {
    *capacity=sizeof plane;
    return plane;
}
static int load_camera(Menu *m,int second) {
    char path[128];
    memset(&game,0,sizeof game);
    if(!m || m->stage<0 || m->stage>=map_count()) return 0;
    m->status=-2;
    m->loadNext=0;m->loadSlot=-1;
    m->loadDetail=NULL;
    const char *stageSource=source_def(1,m->stage);
    int ok=1;
    if(stageSource) {
        Local local;
        if(!raw_camera(stageSource,&local)) return 0;
    } else {
    if(m->stage>=BASE_MAPS) mod_path(path,1,m->stage,"camera.bin");
    else snprintf(path,sizeof path,ROOT "y%d",m->stage);
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    ok=fread(&game.stage,sizeof game.stage,1,f)==1;
    if(!ok) {fclose(f);return 0;}
    if(game.stage.width<1 || game.stage.width>65536 || game.stage.height<1 || game.stage.height>65536 ||
       game.stage.minZoom<=0 || game.stage.maxZoom<game.stage.minZoom || game.stage.maxZoom>10000 ||
       game.stage.minX>game.stage.maxX || game.stage.left < -65536 || game.stage.left>65536 ||
       game.stage.top < -65536 || game.stage.top>65536) {fclose(f);return 0;}
    // Preserve the source panorama aspect and DEF pan limits. Expanding
    // width alone also stretches the floor and misaligns animated layers.
    fclose(f);
    }
    game.floor=game.stage.floor;
    game.ticks=game.fraction=game.pending[0]=game.pending[1]=0;
    if(game.stage.width<=0||game.stage.height<=0||game.stage.maxZoom<=0) ok=0;
    int t=m->cfg.value[TIME];
    game.life=300+100*m->cfg.value[LIFE];
    game.time=m->mode==TRAINING?0:TIMER_TICKS*(t==11?999:t==10?99:10*t);
    game.finished=game.wins[0]=game.wins[1]=0;
    game.endTick=game.paused=game.over=game.clock=game.shake=game.hitstop=0;
    game.second=second;game.result=ROUND_KO;
    return ok;
}
// Only publish FIGHT after both actors and the actual panorama are ready.
// A round restart reuses its resident panorama and the same actor loader.
static int load_fight_step(Menu *m,int phase,int step,int second,int (*map)(const Menu *)) {
    if(!m || (unsigned)phase>=LOAD_COUNT || (unsigned)step>=ACTOR_STEPS) return 0;
    if(phase==LOAD_CAMERA) return !step && load_camera(m,second);
    if(m->status!=-(phase+1) || m->loadNext!=step) return 0;
    if(phase==LOAD_P1 || phase==LOAD_P2) {
        if(!enter_step(m,phase-LOAD_P1,0,step,&m->loadSlot)) {
            m->status=-2-phase;
            m->loadDetail=loadPart;
            m->loadNext=-1;
            return 0;
        }
        if(++m->loadNext==ACTOR_STEPS) {
            m->status=-2-phase;
            m->loadNext=0;m->loadSlot=-1;
        }
    } else if(phase==LOAD_STAGE) {
        m->status=-5;
        if(map && !map(m)) return 0;
    } else if(phase==LOAD_START) {
        m->status=0;
        start_intro();
        m->screen=FIGHT;
    } else return 0;
    return 1;
}
static int load_fight_phase(Menu *m,int phase,int second,int (*map)(const Menu *)) {
    int count=phase==LOAD_P1 || phase==LOAD_P2?ACTOR_STEPS:1;
    for(int i=0;i<count;i++) if(!load_fight_step(m,phase,i,second,map)) return 0;
    return 1;
}
// Resolve a whole match after the versus presentation. A restart already
// has the panorama resident and only needs to reset the actors.
int start_match(Menu *m,int second,int (*map)(const Menu *)) {
    for(int phase=0;phase<LOAD_COUNT;phase++) if(!load_fight_phase(m,phase,second,map)) {
        memset(&game,0,sizeof game);
        return 0;
    }
    return 1;
}
int begin_fight(Menu *m,int second) {
    return start_match(m,second,NULL);
}
static void queue_button(Actor *p,int key) {
    int button=key&OK?1:key&RANDOM?2:key&HELP?3:0;
    if(button) {p->buffered=button;p->bufferTime=7;}
}
static void choreography(Actor *p,int k) {
    Actor *other=p==game.p?game.p+1:game.p;
    int t=p->elapsed+1;
    if(p->fighter==119 && k==3 && t==7) p->helperX=other->x;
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
    for(int j=0;j<p->book.leapCount;j++) {
        int *v=p->book.leap[j];
        if(v[0]==p->motion.attack[k] && t==v[1] && ((p->book.prior!=v[2])==v[3])) {
            p->vx=p->dir*v[4];p->vy=v[5];return;
        }
    }
    if(p->motion.script[k].velocity==t) {
        p->vx=p->dir*p->motion.script[k].vx;
        if(k>=10 || p->warped) p->vy=p->motion.script[k].vy;
    }
}
// Only transitions compiled from one complete human CNS trigger group.
static int contact_target(const Actor *p,int k,int button) {
    if(p->motion.edge[0]!=0x434e5302 || k<0 || k>=13 || button<0 || button>=3) return -1;
    unsigned word=p->motion.script[k].link[button];
    unsigned shift=p->blocked?8:0;
    int earliest=(word>>(16+shift))&255;
    if(p->elapsed<earliest) return -1;
    int slot=((word>>shift)&255)-1;
    return slot>=0 && slot<13 && p->motion.attack[slot]>0?slot:-1;
}
// Source zero belongs to a CMD starter. Its destination is a complete
// helper-driven technique, so the legacy body attack must not also run.
static int helper_starter(Actor *p,int mask) {
    Book *b=&p->book;
    if(!b->routeCount || ctrl_u16(b->routes[0])) return 0;
    for(int i=0;i<b->routeCount;i++) {
        U8 *r=b->routes[i];
        if(ctrl_u16(r)) break;
        if(!(r[6]&mask) || r[7]!=(p->y<0)) continue;
        for(int j=0;j<b->count;j++) {
            Technique *m=b->list+j;
            if(m->key>=12 && m->id==ctrl_u16(r+2)) {
                if(start_tech(p,m->key,p->dir)>0 && r[7]) {
                    p->subY=p->y*1000;
                    p->vy=m->part[0].vy;
                }
                return 1;
            }
        }
    }
    return 1;
}
static int strike(Actor *p,int k) {
    if(k<0 || k>=13) return 0;
    if((k==4 || k==5) && p->fighter==0 && p->motion.attack[k]==18100) return 0;
    if(helper_starter(p,k==0?1:k==1?2:4)) return 1;
    if(k==1 && p->motion.script[k].warp && p->warpLock) return 0;
    int state=k<2?LIGHT+k:EXTRA1+k-2;
    int cost=(k==4 || k==5)?p->motion.cost[k-4]:0;
    if(!p->count[state] || cost>p->power) return 0;
    p->power-=cost;
    if(!cost) p->power+=p->gain[k];
    if(p->power>9000) p->power=9000;
    p->cue=normal_sound(&p->book,p->motion.attack[k],0)?0:1+3*k;
    if((k==4 || k==5) && p->eventLength[k+1]) p->event=k+2;
    int src=move_index(p->state);
    p->book.prior=src<0?0:p->motion.attack[src];
    action(p,state);
    if(k>=10) p->vy=0;
    choreography(p,k);
    return 1;
}
#include "branches.h"
#include "MugenStateVM.h"
static void advance(Actor *p,int key,int held,int dir) {
    int airborne=!!(p->vy || p->y);
    int axis=!!(held&RIGHT)-!!(held&LEFT),pressed=axis && !p->axis;
    p->axis=axis;
    if(mist_active(&p->book) && !p->back.tick) {
        Mist *v=&p->book.mist;
        if(p->state>JUMP || p->shot.casting || (held&(DOWN|UP|BACK)) || (key&(OK|RANDOM|HELP)))
            v->remaining=0;
        else if(pressed) {
            if(v->remaining && v->tap==axis*dir) {
                v->remaining=0;
                if(start_tech(p,axis==dir?MIST_FORWARD:MIST_BACK,dir)>0) return;
            } else {v->tap=axis*dir;v->remaining=11;}
        }
    } else if(retreat_step(p,key,held,dir,pressed,axis)) return;
    if(p->poseTime<1000000) p->poseTime++;
    int wasCharging=p->charging;
    p->charging=0;
    if(p->tapTime && !--p->tapTime) p->tap=0;
    if(p->dash) {
        p->dash--;
        if(p->dash==13) {
            // Common state 60. VelSet and the bound-for-one-tick Explod
            // begin together on tick 2, independently of key release.
            p->dashFX=1;p->dashX=p->x;p->dashY=p->y+36;p->dashDir=p->dir;
            p->vy=p->airDash?-8000:-16000;
        }
    }
    rebound_tick(p);
    if(p->warpLock) p->warpLock--;
    if(p->flash) p->flash--;
    else if(p->trail>p->hp) p->trail-=5;
    if(p->trail<p->hp) p->trail=p->hp;
    if(p->y||p->vy) {
        p->subY+=p->vy;p->vy+=p->recoverAfter?1400:p->motion.gravity;
        p->y=p->subY/1000;
        if(p->subY>=0) {
            if(p->fallLock) {
                p->landedDamage=p->fallDamage;
                p->recoverAfter=p->fallLock=p->fallDamage=0;
            }
            p->subY=p->y=p->vy=0;
        }
    }
    if(p->vx) {
        p->subX+=p->vx;
        p->x+=p->subX/1000;
        p->subX%=1000;
        if(!p->y && !p->vy) p->vx=(int64_t)p->vx*p->motion.friction/1000;
    }
    if(p->shot.casting) return;

    int a=p->state;
    int current=move_index(a);
    if(current>=0) {
        queue_button(p,key);
        if((p->spent || p->book.contactType) && p->buffered) {
            if(branch_attack(p,p->buffered-1,0)) return;
            int edge=contact_target(p,current,p->buffered-1);
            if(edge>=0 && strike(p,edge)) return;
        }
        if(p->bufferTime && !--p->bufferTime) p->buffered=0;
    }
    p->elapsed++;
    if(current>=0) {
        normal_sound(&p->book,p->motion.attack[current],p->elapsed);
        choreography(p,current);
    }
    if(++p->age>=p->frames[p->index].time) {
        p->age=0;
        if(++p->index>=p->first[a]+p->count[a]) {
            if(current>=0) action(p,IDLE);
            else p->index=p->first[a]+p->loopStart[a];
        } else if(current>=0) {
            // Arm each HitDef once, even if hitstop holds its first tick.
            int element=p->index-p->first[a];
            if(element<31 && (p->motion.mask[current]&(1u<<element))) p->spent=0;
        }
    }
    if(a==HURT && !p->fallLock && p->elapsed>=p->stun) action(p,IDLE);
    if(p->state>=LIGHT) return;
    p->dir=dir;
    if((key&(OK|RANDOM|HELP)) && (p->y<0 || !p->vy)) {
        if(helper_starter(p,!!(key&OK)+2*!!(key&RANDOM)+4*!!(key&HELP))) return;
        int k=controller(p,game.p+(p==game.p),key,held,0,0);
        if(k>=0 && strike(p,k)) return;
    }
    if(p->y<0 && (key&(OK|RANDOM|HELP))) {
        // Prefer the declared B/C aerial even when A also exists.
        int k=key&RANDOM?11:key&HELP?12:10;
        if(strike(p,k) || (k!=10 && !p->count[EXTRA1+k-2] && strike(p,10))) return;
    }
    if(!p->y && !p->vy) {
        if(p->cast.state && !p->shot.active && p->power>=p->cast.cost &&
           (key&FAST_RIGHT)) {
            action(p,IDLE);p->vx=0;p->power-=p->cast.cost;p->shot.casting=1;p->event=3;
            return;
        }
        int k=key&NEXT?5:key&PREV?4:key&HELP?(held&DOWN?3:2):key&RANDOM?1:key&OK?0:-1;
        if(strike(p,k)) return;
        if(held&FAST_LEFT) {
            if(p->state!=IDLE) action(p,IDLE);
            p->charging=1;p->crouch=0;p->tap=p->tapTime=0;
            if(!wasCharging) p->poseTime=0;
            pose_set(p,FOCUS);
            if(!wasCharging && p->eventLength[4]) p->event=5;
            p->power+=p->motion.charge?p->motion.charge:10;
            if(p->power>9000) p->power=9000;
            return;
        }
    }
    if(!p->y && !p->vy && (key&UP)) {p->vy=p->motion.jump;p->event=2;}
    if(p->dash && airborne && !p->y && !p->vy) p->dash=0;
    int dx=p->dash && !(held&(DOWN|BACK))?dir:axis;
    int low=!p->vy && !p->y && (held&DOWN) && !(held&BACK);
    int state=p->y||p->vy?JUMP:held&BACK?GUARD:low?IDLE:dx?WALK:IDLE;
    if(state!=p->state) {
        int age=p->poseTime;
        action(p,state);
        if(state==JUMP && p->dash && !p->airDash) {pose_set(p,RUN);p->poseTime=age;}
    }
    p->crouch=low;
    // The authored back-walk already contains its own flips and Clsn2.
    // Fall back to turning the forward action only if AIR 21 is missing.
    if(state==WALK && !p->poses.count[WALK_BACK]) p->dir=dx;
    if(state==JUMP && !airborne && !p->dash) p->dash=p->airDash=p->tap=p->tapTime=0;
    if(state!=JUMP && state!=WALK) p->dash=0;
    if(low || (dx && dx!=dir) || (airborne && state!=JUMP)) p->tap=p->tapTime=0;
    if(!mist_active(&p->book) && !p->dash && pressed && dx==dir && (state==WALK || (state==JUMP && airborne && !p->airDash))
       && (p->poses.count[RUN] || p->artCount[8])) {
        if(p->tap==dx && p->tapTime) {
            p->dash=15;p->airDash=state==JUMP;p->tapTime=p->tap=0;
        } else {p->tap=dx;p->tapTime=p->cmd.dashWindow?p->cmd.dashWindow+1:12;}
    }
    if(!dx || dx!=dir) p->dash=0;
    locomotion(p,state,dx,dir,held,airborne,wasCharging);
    // Capture VelSet once for a normal directional jump. Releasing the
    // pad or crossing P2 must not reverse the in-flight velocity. Dash,
    // hurt, landing and attacks each take ownership of motion on entry.
    if(state==JUMP && !airborne && !p->dash && dx)
        p->jumpTravel=dir*(dx==dir?p->poses.jumpFwd:p->poses.jumpBack);
    if(p->dash) p->jumpTravel=0;
    if(state==JUMP && p->jumpTravel) {
        p->subX+=p->jumpTravel;
        p->x+=p->subX/1000;
        p->subX%=1000;
    } else if((state==WALK || state==JUMP) && dx) {
        int speed=dx==dir || !p->motion.back?p->motion.forward:p->motion.back;
        if(p->dash) speed=p->dash>13?0:p->airDash?24000:20000;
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
    HurtPose temp,*target=target_frame(q,&temp);
    for(int i=0;i<a->n;i++) {
        int *box=a->box[i],x=s->x/1000,y=s->y/1000;
        int l=x+(s->dir>0?box[0]:-box[2]),r=x+(s->dir>0?box[2]:-box[0]);
        for(int j=0;j<target->nh;j++) {
            Rect h=world(q,target->hurt[j]);
            if(l>h.r || r<h.l || y+box[1]>h.b || y+box[3]<h.t) continue;
            if(override_contact(p,q,1)) {s->active=0;return 0;}
            impact_contact(&p->book,impact_rule(&p->book,a->helper),q,y,s->dir,s->age);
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
            q->recoverAfter=q->fallLock=q->fallDamage=0;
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
    if(p->book.current) return tech_contact(p,q,recoil);
    int k=move_index(p->state);
    if(k<0) return 0;
    unsigned mask=p->motion.mask[k];
    if(mask) {
        int element=p->index-p->first[p->state];
        // A HitDef remains armed after its trigger, until it hits or is replaced.
        if(element<0 || (element<31 && !(mask&((1u<<(element+1))-1)))) return 0;

    }
    if(p->spent) return 0;
    Frame *a=p->frames+p->index;
    HurtPose temp,*b=target_frame(q,&temp);
    for(int i=0;i<a->na;i++) {
        Rect r=world(p,a->attack[i]);
        if(p->fighter==119 && k==3) {
            Rect b=a->attack[i];
            r=(Rect){p->helperX+(p->dir>0?-b.r:b.l)*24/10,20+b.t*24/10,
                     p->helperX+(p->dir>0?-b.l:b.r)*24/10,20+b.b*24/10};
        }
        if(reverse_strike(p,q,r)) return 0;
        helper_override(q,r,p->motion.hit[k].damage,p->motion.hit[k].stun);
        for(int j=0;j<b->nh;j++) {
            Rect h=world(q,b->hurt[j]);
            if(r.l<=h.r && r.r>=h.l && r.t<=h.b && r.b>=h.t) {
                p->spent=1;
                if(override_contact(p,q,0)) return 0;
                p->cue=normal_sound(&p->book,p->motion.attack[k],q->state==GUARD?CUE_GUARD:CUE_HIT)
                    ?0:3*k+(q->state==GUARD?3:2);
                if(p->fighter==81 && k==5 && q->state!=GUARD && p->elapsed>45)
                    p->cue=3*7+2; // late Kimimaro hit, paired with hud.py
                p->blocked=q->state==GUARD;
                p->book.contactState=p->motion.attack[k];
                p->book.contactType=p->blocked?3:2;
                // The contact rebound belongs only to the air follow-up.
                if(k>=10 && p->book.prior) for(int j=0;j<p->book.count;j++) {
                    const Technique *m=p->book.list+j;
                    if(m->id!=p->book.prior) continue;
                    for(int t=0;t<m->count;t++) {
                        const Part *e=m->part+t;
                        if(e->kind==EVENT_TRACK && e->near==BOUNCE_OP && e->id==p->book.contactState) {
                            p->vx=p->dir*4000*e->x;p->vy=4000*e->y;
                        }
                    }
                }
                int pause=p->motion.hit[k].pause;
                int extra=p->motion.extraPause[k];
                const ImpactRule *impact=impact_rule(&p->book,p->motion.attack[k]);
                impact_contact(&p->book,impact,q,p->y,p->dir,p->elapsed);
                if(p->blocked && impact && impact->guardPause>=0) {
                    pause=impact->guardPause;extra=impact->guardTarget-pause;
                }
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
                p->combo=(q->state==HURT && p->comboTicks)?p->combo+1:1;
                p->comboTicks=100;
                q->fallLock=q->fallDamage=0;
                arm_recovery(p,q,p->motion.attack[k]);
                int damage=p->motion.hit[k].damage;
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
    if(p->book.capture || p[1].book.capture) return;
    int noPush=0;
    for(int i=0;i<2;i++) {
        Book *b=&p[i].book;
        Technique *m=tech_current(b);
        if(m && m->events) {
            for(int j=0;j<m->count;j++) {
                Part *e=m->part+j;
                if(e->kind==EVENT_TRACK && e->near==NO_PUSH_OP &&
                   b->tick>=e->start && b->tick<e->start+e->duration) noPush=1;
            }
            int age;
            if(m->part[body_age(m,b->tick,&age)].attack&REPEAT_HIT) {
                p[i].x=bound_position(p[i].x,wall(-1)+width(p+i,-1),wall(1)-width(p+i,1));
                return;
            }
        }
    }
    Actor *l=dir==1?p:p+1,*r=dir==1?p+1:p;
    int low=wall(-1)+width(l,-1),high=wall(1)-width(r,1);
    l->x=bound_position(l->x,low,wall(1)-width(l,1));
    r->x=bound_position(r->x,wall(-1)+width(r,-1),high);
    if(noPush) return;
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
// Soft camera boundary. Never alter a strike, a jump or a KO trajectory.
// World units at the widest stage zoom, with 60 pixels of margin on each side.
static void keep_in_frame(Actor *pair) {
    if(!game.stage.width || game.stage.minZoom<=0) return;
    Actor *l=pair,*r=pair+1;
    if(l->x>r->x) {l=pair+1;r=pair;}
    int z=bound_position(game.stage.minZoom,450,1100);
    int overflow=r->x-l->x+width(l,-1)+width(r,1)-1160000/z;
    if(overflow<=0) return;
    int left=!l->book.current && l->state==IDLE && !l->y && !l->vy && !l->shot.casting && !l->freeze;
    int right=!r->book.current && r->state==IDLE && !r->y && !r->vy && !r->shot.casting && !r->freeze;
    if(!(left||right)) return;
    int step=bound_position(overflow,1,12);
    if(left) l->x+=right?(step+1)/2:step;
    if(right) r->x-=left?step/2:step;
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
                    if(contact_target(a,k,slot)>=0) {*key=slot==0?OK:slot==1?RANDOM:HELP;break;}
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
    if(key&OK) return PREV|(back?R3:0);
    return key&HELP?NEXT:FAST_RIGHT;
}

static int update(Menu *m,int *key,int *held) {
    game.autoSide[0]=m->mode==WATCH;
    game.autoSide[1]=m->mode==WATCH || (m->mode==TRAINING?m->training==2:cpu_opponent(m->mode)||!game.second);
    if(game.delay) {
        if(game.shake) game.shake--;
        for(int i=0;i<2;i++) if(game.delay==game.introLength-4-72*i) {
            game.p[i].event=1;
            if(game.p[i].introShake) game.shake=6;
        }
        game.delay--;
        return -1;
    }
    for(int i=0;i<2;i++)
        if(m->mode!=WATCH && (!i || (m->mode==TRAINING?m->training==3:game.second && !cpu_opponent(m->mode))))
            cmd_sample(game.p+i,held[i]|key[i],game.p[i].x<game.p[1-i].x?1:-1);
    // Sample chord edges even during pauses. Holding both buttons through
    // a freeze must not generate a fresh one-tick CMD on the next frame.
    int recoveryKeys[2];
    for(int i=0;i<2;i++) {
        recoveryKeys[i]=key[i]|(held[i]&~game.p[i].recoverButtons);
        game.p[i].recoverButtons=held[i];
    }
    // Snapshot before either player advances. Equal priority pauses tick together.
    int paused[2]={game.p[0].book.pauseLeft,game.p[1].book.pauseLeft};
    int super=paused[0] || paused[1];
    if(!super) for(int i=0;i<2;i++) if(game.p[i].comboTicks) game.p[i].comboTicks--;
    for(int i=0;i<2;i++) {
        Actor *a=game.p+i;
        cue_tick(&a->book.cues);
        if(!super || paused[i]) {impact_tick(a);contact_tick(&a->book);}
        if(a->fxAge && ++a->fxAge>120) a->fxAge=0;
    }
    if(game.shake) game.shake--;
    if(game.hitstop) {
        for(int i=0;i<2;i++) {
            Actor *a=game.p+i;
            helper_tick(&a->book);
            int d=a->x<game.p[1-i].x?1:-1;
            if(m->mode!=WATCH && (!i || (m->mode==TRAINING?m->training==3:game.second && !cpu_opponent(m->mode))))
                freeze_input(a,key[i],held[i],d);
            if(a->steps) {
                int move=a->shift/a->steps;
                a->x=bound_position(a->x+move,wall(-1)+width(a,-1),wall(1)-width(a,1));
                a->shift-=move;
                a->steps--;
            }
        }
        game.hitstop--;
        if(!super && game.time && !--game.time) game.over=1;
        return -1;
    }
    Actor *p=game.p;
    int dir=p[0].x<p[1].x?1:-1;
    for(int i=0;i<2;i++) {
        if(m->mode==TRAINING) {
            if(m->infinitePower) p[i].power=9000;
            if(m->regen && !p[1-i].comboTicks && p[i].state==IDLE) p[i].hp=game.life;
        }
        if(super) {
            Book *b=&p[i].book;
            if(!paused[i]) continue;
            Technique *mover=tech_current(b);
            b->pauseLeft--;
            if(!mover || mover->superTime-paused[i]>=mover->moveTime) continue;
        }
        for(int k=0;k<2;k++) {
            int *age=&p[i].back.fxAge[k];
            if(*age && ++*age>p[i].poses.length[BACK_FX+k]) *age=0;
        }
        if(p[i].dashFX && ++p[i].dashFX>p[i].poses.length[DASH_FX]) p[i].dashFX=0;
        // The mist belongs to its summoner, independent of later attacks.
        Book *owner=&p[i].book;
        Mist *fog=&owner->mist;
        if(fog->owner) {
            if(++fog->age>=fog->end) *fog=(Mist){0};
            else if(mist_active(owner)) {
                if(fog->remaining) fog->remaining--;
                if(fog->evade) fog->evade--;
                if(tech_roll(owner,1000)<(p[i].cmd.vars[2]==1?80:50)) fog->evade=10;
            }
        }
        advance_shots(&p[i].book);
        fly(p+i);
        if(p[i].freeze) {
            p[i].freeze--;
            if(m->mode!=WATCH && (!i || (m->mode==TRAINING?m->training==3:game.second && !cpu_opponent(m->mode)))) freeze_input(p+i,key[i],held[i],i?-dir:dir);
            continue;
        }
        if(p[1-i].book.capture && p[i].state==HURT) continue;
        Book *book=&p[i].book;
        int manual=!game.autoSide[i] && (!i || m->mode!=TRAINING || m->training==3);
        if(recovery_tick(p+i,manual?recoveryKeys[i]:0,held[i])) continue;
        if(ride_input(p+i,key[i],held[i])) continue;
        if(back_locked(p+i)) {
            advance(p+i,0,held[i],i?-dir:dir);
            continue;
        }
        if(cmd_dispatch(p+i,i?-dir:dir)) continue;
        int pending=book->pending;
        book->pending=0;
        if(pending && start_tech(p+i,pending,i?-dir:dir)>0) continue;
        if(book->current) {
            if(m->mode!=WATCH && (!i || (m->mode==TRAINING?m->training==3:game.second && !cpu_opponent(m->mode)))) {
                int next=player_motion(p+i,key[i],held[i],i?-dir:dir);
                if(next && start_tech(p+i,next,i?-dir:dir)>0) continue;
            }
            if(m->mode!=WATCH && (!i || !cpu_opponent(m->mode))) queue_button(p+i,key[i]);
            if(p[i].buffered && branch_attack(p+i,p[i].buffered-1,1)) continue;
            if(p[i].bufferTime && !--p[i].bufferTime) p[i].buffered=0;
            int finish=tech_current(book)->key==11;
            book->held=held[i];
            advance_tech(p+i);
            if(finish && !book->current) switch_bank(p+i,0);
            continue;
        }
        int d=i?-dir:dir,k=key[i],h=held[i];
        if(m->mode==WATCH || (i && (m->mode==TRAINING?m->training==2:cpu_opponent(m->mode)||!game.second))) {
            int level=m->mode==WATCH?m->watch:m->cfg.value[DIFF];
            m->seed=m->seed*1664525u+1013904223u;
            if(p[i].book.count && !p[i].cooldown && (m->seed>>24)<12 &&
               abs(p[0].x-p[1].x)<540) {
                int move=p[i].book.list[(m->seed>>8)%p[i].book.count].key;
                if(move<=9 && start_tech(p+i,move,d)>0) {p[i].cooldown=45;continue;}
            }
            int target=controller(p+i,p+1-i,0,0,level+1,m->seed);
            if(target>=0) {
                p[i].dir=d;
                if(strike(p+i,target)) continue;
            }
            cpu_input(p+i,p+1-i,level,m->seed,d,&k,&h);
        } else if(i && m->mode==TRAINING && m->training<2) {
            k=0;h=m->training?BACK:0;
        }
        if((h&DOWN) && !(h&(RIGHT|LEFT)) && form_input(p+i,k)) continue;
        if((h&FAST_LEFT) && (k&HELP) && transform(m,i)) continue;
        // An imported CMD owns its matched states. An old shortcut must not
        // bypass its power, state, variable or contact conditions.
        int combo=player_motion(p+i,k,h,d);
        if(combo) {
            int done=start_tech(p+i,combo,d);
            if(done>0) continue;
            if(done<0) k&=~(OK|RANDOM|HELP);
            if(!done && source_def(0,p[i].fighter) && p[i].state<=WALK) {
                for(int j=0;j<2;j++) if(combo==p[i].recipe[j]) {
                    if(strike(p+i,j+4)) k=0;
                }
            }
        }
        advance(p+i,(p[i].cmd.used || p[i].cmd.baseMotions)?k:command(p+i,k,h,d),h,d);
    }
    // Apply TargetBind after both players advance, before Clsn1/Clsn2.
    for(int i=0;i<2;i++) {
        Actor *a=p+i,*q=p+1-i;
        Book *b=&a->book;
        if(!b->capture || !b->current) continue;
        Technique *move=tech_current(b);
        for(int j=0;j<move->count;j++) {
            Part *s=move->part+j;
            if(s->kind==EVENT_TRACK && s->near==ORB_BIND_OP) {
                for(int k=0;k<move->count;k++) {
                    Part *orb=move->part+k;
                    int age=b->tick-orb->start;
                    if(orb->kind!=CAPTURE_HELPER || orb->id!=s->far || age<0 || age>s->limit) continue;
                    int x=b->spawn[k][0]+a->dir*(tech_x(b,orb,k,age)+4*s->x);
                    q->x=bound_position(x,wall(-1)+width(q,-1),wall(1)-width(q,1));
                    q->y=bound_position(b->spawn[k][1]+tech_y(b,orb,k,age)+4*s->y,-4000,0);
                    q->subY=q->y*1000;q->vx=q->vy=q->subX=0;
                }
            }
            if(s->kind!=BIND_TRACK || b->tick<s->start || b->tick>=s->start+s->duration) continue;
            q->x=bound_position(a->x+a->dir*s->x*4,wall(-1)+width(q,-1),wall(1)-width(q,1));
            q->y=s->y*4;q->subX=q->subY=q->vx=q->vy=0;
        }
    }
    keep_in_frame(p);
    separate(p,p[0].warped || p[1].warped?(p[0].x<p[1].x?1:-1):dir);
    if(p[0].x!=p[1].x) for(int i=0;i<2;i++)
        if(!p[i].book.current && p[i].state<=GUARD && p[i].state!=WALK) p[i].dir=p[i].x<p[1-i].x?1:-1;
    int damage[2],recoil[2]={0};
    for(int i=0;i<2;i++) {
        Book *def=&p[i].book;
        Technique *move=tech_current(def);
        int protected=move && ((def->mist.owner==def->current) ||
            (move->key==MIST_DODGE && def->tick<10));
        int enabled=(!super || paused[1-i]) && !protected;
        damage[i]=enabled?contact(p+1-i,p+i,recoil+i):0;
        if(enabled) damage[i]+=contact_parts(p+1-i,p+i,recoil+i,1);
        if(enabled) damage[i]+=projectile_contact(p+1-i,p+i,recoil+i);
        // Consume even when the caster returns to neutral on this tick.
        damage[i]+=p[1-i].book.victimDamage;
        p[1-i].book.victimDamage=0;
        if(p[i].landedDamage) {
            if(!damage[i] && !recoil[i]) recoil[i]=p[i].vx;
            damage[i]+=p[i].landedDamage;
            p[i].landedDamage=0;
        }
    }
    int timeup=!super && game.time && !--game.time;
    for(int i=0;i<2;i++) {
        Actor *a=p+i;
        if(!super && a->guardTime && !--a->guardTime) a->guards=0;
        if(damage[i] || recoil[i] || a->scriptedHit) {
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
            a->book.mist=(Mist){0};
            a->book.pauseLeft=a->book.current=0;
            memset(a->book.freeShot,0,sizeof a->book.freeShot);
            memset(a->book.impacts.live,0,sizeof a->book.impacts.live);
            memset(a->book.windows.live,0,sizeof a->book.windows.live);
            a->rebound.state=0;
            a->tint.fx.time=0;
            a->shot=(Flight){0};
            a->back.tick=a->back.remaining=a->back.fxAge[0]=a->back.fxAge[1]=0;
            a->dashFX=a->barrage=a->summon=a->charging=a->freeze=a->stun=a->flash=0;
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
        if(a->count[KO] && ++a->age>=a->frames[a->index].time) {
            a->age=0;
            if(a->index+1<a->first[KO]+(int)a->count[KO]) a->index++;
        }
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
        game.pauseRow=game.guide=game.guidePage=0;game.guideSide=game.pauseOwner;
        game.pending[0]=game.pending[1]=0;
        return -1;
    }
    if(game.paused) {
        int key=game.pauseOwner?k2:k1;
        if(game.guide) {
            int n=guide_pages(game.p+game.guideSide);
            if(key&BACK) game.guide=0;
            else if(key&(LEFT|RIGHT)) {game.guideSide^=1;game.guidePage=0;}
            else if(key&(UP|DOWN)) game.guidePage=(game.guidePage+n+((key&DOWN)?1:-1))%n;
            return -1;
        }
        if(key&BACK) game.paused=0;
        else if(key&(UP|DOWN)) game.pauseRow=(game.pauseRow+((key&DOWN)?1:2))%3;
        else if((key&OK) && game.pauseRow==1) game.guide=1;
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
