#pragma once
#include <stdint.h>
#include "cues.h"
#include "impact.h"
#include "hit_windows.h"
enum {TECH_CLSN=64, TECH_BYTES=9450000, TECH_PARTS=128, LIVE_PARTS=64};
enum {EVENT_TRACK=54,REPEAT_HIT=64,CONTACT_FOLLOW=128};
enum {HEAL_OP=1,TURN_MOVE_OP,REARM_OP,FINISH_OP,BOUNCE_OP,REVERSE_OP,REPEAT_OP,CHARGE_OP,SHIFT_OP,CHASE_OP,OVERRIDE_OP,VICTIM_LIFE_OP,BODY_SHIFT_OP,RELEASE_OP,VICTIM_POWER_OP,DEFER_COST_OP,LAND_OP,PULSE_OP,MISS_OP,BODY_MIN_OP,WINDOW_OP,
      RANGE_VX_OP,DIVE_OP,NO_PUSH_OP,ENTRY_POWER_OP,SHRINK_OP,AIR_CANCEL_OP,RANGE_POS_OP,TRACK_VEL_OP,
      HELD_FINISH_OP,ON_HIT_COST_OP,EXIT_BACK_OP,ORB_BIND_OP,TRAP_OP,LEFT_EDGE_OP,MIST_OP};
