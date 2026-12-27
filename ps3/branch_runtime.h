#pragma once
#include "camera.h"
// Hidden branch records occupy normal, bounded part slots. No script text
// is interpreted on the rendering thread, and no heap is needed per tick.
static int valid_event(const Part *e) {
    if(!e->hidden || e->attack || e->near<HEAL_OP || e->near>MIST_OP) return 0;
    switch(e->near) {
        case PULSE_OP:return (unsigned)e->far<=120 && e->duration==1 &&
            e->x>=-100 && e->x<=100 && e->y>=-100 && e->y<=100;
        case RANGE_VX_OP:return e->duration==1 && (unsigned)e->far<=4000;
        case DIVE_OP:return e->x>0 && e->x<=100;
        case NO_PUSH_OP:return !e->x && !e->y && !e->far;
        case HELD_FINISH_OP:return e->start+e->duration==e->far && e->far<=960 &&
            e->x>0 && e->x<=9000 && (unsigned)e->y<=480 && e->limit>=e->start && e->limit<e->far;
        case ON_HIT_COST_OP:return e->x>=0 && e->x<=9000 && e->y>0 && e->y<=480;
        case EXIT_BACK_OP:return e->duration==1;
        case TRAP_OP:return (unsigned)e->far<(unsigned)e->y && e->y>0 && e->y<=480 &&
            e->x>0 && e->x<=999 && e->limit>=-100 && e->limit<=0;
        case MIST_OP:return e->duration==1 && (unsigned)e->limit<TECH_PARTS &&
            e->x>0 && e->x<e->y && e->y<=480 && e->far>e->y && e->far<=3600;
        case LEFT_EDGE_OP:return e->duration==1 && (unsigned)e->x<=1000;
        case ORB_BIND_OP:return e->limit>0 && e->limit<=480 && e->far>0;
        case RANGE_POS_OP:return e->duration<=2 && e->far>=-4096 && e->far<=e->limit && e->limit<=4096;
        case TRACK_VEL_OP:return e->duration>0 && e->duration<=480 && !e->far;
        case AIR_CANCEL_OP:return (unsigned)e->x<3 && e->duration==1 && e->far>0 && e->far<=65535;
        case SHRINK_OP:return (unsigned)e->x<=480 && e->y>0 && e->y<=480;
        case ENTRY_POWER_OP:return !e->start && e->duration==1 && e->x>=-9000 && e->x<=9000;
        case WINDOW_OP:return (unsigned)e->x<=120 && e->duration>0 && e->duration<=480;
        case MISS_OP:return e->duration==1 && e->far>e->start && e->far<=960;
        case BODY_MIN_OP:return e->far>=-1000 && e->far<=1000 && e->x>=-1000 && e->x<=1000;
        case BODY_SHIFT_OP:return e->far>=-1000 && e->far<=e->y && e->y<=1000 && e->x>=-1000 && e->x<=1000;
        case RELEASE_OP:return e->x>=-100 && e->x<=100 && e->y>=-100 && e->y<=100;
        case OVERRIDE_OP:return (unsigned)e->x<=1000 && (unsigned)e->y<=1;
        case LAND_OP:return e->x>=-250 && e->x<=0 && e->far==e->start+e->duration;
        case DEFER_COST_OP:return e->duration==1 && e->start>0 && e->x>0 && e->x<=9000;
        case VICTIM_POWER_OP:
        case VICTIM_LIFE_OP:return e->x>0 && e->x<=999 && (unsigned)e->y<=1 && (unsigned)e->far<100;
        case CHASE_OP:return (unsigned)e->x<TECH_PARTS && e->y>e->x && e->y<=TECH_PARTS && llabs((long long)e->far)<=1000;
        case HEAL_OP:return e->x>0 && e->x<=999 && (unsigned)e->y<=1;
        case CHARGE_OP:return (unsigned)e->y<3 && e->x>=e->start &&
            e->far>=e->start+e->duration-1 && e->limit>e->far && e->limit<=1440;
        case REARM_OP:return (unsigned)e->x<=120;
        case REPEAT_OP:return (unsigned)e->x<=480;
        case BOUNCE_OP:return abs(e->x)<=100 && abs(e->y)<=100;
        default:return 1;
    }
}
static int branch_tick(Actor *p,Technique *m) {
    Book *b=&p->book;
    Actor *q=game.p+(p==game.p);
    int destination=0,end=0;
    int startGap=(q->x-p->x)*p->dir-p->motion.front-q->motion.front;
    if(b->branchEnd && b->tick>=b->branchEnd) return 0;
    for(int j=0;j<m->count;j++) {
        Part *e=m->part+j;
        if(e->kind!=EVENT_TRACK) continue;
        if((e->near==REVERSE_OP || e->near==OVERRIDE_OP) && b->tick==m->part[0].duration && !b->reversed) return 0;
        if(b->tick<e->start || b->tick>=e->start+e->duration) continue;
        switch(e->near) {
        case MIST_OP: {
            Part *fog=m->part+e->limit;
            b->mist=(Mist){.owner=b->current,.part=e->limit,.active=e->x,.expand=e->y,
                .end=e->x+e->far,.x=p->x+4*p->dir*fog->x,.y=p->y+4*fog->y,.dir=p->dir};
            fire_cues(b,e->id,0,0,0,0,NULL);
            break;
        }
        case LEFT_EDGE_OP:
            for(int k=0;k<m->count;k++) {
                Part *h=m->part+k;
                if(h->kind!=1 || h->id!=e->id || h->start!=e->start) continue;
                // Snapshot the clamped viewport, independently of render cadence.
                int z=1000,cx=(p->x+q->x)/2,y=0;
                if(game.stage.width>0 && game.stage.height>0)
                    follow_fighters(&game,1,&z,&cx,&y);
                b->ready[k]=2;b->spawn[k][0]=cx-640000/z+4*e->x;
                b->spawn[k][1]=0;
            }
            break;
        case TRAP_OP:
            if(!b->capture) break;
            if(q->state!=HURT) {b->capture=0;break;}
            for(int k=0;k<m->count;k++) {
                Part *h=m->part+k;
                if(h->kind!=GROUND_TRAP || h->id!=e->id || !b->hits[k]) continue;
                int age=b->tick-h->start-b->hits[k]+1-h->targetPause;
                q->x=b->origin[k][0];
                q->y=q->subX=q->subY=q->vy=q->vx=0;
                if(age==e->far) b->victimDamage+=e->x;
                if(age>=e->y) {
                    b->capture=0;q->vy=4000*e->limit;
                    q->stun=h->stun>age?h->stun-age:1;
                }
                break;
            }
            break;
        case HELD_FINISH_OP: {
            int cpu=game.autoSide[p!=game.p];
            int cmd=cpu?b->tick==e->limit:((b->held&(DOWN|RANDOM))==(DOWN|RANDOM));
            if(cmd && q->state==HURT && p->power>=e->x) {
                b->tick=e->far;p->power-=e->x;b->pauseLeft=e->y;
                b->cues.voices=0;
            } else if(b->tick+1==e->far) {
                b->cues.voices=0;b->branchEnd=e->far;
            }
            break;
        }
        case EXIT_BACK_OP:
            if(p->back.mode && !p->y) {
                b->current=b->pauseLeft=0;
                action(p,IDLE);
                p->back.remaining=2;p->back.air=0;p->back.lastDir=p->dir;
                retreat_step(p,0,0,p->dir,1,-p->dir);
                return 1;
            }
            break;
        case RANGE_POS_OP: {
            if(b->tick!=e->start || startGap<4*e->far || startGap>4*e->limit) break;
            int rel=e->duration==2;
            p->x=bound_position(p->x+p->dir*(4*e->x+(rel?startGap:0)),wall(-1)+width(p,-1),wall(1)-width(p,1));
            p->y=bound_position((rel?q->y:p->y)+4*e->y,-4000,0);
            p->subY=p->y*1000;p->subX=0;p->warped=1;
            break;
        }
        case TRACK_VEL_OP:
            b->velocity=e->x;p->vy=e->y;
            break;
        case RANGE_VX_OP: {
            int gap=(q->x-p->x)*p->dir-p->motion.front-q->motion.front;
            b->velocity=4*(gap<=e->far?e->x:e->y);
            break;
        }
        case DIVE_OP:
            p->vy=4000*e->x;
            break;
        case LAND_OP:
            if(p->vy>=0 && p->y>=4*e->x) {
                p->y=p->vy=p->subY=0;
                b->tick=e->far;
            }
            break;
        case CHARGE_OP: {
            int button=e->y==0?OK:e->y==1?RANDOM:HELP;
            if(!b->branchEnd && b->tick>=e->x &&
               (!(b->held&button) || b->tick==e->start+e->duration-1)) {
                destination=e->far;
                end=e->limit;
            }
            break;
        }
        case MISS_OP:
            // MoveContact also counts a guarded hit. Check this helper only.
            for(int k=0;k<m->count;k++) {
                const Part *a=m->part+k;
                if(a->kind==1 && a->attack && a->id==e->id && !b->counts[k] &&
                   a->start<=b->tick && a->start+a->duration==e->far) {
                    b->tick=e->far;
                    break;
                }
            }
            break;
        case BODY_MIN_OP:
        case BODY_SHIFT_OP: {
            int widths=p->motion.front+q->motion.front;
            int gap=(q->x-p->x)*p->dir-widths;
            if(gap>=4*e->far && (e->near==BODY_MIN_OP || gap<=4*e->y)) {
                p->x=bound_position(q->x+p->dir*(4*e->x-widths),wall(-1)+width(p,-1),wall(1)-width(p,1));
                p->warped=1;p->subX=0;
            }
            break;
        }
        case RELEASE_OP:
            if(b->capture && q->state==HURT) {
                b->capture=0;q->vx=4000*q->dir*e->x;q->vy=4000*e->y;
                q->subY=q->y*1000;
            }
            break;
        case DEFER_COST_OP:
            if(b->capture) p->power=p->power>e->x?p->power-e->x:0;
            break;
        case VICTIM_POWER_OP:
            if(b->capture && q->state==HURT && (!e->far || (b->tick-e->start)%e->far==0))
                q->power=q->power>e->x?q->power-e->x:0;
            break;
        case VICTIM_LIFE_OP:
            // P2StateNo owns this LifeAdd. A miss, guard, expired bind
            // or interruption cannot arm damage against a later target.
            if(b->capture && q->state==HURT && (!e->far || (b->tick-e->start)%e->far==0)) {
                int remaining=q->hp-b->victimDamage-(e->y?0:1);
                if(remaining>0) b->victimDamage+=e->x<remaining?e->x:remaining;
            }
            break;
        case HEAL_OP:
            if(game.life>0 && p->hp>0 && p->hp<game.life) {
                int amount=e->y?game.life/e->x:e->x;
                p->hp+=amount<game.life-p->hp?amount:game.life-p->hp;
            }
            break;
        case FINISH_OP:
            if(b->contactState!=e->id || b->contactType!=2) return 0;
            break;
        case SHIFT_OP:
            if(e->far) p->dir=-p->dir;
            p->x=bound_position(p->x+e->x*4*p->dir,wall(-1),wall(1));
            p->warped=1;
            break;
        case CHASE_OP: {
            if(e->y>m->count || b->skip[e->x]) break;
            Part *s=&m->part[e->x];
            int age=b->tick-e->start;
            int dx=(q->x-p->x)*p->dir;
            int gap=dx-tech_x(b,s,e->x,age)-q->motion.front-p->motion.front;
            if(gap<4*s->near || gap>4*s->far) break;
            int shift=dx+4*e->far-tech_x(b,s,e->x,s->duration);
            b->skip[e->x]=s->duration-age;
            for(int k=e->x+1;k<e->y;k++) {
                b->origin[k][0]+=shift;
                b->skip[k]=s->duration-age;
            }
            break;
        }
        case TURN_MOVE_OP:
            if(e->far&1) p->dir=-p->dir;
            p->x=bound_position(q->x+p->dir*e->x*4,wall(-1)+width(p,-1),wall(1)-width(p,1));
            p->warped=1;p->subX=0;
            if(e->far&2) {
                p->y=bound_position(q->y+e->y*4,-4000,0);
                p->subY=p->y*1000;
            }
            break;
        case REARM_OP:
            for(int k=0;k<m->count;k++) if(!m->part[k].kind && m->part[k].id==e->id) {
                b->hits[k]=0;b->targetDelay=e->x;
            }
            break;
        }
    }
    if(destination) {b->tick=destination;b->branchEnd=end;}
    return 1;
}
// ReversalDef requires overlapping attack boxes (Clsn1 vs Clsn1).
// Handle physical strikes only. No retaliation from proximity or a whiff.
static int reverse_strike(Actor *p,Actor *q,Rect incoming) {
    Book *b=&q->book;
    Technique *m=tech_current(b);
    if(!m || !m->events || b->reversed || b->tick>=m->part[0].duration) return 0;
    for(int j=0;j<m->count;j++) {
        Part *e=m->part+j;
        if(e->kind!=EVENT_TRACK || e->near!=REVERSE_OP ||
           b->tick<e->start || b->tick>=e->start+e->duration) continue;
        ArtFrame f;int boxes[4*TECH_CLSN];
        if(!tech_frame(b,m->part,b->tick,&f,boxes)) return 0;
        for(int k=0;k<f.n;k++) {
            int *r=boxes+4*k;
            Rect a=world(q,(Rect){r[0],r[1],r[2],r[3]});
            if(a.l>incoming.r || a.r<incoming.l || a.t>incoming.b || a.b<incoming.t) continue;
            b->reversed=1;b->tick=m->part[0].duration-1;
            p->spent=1;
            return 1;
        }
    }
    return 0;
}

// Called after Clsn1 vs Clsn2 overlap and before damage. Do not infer
// a counter from distance alone or reuse ReversalDef's attack boxes.
static int override_contact(Actor *attacker,Actor *defender,int projectile) {
    Book *b=&defender->book;
    Technique *m=tech_current(b);
    if(b->mist.evade && mist_active(b) && (!m || m->key!=MIST_DODGE)) {
        if(start_tech(defender,MIST_DODGE,defender->dir)>0) {
            b->mist.evade=0;
            return 1;
        }
    }
    if(!m || !m->events || b->reversed || b->tick>=m->part[0].duration) return 0;
    for(int j=0;j<m->count;j++) {
        Part *e=m->part+j;
        if(e->kind!=EVENT_TRACK || e->near!=OVERRIDE_OP || b->tick<e->start ||
           b->tick>=e->start+e->duration || (projectile && !e->y)) continue;
        int gap=abs(attacker->x-defender->x)-attacker->motion.front-defender->motion.front;
        if(e->x && gap>=4*e->x) continue;
        b->reversed=1;b->tick=m->part[0].duration-1;
        return 1;
    }
    return 0;
}
