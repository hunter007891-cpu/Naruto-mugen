#pragma once
// Structures stay in big-endian storage, including frame streams on the host.
static int read_words(const U8 **stream,const U8 *end,void *out,int n) {
    const U8 *p=*stream;
    if(end-p<4*n) return 0;
    for(int i=0;i<n;i++) {
        uint32_t v=network32(p);p+=4;
        memcpy((U8 *)out+i*4,&v,4);
    }
    *stream=p;return 1;
}
// Sparse patch records are read only for the selected profile. Reuse
// the base decompression workspace and fall back on an absent record.
static int overlay(const char *path,int id,uLongf *len,unsigned fingerprint) {
    if((unsigned)id>=139) return 0;
    FILE *f=fopen(path,"rb");
    if(!f) return 0;
    U8 rec[8];int valid=0;
    if(get_at(f,id*8,rec,8)) {
        unsigned at=network32(rec),size=network32(rec+4);
        valid=at>=139*8 && size && size<=sizeof packed && get_at(f,at,packed,size);
        if(valid) {
            *len=sizeof plane;
            valid=crc32(0,packed,size)==fingerprint && uncompress(plane,len,packed,size)==Z_OK;
        }
    }
    fclose(f);
    return valid;
}
#include "impact_runtime.h"
#include "cue_runtime.h"
static int tech_geometry(const Book *b,const Part *part,int tick,ArtFrame *frame,int *boxes,int *hurt) {
    if(part->offset<0 || part->offset>=b->size || tick<0) return 0;
    if(part->path==REPEAT_DASH && tick>=27) tick=(tick-27)%20;
    if(part->loopTime) {
        int first=part->path==ROOT_FLAME?4:part->path==PUPPET_CHAIN?5:
                  part->path==LINK_START && part->id==3250?6:0;
        if(tick>=first) tick=first+(tick-first)%part->loopTime;
    }
    const U8 *p=b->bytes+part->offset,*end=b->bytes+b->size;
    for(int j=0;j<part->count;j++) {
        if(!read_words(&p,end,frame,10) || frame->time<1 || frame->time>600 ||
           frame->nh<0 || frame->nh>64 || frame->n<0 || frame->n>TECH_CLSN || frame->off<0 || frame->off>=b->size ||
           frame->w<=0 || frame->h<=0 || frame->w>4096 || frame->h>4096 ||
           frame->ratio<1 || frame->ratio>64000 || frame->x < -65536 || frame->x>65536 ||
           frame->y < -65536 || frame->y>65536 || frame->w*frame->h>(b->size-frame->off)/4 ||
           end-p<16*(frame->n+frame->nh)) return 0;
        if(tick<frame->time || j+1==part->count) {
            frame->element=j;
            if(hurt) {
                const U8 *h=p+frame->n*16;
                if(!read_words(&h,end,hurt,frame->nh*4)) return 0;
            }
            if(boxes && !read_words(&p,end,boxes,frame->n*4)) return 0;
            return 1;
        }
        tick-=frame->time;p+=(frame->n+frame->nh)*16;
    }
    return 0;
}
int tech_frame(const Book *b,const Part *part,int tick,ArtFrame *frame,int *boxes) {
    return tech_geometry(b,part,tick,frame,boxes,NULL);
}
// Do not leave the idle hurtbox active during an authored special.
typedef struct {int nh;Rect hurt[64];} HurtPose;
static HurtPose *target_frame(Actor *p,HurtPose *temp) {
    Book *b=&p->book;
    Technique *m=tech_current(b);
    if(recovering_safe(p)) {temp->nh=0;return temp;}
    if(!m) {
        Frame bound;
        Frame *f=captured_pose(p,&bound)?&bound:stance(p);
        if(!f || (!f->nh && !p->back.tick)) f=p->frames+p->index;
        temp->nh=(unsigned)f->nh<=16?f->nh:0;
        memcpy(temp->hurt,f->hurt,sizeof(Rect)*temp->nh);
        return temp;
    }
    temp->nh=0;
    if(wave_hidden(m,b->tick) || (b->pauseLeft && m->invulnerable)) return temp;
    int age;
    int j=body_age(m,b->tick,&age);
    if(age>=0) {
        Part *s=m->part+j;
        int hurt[256]; ArtFrame f;
        if(!tech_geometry(b,s,age,&f,NULL,hurt)) return temp;
        temp->nh=f.nh;
        for(int k=0;k<f.nh;k++) {
            int *r=hurt+4*k;
            temp->hurt[k]=(Rect){r[0],r[1],r[2],r[3]};
        }
    }
    return temp;
}
static int start_tech(Actor *,int,int);
#include "branch_runtime.h"
static int unpack_book(Book *b,const U8 *p,const U8 *end) {
    int count;
    if(!read_words(&p,end,&count,1) || count<0 || count>24 ||
       !read_words(&p,end,&b->size,1) || b->size<0 || b->size>TECH_BYTES) return 0;
    if(!read_words(&p,end,&b->routeCount,1) || (unsigned)b->routeCount>96 || end-p<9*b->routeCount) return 0;
    memcpy(b->routes,p,9*b->routeCount);p+=9*b->routeCount;
    if(!read_words(&p,end,&b->leapCount,1) || (unsigned)b->leapCount>16 ||
       !read_words(&p,end,b->leap,6*b->leapCount)) return 0;
    for(int j=0;j<b->leapCount;j++) for(int k=4;k<6;k++)
        if(b->leap[j][k]<-400000 || b->leap[j][k]>400000) return 0;
    for(int i=0;i<count;i++) {
        Technique *m=b->list+i;
        if(!read_words(&p,end,m,12) || m->dim<0 || m->dim>255 || m->fadeStep<0 || m->fadeStep>255 || m->fadeStart<0 || m->fadeStart>480 || m->count<1 || m->count>TECH_PARTS || m->superTime<0 || m->superTime>480 || m->moveTime<0 || m->moveTime>m->superTime || m->sounds<0 ||
           m->sounds>12 || m->key<1 || (m->key>33 && m->key<MIST_FORWARD) || m->key>RIDE_ORB || m->cost<(m->key<=10) || m->cost>9000) return 0;
        m->direct=m->events=m->duration=0;
        int deferred=0;
        for(int j=0;j<m->count;j++) {
            Part *a=m->part+j;
            a->path=a->loopTime=0;
            if(!read_words(&p,end,a,41) || a->count<1 || a->count>256 || a->start<0 || a->start>960 ||
               a->attack<0 || a->attack>255749 || a->limit < -65535 || a->duration<1 || a->duration>(a->kind?480:700) || a->kind<0 || a->kind>RICOCHET || (a->kind>=SHURIKEN && (a->near<1 || a->near>4000)) || (a->kind<TEMPLATE && (a->kind&3)>2) ||
               a->x < -10000 || a->x>10000 || a->y < -10000 || a->y>10000 ||
               a->vy < -400000 || a->vy>400000 || a->rx < -1000 || a->rx>1000 ||
               a->ry < -1000 || a->ry>1000 || a->rv < -100 || a->rv>100 ||
               a->randomDamage<0 || a->randomDamage>1000 || a->targetPause<0 || a->targetPause>120 ||
               a->period<0 || a->period>65535 || a->vx < -400000 || a->vx>400000 || a->damage<0 || a->damage>999 ||
               a->pause<0 || a->pause>90 || a->stun<0 || a->stun>90 ||
               a->push < -400000 || a->push>400000 || a->lift < -400000 || a->lift>400000) return 0;
            for(int k=0;k<4;k++) if(a->velocity[k][1]<-400000 || a->velocity[k][1]>400000) return 0;
            if(a->kind==RING_SLOT || a->kind==EFFECT_SLOT) {
                int period=a->kind==RING_SLOT?a->near:a->period;
                if(period<a->duration || period>960 || a->far<=a->start || a->far>960) return 0;
            }
            if(a->kind==EVENT_TRACK) {
                if(!valid_event(a) || (a->near==MIST_OP && a->limit>=m->count)) return 0;
                if(a->near==DEFER_COST_OP || a->near==ENTRY_POWER_OP) {
                    if(deferred++ || (a->near==DEFER_COST_OP && a->x>=m->cost)) return 0;
                }
                m->events++;
            }
            if(a->kind<TEMPLATE && (!a->kind || a->attack) && a->start+a->duration>m->duration) m->duration=a->start+a->duration;
        }
        // Unbound helpers in the barrage start at P1, before the run.
        for(int j=0;j<m->count;j++) if(m->id==3100 && m->part[j].limit==-3113)
            for(int k=0;k<m->count;k++) {
                Part *s=m->part+k;
                if(s->kind==1 || s->kind==9)
                    if(s->id>=3111 && s->id<=3113) s->kind|=4;
            }
        // A helper with both a literal anim and a ChangeAnim can also
        // have an inert static track. Render only its live instance.
        for(int j=0;j<m->count;j++) if(m->part[j].kind==ENTRY) {
            for(int k=0;k<j;k++) {
                Part *s=m->part+k;
                if(s->kind && !s->attack && (s->id==15002 || s->id==15000)) s->hidden=1;
            }
            break;
        }
        for(int j=0;j<m->sounds;j++) {
            int *v=m->sound[j];
            if(!read_words(&p,end,v,3) || v[1]<0 || v[1]>b->size || v[2]<0 || v[2]>(b->size-v[1])/2) return 0;
        }
    }
    if(end-p!=b->size) return 0;
    memcpy(b->bytes,p,b->size);
    b->count=count;return 1;
}
#include "timing_runtime.h"
#include "link_runtime.h"
static int load_book(Book *b,FILE *f,int id) {
    U8 entry[8];
    if(id==82) {
        uLongf len;
        return overlay(ROOT "tech3925.bin",id,&len,0x71fc86dcu) && unpack_book(b,plane,plane+len);
    }
    if(id==47) {
        uLongf len;
        return overlay(ROOT "tech3923.bin",id,&len,0xa107a7b0u) && unpack_book(b,plane,plane+len);
    }
    if(id<0 || id>=139 || !get_at(f,id*8,entry,8)) return 0;
    unsigned n=network32(entry+4);
    if(!n || n>sizeof packed || network32(entry)<139*8 || !get_at(f,network32(entry),packed,n)) return 0;
    uLongf len=sizeof plane;
    return crc32(0,packed,n)==expected[id].tech && uncompress(plane,&len,packed,n)==Z_OK &&
           unpack_book(b,plane,plane+len) && restore_timing(b,id) && restore_contacts(b,id);
}
#include "pc_inputs.h"
// The six direction/button keys refer to existing techniques in the active book.
// Reuse the actor's otherwise unused CMD storage for precompiled profiles.
static int bind_pc_inputs(Actor *p,int id) {
    if((unsigned)id>=BASE_ROSTER) return 0;
    CommandSet *set=&p->cmd;
    const struct PcProfile *profile=pc_profiles+pc_profile[id];
    set->prev=set->count=set->baseMotions=0;
    memset(set->held,0,sizeof set->held);
    for(int i=0;i<6;i++) {
        const struct PcInput *in=&profile->move[i];
        MugenCommand *cmd=&set->commands[i];
        *cmd=(MugenCommand){0};
        if(!in->seq || !cmd_compile(cmd,in->seq,in->time,1)) return 0;
    }
    set->dashWindow=profile->dash;
    set->baseMotions=set->count=6;
    return 1;
}
// Commands are stored relative to the opponent when the direction was sampled.
// Forward and reverse motions work on either side. A chord must contain a new press.
static int recipe(Book *b,int edge,int held,int facing) {
    int x=(!!(held&RIGHT)-!!(held&LEFT))*facing, y=!!(held&UP)-!!(held&DOWN);
    int dir=5+x+3*y;
    for(int i=0;i<10;i++) if(b->ages[i]<60) b->ages[i]++;
    if(dir!=b->previous) {
        b->previous=dir;
        if(dir!=5) {
            for(int i=9;i>0;i--) {b->input[i]=b->input[i-1];b->ages[i]=b->ages[i-1];}
            b->input[0]=dir;b->ages[0]=0;
        }
    }
    if(!(edge&(OK|RANDOM|HELP))) return 0;
    int keys=edge|held;
    int mask=!!(keys&OK)+2*!!(keys&RANDOM)+4*!!(keys&HELP);
    int button=mask==1?1:mask==2?2:mask==4?3:0;
    int chord=mask==3?7:mask==6?8:mask==5?9:0;
    if(b->ages[0]<=5 && (b->input[0]==6 || b->input[0]==4)) {
        int forward=b->input[0]==6;
        int diagonal=forward?3:1;
        int i=b->input[1]==diagonal?2:1;
        if(b->input[i]==2 && b->ages[i]<=15) {
            memset(b->input,0,sizeof b->input);
            if(chord) return chord;
            return button?button+(forward?0:3):0;
        }
    }
    if(dir==2 && button) return 6+button;
    return 0;
}
static int player_motion(Actor *p,int edge,int held,int facing) {
    CommandSet *set=&p->cmd;
    if(set->used) return 0; // a loose folder owns its complete CMD
    int old=recipe(&p->book,edge,held,facing);
    if(!set->baseMotions || old>=7) return old;
    for(int i=0;i<set->baseMotions;i++) {
        MugenCommand *c=set->commands+i;
        if(c->active) {
            c->active=0;
            return i+1;
        }
    }
    return 0;
}
static void helper_tick(Book *b) {
    Technique *m=tech_current(b);
    if(!m) return;
    b->helperTick++;
    if(!b->cues.count) return;
    for(int j=0;j<m->count;j++) if(b->drag[j]) {
        Part *s=m->part+j;
        int t=part_age(b,s,j);
        if(t<0 || t>s->duration || s->hidden) continue;
        if(b->counts[j] && t==b->hits[j]-1) continue;
        fire_cues(b,s->id,t,0,0,0,NULL);
    }
}
static void tech_audio(Book *b) {
    Technique *m=tech_current(b);
    if(b->cues.count) {
        for(int j=0;j<m->count;j++) {
            Part *s=m->part+j;
            int age=b->tick+b->skip[j]-s->start;
            if(b->drag[j] || age<0 || age>s->duration || s->hidden || s->kind>=TEMPLATE || (s->kind&3)==2) continue;
            fire_cues(b,s->id,age,0,0,0,NULL);
        }
        return;
    }
    for(int i=0;i<m->sounds;i++) if(m->sound[i][0]==b->tick) b->cursor[i]=0;
}
#include "helper_cancel.h"
#include "helper_tracks.h"
#include "chase_rules.h"
// A Helper 700 is a connection condition in these CNS files. Keep the
// contact independent of HitDef consumption when a second element arms.
static int cancel_target(const Actor *p,int key,int target) {
    const Book *b=&p->book;
    if(key<1 || key>9) return 0;
    int k=move_index(p->state),state=k<0?0:p->motion.attack[k],age=p->elapsed;
    if(b->current) {
        const Technique *m=b->list+b->current-1;
        state=0;
        for(int j=0;j<m->count;j++) {
            const Part *a=m->part+j;
            int t=b->tick-a->start;
            if(!a->kind && t>=0 && (t<a->duration || (!j && m->pinEnd && t<m->duration))) {state=a->id;age=t;break;}
        }
    }
    if(!state) return 0;
    if(b->helperType && target && helper_cancel_allowed(p,state,age,target)) return 1;
    int contact=b->contactState==state?b->contactType:0;
    for(int i=0;i<640;i+=10) {
        const unsigned char *r=b->gates+i;
        int source=ctrl_u16(r),event=ctrl_u16(r+2);
        if(!source) break;
        if(source!=state || age<ctrl_u16(r+4) || age>ctrl_u16(r+6)) continue;
        if(event && !(event==1?contact:event==contact)) continue;
        if(ctrl_u16(r+8)&(1<<(key-1))) return 1;
    }
    return 0;
}
static int cancel_allowed(const Actor *p,int key) {
    const Book *b=&p->book;
    int target=0;
    if(b->helperType) for(int i=0;i<b->count;i++) if(b->list[i].key==key) {
        target=b->list[i].id;
        break;
    }
    return cancel_target(p,key,target);
}
static void freeze_input(Actor *p,int edge,int held,int facing) {
    Book *b=&p->book;
    int key=player_motion(p,edge,held,facing);
    if(key && cancel_allowed(p,key)) {
        for(int i=0;i<b->count;i++) if(b->list[i].key==key) {
            b->pending=key;
            return;
        }
    }
    if(p->spent || b->contactType || b->helperType) queue_button(p,edge);
}
static int tech_roll(Book *b,int range) {
    if(!range) return 0;
    b->seed=b->seed*1664525u+1013904223u;
    int v=(int)((b->seed>>8)%1000)%abs(range);
    return range<0?-v:v;
}
#include "contact_runtime.h"
static void advance_tech(Actor *p);
#include "helpers.h"
// Snapshot postype=P2 when the helper is born. Walking away must be possible.
static int flying(const Part *a) {
    return a->kind!=RING_SLOT && a->kind!=CAPTURE_HELPER && a->kind<TEMPLATE && a->attack && (a->kind&3)==1 && !(a->kind&4) && a->vx;
}
// Copy only at the spawn boundary or when releasing a moving helper.
// Publish the slot with its own origin, age and collision history.
static int release_shot(Actor *p,Book *b,const Part *a,int j,int age) {
    for(int slot=0;slot<LIVE_PARTS;slot++) {
        struct FreeShot *f=&b->freeShot[slot];
        if(f->move) continue;
        *f=(struct FreeShot){0};
        f->x=(b->ready[j]==2?b->spawn[j][0]:p->x)+p->dir*tech_x(b,a,j,0);
        f->y=(b->ready[j]==2?b->spawn[j][1]:p->y)+tech_y(b,a,j,0);
        f->dir=p->dir;f->part=j;f->age=age;
        f->hit=b->hits[j];f->count=b->counts[j];
        f->vy=a->vy+b->jitter[j][2]*4000;
        f->vx=a->vx;f->stop=0;
        // Sample each helper's own CNS velocity exactly once. Both the
        // renderer and collision pass use the released slot's coordinates.
        switch(a->path) {
        case SCATTER:f->vy=40*(tech_roll(b,1301)-300);break;
        case SPRAY:f->vx=20000;f->vy=400*tech_roll(b,35);break;
        case SWARM: {
            int angle=tech_roll(b,360),cosine=half_sine[(angle+180)%360];
            if(angle>=180) cosine=-cosine;
            int dx=400*tech_roll(b,15);
            f->vx=8*cosine/10-(tech_roll(b,2)?dx:-dx);
            f->vy=4*half_sine[angle]/10-400*tech_roll(b,15);
            break;
        }
        case VOLLEY:f->vx=4000*(10+tech_roll(b,2));break;
        }
        f->move=b->current;
        return 1;
    }
    return 0;
}
static void detach(Actor *p) {
    Book *b=&p->book;
    Technique *m=tech_current(b);
    if(!m) return;
    for(int j=0;j<m->count;j++) {
        const Part *a=m->part+j;
        int age=b->tick-a->start;
        if(a->path==LINK_START || !flying(a) || b->released[j] || age<0 || age>=a->duration ||
           ((a->kind&16) && b->counts[j])) continue;
        if(!release_shot(p,b,a,j,age)) break;
        b->released[j]=1;
    }
}
static void place_helpers(Actor *p) {
    Book *b=&p->book;
    Technique *m=tech_current(b);
    Actor *q=game.p+(p==game.p);
    for(int j=0;j<m->count;j++) {
        Part *a=m->part+j;
        // P2BodyDist is sampled on helper creation, never again on movement.
        if(m->anchor==j+1 && b->tick==a->start && !b->ready[j]) {
            int x=q->x+p->dir*(4*m->shift-width(p,p->dir)-width(q,-p->dir));
            for(int k=0;k<m->count;k++) {
                const Part *effect=m->part+k;
                if(!effect->kind || (effect->start!=a->start && effect->start!=a->start+a->duration)) continue;
                b->ready[k]=2;b->spawn[k][0]=x;b->spawn[k][1]=0;
            }
        }
        if((a->kind==RING_SLOT || a->kind==EFFECT_SLOT) && !part_age(b,a,j)) {
            b->counts[j]=b->hits[j]=0;
            if(a->kind==RING_SLOT) game.shake=10;
            if(a->kind==EFFECT_SLOT && a->vx) {
                b->jitter[j][0]=tech_roll(b,2);
                b->jitter[j][2]=tech_roll(b,501)-250;
            }
        }
        if(a->path==PUPPET_RUN && b->tick==a->start && !b->released[j]) {
            spawn_one(b,j,p->x+p->dir*a->x*4,p->y+a->y*4,p->dir);
            b->released[j]=1;
        }
        if(a->path==REPEAT_DASH && b->tick==a->start+5) {
            b->ready[j]=2;
            b->spawn[j][0]=q->x-p->dir*(400+width(p,p->dir)+width(q,-p->dir));
            b->spawn[j][1]=p->y;
        }
        if(a->path>=SCATTER && a->path<=VOLLEY && b->tick==a->start && !b->released[j]) {
            // A complete slot is required. Never leave a duplicate, fixed hitbox.
            if(!release_shot(p,b,a,j,0)) b->counts[j]=1;
            b->released[j]=1;
            continue;
        }
        if((flying(a) || a->kind==CAPTURE_HELPER) && b->tick>=a->start && !b->ready[j]) {
            b->ready[j]=2;b->spawn[j][0]=p->x;b->spawn[j][1]=p->y;
        }
        // MoveContact can change a projectile's state after the owner
        // has recovered. Only the independent copy may collide or draw.
        if((a->attack&CONTACT_FOLLOW) && flying(a) && b->tick==a->start && !b->released[j])
            b->released[j]=release_shot(p,b,a,j,0);
        int barrage=m->id==3100 && a->id>=3111 && a->id<=3113 && a->kind;
        if(a->kind==EVENT_TRACK || a->kind>=TEMPLATE || !(a->kind&4) || b->tick<a->start) continue;
        if(!b->ready[j]) {
            b->ready[j]=1;
            if(barrage) {
                b->drag[j]=p->motion.friction;
                if(b->cues.count && !a->hidden) fire_cues(b,a->id,0,0,0,0,NULL);
            }
            b->origin[j][0]=barrage?p->x:q->x;
            b->origin[j][1]=barrage?p->y:(a->kind&32)?0:q->y;
        }
    }
}
static int start_tech(Actor *p,int key,int dir) {
    Book *b=&p->book;
    for(int i=0;i<b->count;i++) {
        Technique *m=b->list+i;
        if(m->key!=key) continue;
        if(key>=RIDE) {
            if(!live_mount(b)) return -1;
        } else if((key>24 && key<34) || (key>=MIST_FORWARD && !mist_active(b))) return -1;
        if(b->mist.owner==i+1) return -1;
        if(key<RIDE && helpers_live(b,i+1)) {
            int variant=-1;
            for(int j=0;j<b->count;j++) if(b->list[j].key==key+24) variant=j;
            if(variant<0) return -1;
            i=variant;m=b->list+i;
        }
        if(m->cost>p->power || p->shot.casting ||
           (key<=11 && (p->y || p->vy || ((p->state>JUMP || b->current) && !cancel_target(p,key,m->id))))) return -1;
        if(key>=MIST_FORWARD && key<RIDE) {
            b->mist.air=!!(p->vy || p->y);
            p->tap=p->tapTime=p->back.remaining=0;
        }
        action(p,IDLE);p->vx=p->subX=0;p->dir=dir;p->charging=p->dash=p->inputTime=0;
        p->power-=m->cost;
        if(m->events) for(int k=0;k<m->count;k++) {
            Part *e=m->part+k;
            if(e->kind==EVENT_TRACK && e->near==AIR_CANCEL_OP) {
                p->vy=m->part[0].vy;
                p->subY=p->y*1000;
            }
            if(e->kind==EVENT_TRACK && (e->near==DEFER_COST_OP || e->near==ENTRY_POWER_OP)) p->power+=e->x;
        }
        if(p->power<0) p->power=0;
        if(p->power>9000) p->power=9000;
        b->current=i+1;b->tick=b->helperTick=b->rideTime=0;
        b->held=b->branchEnd=b->reversed=b->targetDelay=0;
        memset(b->skip,0,sizeof b->skip);
        memset(b->origin,0,sizeof b->origin);
        memset(b->ready,0,sizeof b->ready);
        memset(b->drag,0,sizeof b->drag);
        memset(b->released,0,sizeof b->released);
        b->pauseLeft=m->superTime;b->velocity=m->part[0].vx;
        for(int j=0;j<m->count;j++) {
            Part *a=m->part+j;
            if(a->kind==TEMPLATE || a->kind==ASSIST) {
                memset(b->jitter[j],0,sizeof b->jitter[j]);
                continue;
            }
            b->jitter[j][0]=tech_roll(b,a->rx);
            b->jitter[j][1]=tech_roll(b,a->ry);
            b->jitter[j][2]=tech_roll(b,a->rv);
        }
        memset(b->hits,0,sizeof b->hits);memset(b->counts,0,sizeof b->counts);
        place_helpers(p);
        for(int j=0;j<12;j++) b->cursor[j]=1000000;
        tech_audio(b);
        return 1;
    }
    return 0;
}
static void advance_shots(Book *b) {
    for(int i=0;i<LIVE_PARTS;i++) {
        struct FreeShot *f=b->freeShot+i;
        if(!f->move) continue;
        Part *s=&b->list[f->move-1].part[f->part];
        if(s->kind>=TEMPLATE) {advance_helper(b,f,s);continue;}
        if(s->path==DELAYED && b->current!=f->move) {
            // Parent left 1200. Preserve distance already travelled, then
            // advance at the helper's alternate VelSet (10 source units).
            int old=free_x(f,s);
            f->age++;
            f->x+=old+40*f->dir-free_x(f,s);
            f->age--;
        }
        if(++f->age>=s->duration || ((s->kind&16) && f->count)) {f->move=0;continue;}
        if(s->path>=SCATTER && s->path<=VOLLEY && s->path!=SWARM) {
            int x=free_x(f,s),y=free_y(f,s);
            int edge=(wall(f->dir)-x)*f->dir;
            if((s->path==SCATTER && y>=-20) ||
               ((s->path==SPRAY || s->path==DROPLET) && y>=0) ||
               edge<(s->path==DROPLET?-200:s->path==VOLLEY?20:s->path==SPRAY?4:-20))
                f->move=0;
        }
    }
}
static int only_projectiles(const Technique *m,int tick) {
    if(m->pinEnd && tick<m->duration) return 0;
    int live=0;
    for(int i=0;i<m->count;i++) {
        const Part *s=m->part+i;
        if(s->kind>=TEMPLATE || (s->kind && !s->attack) || tick>=s->start+s->duration) continue;
        if(tick<s->start || !flying(s)) return 0;
        live++;
    }
    return live>0 && live<=16;
}
static void advance_tech(Actor *p) {
    Book *b=&p->book;
    Technique *m=tech_current(b);
    helper_tick(b);
    // A p1stateno branch is taken only on confirmed contact. A whiff
    // must never play its follow-up or bind the other fighter.
    for(int j=0;j<m->count;j++) {
        Part *s=m->part+j;
        if(!(s->attack&GRAB_OPEN) || b->tick<s->start || b->tick>=s->start+s->duration) continue;
        if(s->kind==CAPTURE_HELPER) {
            if(b->capture) b->tick=s->start+s->duration-1;
            else if(b->tick+1==s->start+s->duration) {
                // Destroy the missed orb without entering P1StateNo.
                for(int k=0;k<m->count;k++) if(m->part[k].start>=b->tick+1 && m->part[k].kind!=EVENT_TRACK)
                    b->released[k]=1;
                b->branchEnd=m->part[0].duration;
            }
            continue;
        }
        if(b->capture) b->tick=s->start+s->duration-1;
        else if(b->tick+1==s->start+s->duration) {
            b->current=b->pauseLeft=0;action(p,IDLE);return;
        }
    }
    b->tick++;
    if(m->events && !branch_tick(p,m)) {
        b->pauseLeft=b->current=0;action(p,IDLE);return;
    }
    if(!b->current) return;
    if((m->key==MIST_FORWARD || m->key==MIST_BACK) && b->mist.air) {
        if(b->tick==2) p->vy=-8000;
        if(b->tick>=13) {
            b->current=0;action(p,p->y?JUMP:IDLE);return;
        }
    }
    if(b->tick>=m->duration) {tech_audio(b);spawn_group(p);b->pauseLeft=b->current=0;action(p,(m->key>=MIST_FORWARD || m->part[0].path==AIR_HOLD || (m->count>1 && m->part[1].path==LINK_BODY)) && p->y?JUMP:IDLE);return;}
    for(int j=0;j<m->count;j++) {
        Part *s=m->part+j;
        if(!s->kind && s->limit<0 && b->tick<=s->start) {
            if(b->helperType==1 && b->helperHit==-s->limit) {
                if(s->path==LINK_BODY) p->power=p->power>2000?p->power-2000:0;
                b->tick=s->start;
            }
            else if(b->tick==s->start) {b->current=b->pauseLeft=0;action(p,IDLE);return;}
        }
        if(s->attack==2 && b->tick==s->start+s->duration &&
           (b->contactState!=s->id || b->contactType!=2)) {
            b->pauseLeft=b->current=0;action(p,IDLE);return;
        }
    }
    tech_audio(b);place_helpers(p);spawn_group(p);
    if(only_projectiles(m,b->tick)) {
        detach(p);
        b->current=b->pauseLeft=0;
        action(p,IDLE);return;
    }
    for(int j=0;j<m->count;j++) {
        Part *a=m->part+j;
        int t=b->tick-a->start;
        if(a->kind || t<0 || t>=a->duration) continue;
        // The destination's explicit PosSet is also applied on the timeout
        // path, so a malformed or zero-gravity motion cannot leave P1 aloft.
        if(!t && m->events) for(int k=0;k<m->count;k++) {
            Part *e=m->part+k;
            if(e->kind==EVENT_TRACK && e->near==LAND_OP && e->far==b->tick)
                p->y=p->vy=p->subY=0;
        }
        if(a->near || a->far) {
            Actor *q=game.p+(p==game.p);
            int gap=(q->x-p->x)*p->dir-p->motion.front-q->motion.front;
            if(gap>=4*a->near && gap<=4*a->far) {
                b->tick=a->start+a->duration;
                tech_audio(b);
                continue;
            }
        }
        // PosAdd happens during the invisible AIR element. The Turn and
        // airborne physics have independent triggers later in the state.
        int suspended=0;
        for(unsigned k=0;k<sizeof chase_rules/sizeof *chase_rules;k++) {
            const struct Chase *r=chase_rules+k;
            if(p->fighter!=r->slot || p->form || a->id!=r->state || m->id!=a->id) continue;
            if(t==r->shift) {
                Actor *q=game.p+(p==game.p);
                int dx=4*r->x-width(p,p->dir)-width(q,-p->dir);
                p->x=bound_position(q->x+p->dir*dx,wall(-1)+width(p,-1),wall(1)-width(p,1));
                p->subX=0;p->warped=1;
                p->y=bound_position(q->y+4*r->y,-4000,0);p->subY=p->y*1000;
            }
            if(t==r->turn) p->dir=-p->dir;
            if(t==r->launch) {p->vy=4000*r->vy;b->velocity=0;}
            suspended=t>=r->shift && t<r->launch;
        }
        if(suspended) continue;
        if(!t) b->velocity=a->vx;
        if(a->attack&REPEAT_HIT) t=track_time(m,a,b->tick);
        for(int k=0;k<4;k++) {
            int *v=a->velocity[k];
            if(v[0]==t && v[2]==2) {p->vy=v[1];continue;}
            if(v[0]==t && (!v[2] || (b->contactType==2 && b->contactState==a->id))) b->velocity=v[1];
        }
        if(a->path==LINK_BODY && a->id==3201) {
            // physics=N. These Y components accompany the two horizontal VelSets.
            if(t==10) p->vy=-10000;
            if(t==45) p->vy=0;
            p->subY+=p->vy;p->y=p->subY/1000;
        } else if(a->path==AIR_HOLD && t==31) p->vy=-40000;
        if(a->path==AIR_HOLD && t>=45) {p->vy=-2000;b->velocity=-800;}
        if(a->path!=LINK_BODY && (a->path==AIR_HOLD || a->limit<0 || m->events || m->key>=MIST_FORWARD) && (p->vy || p->y)) {
            p->subY+=p->vy;p->vy+=p->motion.gravity;p->y=p->subY/1000;
            if(p->subY>=0) p->y=p->subY=p->vy=0;
        }
        p->subX+=p->dir*b->velocity;p->x+=p->subX/1000;p->subX%=1000;
        if((m->id==3100 && a->id==3103) || (m->key>=MIST_FORWARD && !p->y)) b->velocity=(int64_t)b->velocity*p->motion.friction/1000;
    }
}
// A literal HitDef is armed until it connects or the next activation.
// A late first contact cannot shift the subsequent TimeMod boundaries.
static int direct_window(const Part *s,int age,int element) {
    if(age<s->active) return 0;
    if(s->period) return 1+(age-s->active)/s->period;
    if(!s->hitmask) return 1;
    for(int k=element<30?element:29;k>=0;k--) if(s->hitmask&(1<<k)) return k+1;
    return 0;
}
static int contact_parts(Actor *p,Actor *q,int *recoil,int detached) {
    Book *b=&p->book;
    Technique *m=tech_current(b);
    HurtPose temp,*target=NULL;
    for(int j=0;j<(detached?LIVE_PARTS:m->count);j++) {
        struct FreeShot *free=detached?b->freeShot+j:NULL;
        if(free && !free->move) continue;
        Part *s=free?&b->list[free->move-1].part[free->part]:m->part+j;
        if(free && free->stop && s->path==PUPPET_CHAIN) continue;
        if(!free && (s->kind>=TEMPLATE || b->released[j])) continue;
        int age=free?free->age:part_age(b,s,j);
        int *last=free?&free->hit:&b->hits[j],*count=free?&free->count:&b->counts[j];
        int direct=!free && m->direct;
        // A stationary helper has its own hit pause. Parent time and the
        // spinning visual keep advancing, including on a blocked pulse.
        const Part *pulse=NULL,*timed=NULL;
        if(!free && s->kind==1 && s->attack && s->period && m->events) {
            for(int k=0;k<m->count;k++) {
                const Part *e=m->part+k;
                if(e->kind!=EVENT_TRACK || e->id!=s->id) continue;
                if(e->near==PULSE_OP) pulse=e;
                if(e->near==WINDOW_OP && e->start==s->start) {
                    // TimeMod windows are tied to helper time, not the
                    // first tick when a distant target entered Clsn1.
                    timed=e;
                    if(age>=e->duration) age=-1;
                    direct=1;
                }
            }
        }
        if(s->kind==GROUND_TRAP && s->far>0 && age>=s->far) continue;
        if(s->path==REPEAT_DASH && *last) {
            int phase=age<27?age:(age-27)%20;
            if((phase==7 || phase==17) && *last!=age+1) *last=0;
        }
        if(!s->attack || age<s->active || age<0 || age>=s->duration) continue;
        const ImpactRule *rule=impact_rule(b,s->id);
        const WindowSet *set=&b->windows;
        int scheduled=set->count && element_window(set,s->id,256)!=NULL;
        int rearm=rule && rule->launch && !s->kind && !direct;
        if(rearm && *last==age+1) continue;
        if(pulse && *last && age+1-*last<s->period+s->pause) continue;
        if(((s->kind&16) && (*count)) || (!scheduled && s->limit>0 && (*count)>=s->limit) ||
           (!scheduled && !direct && !rearm && (*last) && !s->hitmask && (!s->period || age+1-(*last)<s->period))) continue;
        ArtFrame f;int hit[4*TECH_CLSN];
        if(s->kind==SHURIKEN && (!free || free->stop)) continue;
        int frameAge=!free && (s->attack&REPEAT_HIT)?track_time(m,s,b->tick):age;
        if(!tech_frame(b,s,s->kind==SHURIKEN?age%4:frameAge,&f,hit)) continue;
        const HitWindow *wh=scheduled?element_window(set,s->id,f.element+1):NULL;
        if(scheduled && (!wh || *last==wh->element)) continue;
        int window=wh?wh->element:direct?direct_window(s,age,f.element):(s->hitmask?f.element+1:age+1);
        if(direct && (!window || window==*last)) continue;
        if(!scheduled && !direct && s->hitmask && (f.element>=30 || !(s->hitmask&(1<<f.element)) || (*last)==f.element+1)) continue;
        if(!f.n) continue;
        if(!target) target=target_frame(q,&temp);
        for(int u=0;u<f.n;u++) {
            int *r=hit+4*u;
            Rect local={r[0],r[1],r[2],r[3]};
            if(!!(s->kind&8) ^ (free && free->dir!=p->dir)) {local.l=-r[2];local.r=-r[0];}
            Rect box=world(p,local);
            int dx=p->dir*tech_x(b,s,j,age),dy=tech_y(b,s,j,age);
            if(free) {dx=free_x(free,s)-p->x;dy=free_y(free,s)-p->y;}
            else if(b->ready[j]==2) {dx+=b->spawn[j][0]-p->x;dy+=b->spawn[j][1]-p->y;}
            else if(s->kind&4) {dx-=p->x+(p->dir-1)*b->origin[j][0];dy-=p->y;}
            if(!s->kind && reverse_strike(p,q,(Rect){box.l+dx,box.t+dy,box.r+dx,box.b+dy})) {
                (*last)=window;return 0;
            }
            helper_override(q,(Rect){box.l+dx,box.t+dy,box.r+dx,box.b+dy},
                            wh?wh->damage:s->damage,wh?wh->stun:s->stun);
            int overlap=0;
            for(int k=0;k<target->nh;k++) {
                Rect h=world(q,target->hurt[k]);
                if(box.l+dx<=h.r && box.r+dx>=h.l && box.t+dy<=h.b && box.b+dy>=h.t) {overlap=1;break;}
            }
            if(!overlap) continue;
            if(override_contact(p,q,!!s->kind)) {
                (*last)=window;(*count)++;
                return 0;
            }
            if(((s->attack&UNBLOCKABLE) || (wh && wh->release.unblock && wh->element==f.element+1)) && q->state==GUARD) action(q,IDLE);
            if(!s->kind) {b->contactState=s->id;b->contactType=q->state==GUARD?3:2;}
            if(!free && s->kind) {b->helperPart=j+1;b->helperHit=s->id;b->helperType=q->state==GUARD?2:1;}
            (*last)=window;
            if(!timed || q->state!=GUARD) (*count)++;
            if(timed && q->state!=GUARD && timed->x>game.hitstop) game.hitstop=timed->x;
            int facing=(free?free->dir:p->dir)*((s->kind&8)?-1:1);
            impact_contact(b,rule,q,p->y+dy,facing,age);
            if(wh) element_contact(b,wh,q,age,facing);
            int score=dispatch_cues(b,s->id,q->state==GUARD?CUE_GUARD:CUE_HIT,
                                p->x+dx,p->y+dy,facing,q,wh!=NULL);
            if(!(s->attack&UNBLOCKABLE) && (s->attack&(2|STATUS_HIT|GRAB_OPEN)) && q->state==GUARD) return s->chip;
            if(s->attack&CONTACT_FOLLOW) {
                int owner=free?free->move:b->current;
                Technique *source=b->list+owner-1;
                int k=template_index(source,s->near);
                if(k>=0) {
                    Part *next=source->part+k;
                    int saved=b->current;b->current=owner;
                    spawn_one(b,k,p->x+dx+facing*next->x*4,p->y+dy+next->y*4,facing);
                    b->current=saved;
                }
            }
            int launch=pulse && b->tick>=pulse->start;
            int independent=pulse || (free && s->kind>=TEMPLATE) || (!free && b->drag[j]);
            int targetPause=(s->attack&REPEAT_HIT)?b->targetDelay:s->targetPause;
            if(launch) targetPause=pulse->far;
            int ownPause=wh?wh->pause:s->pause;
            if(wh) targetPause=wh->target;
            if(rule && rule->guardPause>=0 && q->state==GUARD) {
                ownPause=rule->guardPause;targetPause=rule->guardTarget;
            }
            int common=independent?0:ownPause<targetPause?ownPause:targetPause;
            if(independent && free) free->stop=ownPause;
            if(common>game.hitstop) game.hitstop=common;
            q->freeze=targetPause-common;
            if(!independent && ownPause-common>p->freeze) p->freeze=ownPause-common;
            int damage=wh?wh->damage:s->damage+tech_roll(b,s->randomDamage);
            int timedLaunch=rearm && age>=rule->launch;
            int push=launch?pulse->x*4000:rearm?rule->vx*4000:s->push;
            for(int k=0;k<4;k++)
                if(s->velocity[k][2]==3 && f.element>=s->velocity[k][0]) push=s->velocity[k][1];
            if(s->path==PUPPET_CHAIN && s->id==4310 && age>=90) push=-20000;
            int airborne=q->y<0 || q->vy;
            if(wh) push=airborne?wh->ax:wh->gx;
            *recoil=-(free?free->dir:p->dir)*((s->kind&8)?-push:push);
            if(q->state==GUARD) {
                if(free && s->kind==SHURIKEN) ricochet(b,free);
                return chip(damage,wh?wh->chip:s->chip);
            }
            q->vy=launch?pulse->y*4000:timedLaunch?rule->vy*4000:s->lift;q->stun=s->stun;
            if(s->path==PUPPET_CHAIN && s->id==4310 && age>=90) q->vy=-16000;
            q->rebound.state=0;
            if(wh) {
                q->stun=wh->stun;
                q->vy=airborne?(q->y<p->y+dy?wh->above:wh->ay):wh->gy;
                if(wh->release.state && age+1>=wh->release.after) {
                    q->rebound=wh->release;q->reboundAge=0;
                    q->dir=-facing;
                    int vx=wh->release.vx-(p->cmd.vars[2]==1?wh->release.bonus:0);
                    *recoil=-4000*facing*vx;
                    q->vy=4000*wh->release.vy;
                }
            }
            if(s->path==WINDUP) {
                if(age<39) {
                    q->rebound=(Rebound){.state=425,.edge=5,.distance=300,.ticks=20,
                                         .exitX=3,.exitY=-4,.loss=10};
                    q->reboundAge=0;q->dir=-facing;
                    *recoil=facing*4000*(13+(p->cmd.vars[2]==1?10:0));
                    q->vy=-24000;
                } else {
                    *recoil=facing*24000;q->vy=-32000;
                }
            }
            if(s->attack&(STATUS_HIT|GRAB_OPEN)) {
                q->scriptedHit=1;
                if(s->kind==GROUND_TRAP) b->capture=1;
                if(s->attack&GRAB_OPEN) {
                    b->capture=1;
                    if(s->kind==CAPTURE_HELPER) for(int k=0;k<m->count;k++) {
                        Part *next=m->part+k;
                        if(next->kind!=CAPTURE_HELPER || next->start!=s->start+s->duration) continue;
                        b->spawn[k][0]=p->x+dx;b->spawn[k][1]=p->y+dy;b->ready[k]=2;
                    }
                }
                return 0;
            }
            if(!free && damage) {
                const ImpactSet *grab=&b->impacts;
                if(b->capture && grab->parent && s->kind && s->id==grab->helper) {
                    q->x=p->x+dx+facing*4*grab->bindX;
                    q->y=p->y+dy+4*grab->bindY;
                    q->subX=0;q->subY=q->y*1000;
                }
                b->capture=0;
                if(m->events) for(int k=0;k<m->count;k++) {
                    Part *e=m->part+k;
                    if(e->kind==EVENT_TRACK && e->near==BOUNCE_OP && e->id==s->id) {
                        b->velocity=4000*e->x;p->vy=4000*e->y;
                    }
                }
            }
            if(!free && damage && m->events) for(int k=0;k<m->count;k++) {
                Part *e=m->part+k;
                if(e->kind==EVENT_TRACK && e->near==ON_HIT_COST_OP && e->id==s->id &&
                   b->tick>=e->start && b->tick<e->start+e->duration) {
                    q->power=q->power>e->x?q->power-e->x:0;
                    q->stun=e->y;q->vy=q->y=q->subY=0;
                }
            }
            q->fallLock=(s->path==WINDUP || launch || timedLaunch || q->rebound.state || (wh?wh->fall:(s->attack&4))) && (q->y<0 || q->vy<0);
            q->fallDamage=q->fallLock?(int)((unsigned)s->attack>>8):0;
            arm_recovery(p,q,s->id);
            if(score && s->attack!=2) {
                p->combo=q->state==HURT && p->comboTicks?p->combo+1:1;
                p->comboTicks=100;
            }
            return damage;
        }
    }
    return 0;
}

static int tech_contact(Actor *p,Actor *q,int *recoil) {
    return contact_parts(p,q,recoil,0);
}