enum {MIST_FORWARD=64,MIST_BACK,MIST_DODGE,RIDE,RIDE_A,RIDE_B,RIDE_C,RIDE_CHARGE,RIDE_FLAME,RIDE_RAIN,RIDE_ORB};
typedef struct {
    int owner,part,age,active,expand,end,x,y,dir;
    int evade,tap,remaining,air;
} Mist;
enum {CAPTURE_HELPER=33, GROUND_TRAP=37, RING_SLOT=49, EFFECT_SLOT=58};
enum {STATUS_HIT=8, UNBLOCKABLE=16, GRAB_OPEN=32, BIND_TRACK=62};
enum {TEMPLATE=64, ENTRY, SMOKE, ASSIST, WAVE, SHURIKEN, RICOCHET};
enum { WINDUP=1,AIR_HOLD,SCATTER,DELAYED,SPRAY,DROPLET,SWARM,VOLLEY,LINK_START,ROOT_FLAME,PUPPET_RUN,PUPPET_CHAIN,REPEAT_DASH,LINK_BODY };
typedef struct {
    int near,far,limit,id,kind,start,duration,x,y,vx,offset,count;
    int damage,chip,pause,stun,push,lift,active,period;
    int vy,rx,ry,rv,randomDamage,targetPause,hitmask,hidden,velocity[4][3],attack;
    // Runtime metadata after the 41 on-disk words.
    unsigned short path,loopTime;
} Part;
typedef struct {
    int id,key,cost,count,sounds,superTime,moveTime,invulnerable,darken,dim,fadeStart,fadeStep;
    Part part[TECH_PARTS];
    int sound[12][3],duration,hold,until,period,from,threshold,events,direct;
    int pinStart,pinEnd,pinAge,anchor,shift,airPart,gravity,landing,friction,landX;
} Technique;
typedef struct {
    Technique list[24];
    struct FreeShot {
        int move,part,age,x,y,dir,hit,count,vy,vx,stop,hp,hurt,mount,life;
    } freeShot[LIVE_PARTS];
    unsigned char routes[96][9];
    int routeCount,helperHit,helperType,helperPart,leapCount,leap[16][6],prior;
    int origin[TECH_PARTS][2],drag[TECH_PARTS];
    int ready[TECH_PARTS],spawn[TECH_PARTS][2];
    unsigned char released[TECH_PARTS];
    int count,size,current,tick,hits[TECH_PARTS],counts[TECH_PARTS],cursor[12],input[10],ages[10],previous;
    unsigned char gates[640];
    int skip[TECH_PARTS];
    int victimDamage,helperTick,capture,held,branchEnd,reversed,targetDelay;
    int pending,contactState,contactType,pauseLeft,velocity;
    Mist mist;
    int mountButton,rideTime;
    unsigned seed;
    int jitter[TECH_PARTS][3];
    CueBank cues;
    ImpactSet impacts;
    WindowSet windows;
    unsigned char bytes[TECH_BYTES];
    uint32_t impactPixels[IMPACT_BYTES/4];
} Book;
typedef struct {int off,w,h,x,y,ratio,flip,time,n,nh,element;} ArtFrame;
// Zabuza AIR 6577 starts with 8 x 8 ticks. Helper 991 and the
// screen Explod each start once, then loop only the final 22 frames.
static inline int mist_art_tick(const Mist *v,const Part *fog) {
    int t=v->age-(v->age>=v->expand?v->expand:0);
    int prefix=64;
    if(fog->duration<=prefix) return 0;
    return t<prefix?t:prefix+(t-prefix)%(fog->duration-prefix);
}
static inline int mist_active(const Book *b) {
    const Mist *v=&b->mist;
    return v->owner && v->age>=v->active && v->age<v->end;
}
static inline Technique *tech_current(Book *b) {
    return b->current?b->list+b->current-1:0;
}
// Real simulation time for unbound helpers. A root ChangeState may skip
// animation frames and HitDef pauses may freeze only the two combatants.
static inline int track_time(const Technique *m,const Part *s,int tick) {
    int age=tick-s->start;
    if(s->attack&REPEAT_HIT) for(int k=0;k<m->count;k++) {
        const Part *e=m->part+k;
        if(e->kind==EVENT_TRACK && e->near==REPEAT_OP && e->id==s->id && tick>=e->start)
            age=(e->y==1 && tick<e->start+e->duration)?e->x:tick-e->start+e->x;
    }
    return age;
}
// Backdrop markers are restricted to the caster and the actual hit window.
enum {SCENE_BACKDROP=50,SCENE_SCREEN=34,SCENE_TARGET=18};
static inline int capture_scene(const Book *b) {
    if(!b->capture || !b->current) return 0;
    const Technique *m=&b->list[b->current-1];
    for(int k=0;k<m->count;k++) {
        const Part *a=&m->part[k];
        if(a->kind==SCENE_BACKDROP && !a->attack && b->tick>=a->start && b->tick<a->start+a->duration) return 1;
    }
    return 0;
}
static inline int art_tick(const Part *a,int age) {
    if(a->kind>=SHURIKEN) return age%4;
    if(a->kind==TEMPLATE && a->id==3160 && a->near>0) return age%a->near;
    if((a->kind&3)==2 && !a->attack && a->near>0 && a->near<=480) return age%a->near;
    return age;
}
static inline int part_age(const Book *b,const Part *s,int slot) {
    // Each slot lives for one generation. Do not carry a contact into the next.
    if(s->kind==RING_SLOT || s->kind==EFFECT_SLOT) {
        int period=s->kind==RING_SLOT?s->near:s->period;
        if(b->tick<s->start || b->tick>=s->far || period<=0) return -1;
        return (b->tick-s->start)%period;
    }
    if(!b->drag[slot]) return b->tick+b->skip[slot]-s->start;
    int age=b->helperTick-s->start;
    if(b->counts[slot] && age>=b->hits[slot]) {
        int stopped=age-b->hits[slot]+1;
        age-=stopped<s->pause?stopped:s->pause;
    }
    return age;
}
// ChangeAnim loops only the body. Helpers and their hitboxes keep their own time.
static inline int body_age(const Technique *m,int tick,int *age) {
    int index=0;
    for(int i=0;i<m->count;i++) if(!m->part[i].kind && m->part[i].start<=tick) index=i;
    if(m->pinEnd && tick>=m->pinStart) {
        *age=m->pinAge+(tick<m->pinEnd?0:1+tick-m->pinEnd);
        return 0;
    }
    if(m->hold && tick<m->until && tick>=m->part[m->hold-1].start) {
        index=m->hold-1;
        *age=tick-m->part[index].start;
        if(*age-*age%m->period>m->threshold) *age=m->from+*age%m->period;
    } else *age=track_time(m,m->part+index,tick);
    return index;
}
int tech_frame(const Book *,const Part *,int,ArtFrame *,int *);

// Collision and drawing use exactly the same per-instance helper coordinates.
static inline int tech_x(const Book *b,const Part *a,int j,int age) {
    if(a->path==REPEAT_DASH && age>=5) {
        // PosAdd at 5. ChangeAnim restarts the 1206 VelSets on 27,47,67,87.
        int x=0,v=0;
        for(int t=5;t<age && t<105;t++) {
            int phase=t<27?t:(t-27)%20;
            if(phase==5) v=10;
            if(phase==7) v=30;
            if(phase==17) v=-30;
            x+=v;
        }
        return x*4;
    }
    if(b->current && b->list[b->current-1].landing==j+1) {
        const Technique *m=b->list+b->current-1;
        int dx=0,v=a->vx;
        for(int t=0;t<age;t++) {dx+=v;v=(int64_t)v*m->friction/1000;}
        return m->landX+dx/1000;
    }
    // A one-tick VelSet on a standing helper decays under stand.friction.
    // Use the same integral for AIR rendering and contact, stopping on MoveHit.
    if(a->kind<TEMPLATE && b->drag[j]>0) {
        if(b->hits[j] && age>=b->hits[j]) age=b->hits[j]-1;
        int dx=0;
        for(int k=0;k<4;k++) {
            const int *e=a->velocity[k];
            if(e[0]<0 || e[2] || age<=e[0]) continue;
            int v=(a->kind&8)?-e[1]:e[1];
            for(int t=e[0];t<age && v;t++) {
                dx+=v;
                v=(int64_t)v*b->drag[j]/1000;
            }
        }
        return b->origin[j][0]+a->x*4+dx/1000;
    }
    int v=a->vx;
    int64_t dx=(int64_t)age*v;
    if(a->kind && a->kind<TEMPLATE) for(int k=0;k<4;k++) {
        const int *e=a->velocity[k];
        if(!e[2] && e[0]>=0 && e[0]<age) {
            int speed=(a->kind&8)?-e[1]:e[1];
            dx+=(int64_t)(age-e[0])*(speed-v);
            v=speed;
        }
    }
    return b->origin[j][0]+(a->x+b->jitter[j][0])*4+(a->kind?(int)(dx/1000):0);
}
// VelSet replaces vertical velocity, so gravity accumulates separately
// before and after each change. Positions use four units per source pixel.
static inline int fall_offset(const Part *a,int age,int gravity) {
    int start=0;
    int64_t total=0;
    for(int k=0;k<4;k++) {
        const int *e=a->velocity[k];
        if(e[2]!=2 || e[0]<=start || e[0]>=age) continue;
        int n=e[0]-start;
        total+=(int64_t)n*(n-1);start=e[0];
    }
    int n=age-start;
    return (int)((total+(int64_t)n*(n-1))*gravity/2000);
}
static inline int tech_y(const Book *b,const Part *a,int j,int age) {
    int y=b->origin[j][1]+(a->y+b->jitter[j][1])*4;
    if(!a->kind) return y;
    if(a->kind==EFFECT_SLOT) return y+(age>1?(age-1)*b->jitter[j][2]/25:0);
    if(b->current && b->list[b->current-1].airPart==j+1)
        y+=fall_offset(a,age,b->list[b->current-1].gravity);
    int v=a->vy+b->jitter[j][2]*4000;
    int64_t dy=(int64_t)age*v;
    for(int k=0;k<4;k++) {
        const int *e=a->velocity[k];
        if(e[2]==2 && e[0]>=0 && e[0]<age) {
            dy+=(int64_t)(age-e[0])*(e[1]-v);
            v=e[1];
        }
    }
    return y+(int)(dy/1000);
}

// Detached helpers still follow VelSet changes on their original clock.
static inline int travel(const Part *a,int age,int speed,int axis) {
    int64_t distance=(int64_t)speed*age;
    for(int k=0;k<4;k++) {
        const int *e=a->velocity[k];
        if(e[2]!=axis || e[0]<0 || e[0]>=age) continue;
        int next=(!axis && (a->kind&8))?-e[1]:e[1];
        distance+=(int64_t)(age-e[0])*(next-speed);
        speed=next;
    }
    return (int)(distance/1000);
}
static inline int free_x(const struct FreeShot *f,const Part *a) {
    if(a->kind>=TEMPLATE) return f->x;
    return f->x+f->dir*travel(a,f->age,f->vx,0);
}
static inline int free_y(const struct FreeShot *f,const Part *a) {
    if(a->kind>=TEMPLATE) return f->y;
    int age=f->age-(a->path==SCATTER && f->age>0);
    return f->y+travel(a,age,f->vy,2);
}

// The source holds the invisible action 9999 until ChangeAnim elem=2.
static inline int wave_hidden(const Technique *m,int tick) {
    if(tick<40 || tick>=310) return 0;
    for(int i=0;i<m->count;i++) if(m->part[i].kind==WAVE) return 1;
    return 0;
}
static inline int helper_age(const Part *s,int t) {
    return s->kind==TEMPLATE && s->duration>0?t%s->duration:t;
}
