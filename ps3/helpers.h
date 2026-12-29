#pragma once
// A template is data, never a hitbox on the caster. Each live helper keeps
// its own action, direction, velocity, hitstop and hit history in the pool.
static int template_index(const Technique *m,int state) {
    for(int i=0;i<m->count;i++)
        if(m->part[i].kind>=TEMPLATE && m->part[i].id==state) return i;
    return -1;
}
static void helper_action(Book *b,struct FreeShot *f,int k) {
    if(k<0) {f->move=0;return;}
    Part *s=&b->list[f->move-1].part[k];
    f->part=k;f->hit=f->count=f->age=f->stop=0;
    f->vx=s->vx;f->vy=s->vy;
    if(s->kind!=SMOKE || s->near!=-1) fire_cues(b,s->id,0,0,0,0,NULL);
    if(s->kind==ENTRY) {
        f->hp=s->period;
        f->mount=s->near==-3400 && s->id==3400;
    }
    if(s->kind==SMOKE) {f->x+=f->dir*s->x*4;f->y+=s->y*4;}
}
static void spawn_from(Book *b,int owner,int k,int x,int y,int dir) {
    if(k<0) return;
    for(int i=0;i<LIVE_PARTS;i++) {
        struct FreeShot *f=b->freeShot+i;
        if(f->move) continue;
        *f=(struct FreeShot){.move=owner,.x=x,.y=y,.dir=dir};
        helper_action(b,f,k);
        return;
    }
}
static void spawn_one(Book *b,int k,int x,int y,int dir) {
    spawn_from(b,b->current,k,x,y,dir);
}
#include "mount_runtime.h"
static void spawn_group(Actor *p) {
    Book *b=&p->book;
    Technique *m=tech_current(b);
    // Parent,Time is evaluated on the live clone, not at the caster's feet.
    if(m->key>24 && m->key<MIST_FORWARD) {
        int k=template_index(m,1255);
        if(k<0 || b->tick!=m->part[k].start) return;
        for(int i=0;i<LIVE_PARTS;i++) {
            struct FreeShot *f=b->freeShot+i;
            if(!f->move) continue;
            Technique *owner=b->list+f->move-1;
            Part *s=owner->part+f->part;
            if(owner->key!=m->key-24 || (s->kind!=TEMPLATE && s->kind!=ASSIST)) continue;
            spawn_one(b,template_index(m,15001),f->x,f->y,f->dir);
            f->move=b->current;
            f->y+=4*m->part[k].y;
            helper_action(b,f,k);
        }
        return;
    }
    for(int j=0;j<m->count;j++) {
        Part *s=m->part+j;
        if(s->kind==ENTRY && s->start==b->tick) {
            int x=p->x+p->dir*s->x*4,y=p->y+s->y*4;
            spawn_one(b,j,x,y,p->dir);
            // Legacy entries explicitly use smoke on arrival. New entries
            // reserve action 15001 for the HitOverride / departure state.
            if(!s->near) spawn_one(b,template_index(m,15001),x,y,p->dir);
        }
        if(s->kind!=WAVE || b->tick<s->start || b->tick>=s->near ||
           s->far<=0 || (b->tick-s->start)%s->far || j+3>=m->count || s[3].kind!=WAVE ||
           s[1].kind!=WAVE || s[2].kind!=WAVE) continue;
        // CNS 3250 selects one of three AIR actions per side independently.
        int center=(game.p[0].x+game.p[1].x)/2;
        for(int d=-1;d<=1;d+=2) {
            int alt=tech_roll(b,1000)<500?0:tech_roll(b,1000)<50?1:tech_roll(b,1000)<500?2:3;
            int x=center-d*(600+p->motion.front),y=4*(5-tech_roll(b,200));
            spawn_one(b,j+alt,x,y,d);
            if(j && s[-1].kind==SMOKE && s[-1].near==-1)
                spawn_one(b,j-1,x,y,d);
            else spawn_one(b,template_index(m,15001),x+d*40,y,d);
        }
        break;
    }
}
static int helpers_live(Book *b,int move) {
    for(int i=0;i<LIVE_PARTS;i++) {
        struct FreeShot *f=b->freeShot+i;
        if(f->move==move) {
            int kind=b->list[move-1].part[f->part].kind;
            if(kind>=TEMPLATE && kind!=SMOKE && kind!=WAVE) return 1;
        }
    }
    return 0;
}
// The shared CNS uses independent Random tests in controller order.
static int helper_choice(Book *b,Technique *m,Actor *q,int age,int gap,int walking) {
    if(walking && gap<30) return 15000;
    int idle=template_index(m,15000);
    Part *rule=idle<0?NULL:m->part+idle;
    if(rule && rule->ry>0) {
        if(!walking && age>20 && gap>rule->rx && tech_roll(b,1000)<rule->ry) return 15020;
        if(template_index(m,15105)>=0 && !walking && age>10 &&
           (((q->book.current || move_index(q->state)>=0) && gap<50 && tech_roll(b,1000)<100) ||
            (gap<30 && tech_roll(b,1000)<100))) return 15105;
        if(template_index(m,15040)>=0 && age>(walking?5:20) && q->y<0 &&
           gap<70 && tech_roll(b,1000)<100) return 15040;
        if(!walking) for(int j=0;j<m->count;j++) {
            const Part *a=m->part+j;
            if(a->kind!=ASSIST || gap>a->rv) continue;
            int r=tech_roll(b,1000);
            if(r>=a->near && r<=a->far) return a->id;
        }
        return 0;
    }
    if(!walking && age>20 && gap>50 && tech_roll(b,1000)<700) return 15020;
    if(!walking && age>10 &&
       (((q->book.current || move_index(q->state)>=0) && gap<50 && tech_roll(b,1000)<100) ||
        (gap<30 && tech_roll(b,1000)<100))) return 15105;
    if(age>(walking?5:20) && q->y<0 && gap<70 && tech_roll(b,1000)<100) return 15040;
    if(!walking && gap<=30) for(int i=0;i<m->count;i++) {
        Part *a=m->part+i;
        if(a->kind!=ASSIST) continue;
        int r=tech_roll(b,1000);
        if(r>=a->near && r<=a->far) return a->id;
        if(i+1<m->count && a[1].id==a->id) i++;
    }
    return 0;
}
static void ricochet(Book *b,struct FreeShot *f) {
    helper_action(b,f,template_index(b->list+f->move-1,1256));
    f->vx=4000*(tech_roll(b,6)-3);
    f->vy=-4000*(5+tech_roll(b,5));
}
static void advance_helper(Book *b,struct FreeShot *f,Part *s) {
    Technique *m=b->list+f->move-1;
    Actor *p=game.p+(&game.p[1].book==b),*q=game.p+(p==game.p);
    if(f->stop) {f->stop--;return;}
    int age=++f->age,id=s->id,next=0;
    if(s->kind!=SMOKE || s->near!=-1) fire_cues(b,s->id,age,0,0,0,NULL);
    if(s->path==PUPPET_RUN || s->path==PUPPET_CHAIN) {
        // MoveContact includes a blocked strike. A miss never starts a chain.
        int nextState=0;
        if(s->path==PUPPET_RUN && f->count) nextState=m->id==1400?4310:id+1;
        if(s->path==PUPPET_CHAIN && id==4310) {
            if(age==100) nextState=1271;
            if(!f->count && age%5==0) f->vx=20000;
            if(f->hit && age==f->hit) f->vx=8000;
        } else if(s->path==PUPPET_CHAIN && id%10!=3 && f->count) nextState=id+1;
        if(nextState) {helper_action(b,f,template_index(m,nextState));return;}
        if(age>=s->duration) {f->move=0;return;}
        if(s->path==PUPPET_RUN && age<=2) return;
        // physics=S. A one-shot VelSet decays under stand.friction.
        if(s->path==PUPPET_CHAIN) {
            f->life+=f->vx;
            f->x+=f->dir*(f->life/1000);f->life%=1000;
            f->vx=(int64_t)f->vx*p->motion.friction/1000;
        } else f->x+=f->dir*f->vx/1000;
        if(s->path==PUPPET_RUN && (wall(f->dir)-f->x)*f->dir<=0) f->move=0;
        return;
    }
    if(m->key==RIDE_RAIN || m->key==RIDE_FLAME) {
        rider_child(b,f,s,p);return;
    }
    if(f->mount || (id==3437 && s->kind==TEMPLATE && template_index(m,3400)>=0)) {
        advance_mount(b,m,f,s,p,q);return;
    }
    if(s->kind==SHURIKEN || s->kind==RICOCHET) {
        if(s->kind==SHURIKEN) {
            if(f->count>=s->limit || age>=s->duration ||
               (f->x-wall(f->dir))*f->dir+p->motion.front>=20) {
                ricochet(b,f);return;
            }
            if(q->y<0) f->vy-=2000;
        } else {
            if(age>=s->duration) {f->move=0;return;}
            f->vy+=p->motion.gravity;
        }
        f->x+=f->dir*f->vx/1000;f->y+=f->vy/1000;
        return;
    }
    if(s->kind==SMOKE) {if(age>=s->duration) f->move=0;return;}
    if(f->hurt) {
        if(--f->hurt) return;
        f->y=0;
        next=f->hp>0?15000:15001;
    } else if(s->kind==ENTRY && s->near>0 && age>=s->duration) {
        next=tech_roll(b,1000)<s->near?15190:tech_roll(b,1000)<s->far?15000:15020;
    } else if(id==15000 || id==15020) {
        if((q->x-f->x)*f->dir<-20) f->dir=-f->dir;
        int gap=((q->x-f->x)*f->dir-p->motion.front-q->motion.front)/4;
        next=helper_choice(b,m,q,age,gap,id==15020);
        if(id==15020) f->vx=p->motion.forward;
        else if(!s->rv || age>=s->rv || abs(f->vx)<8000) f->vx=0;
    } else if(s->kind==WAVE) {
        if(age>=s->duration || f->y>=-60) next=15001;
    } else if(id==15040 || id==15105) {
        if(age>2 && f->y>=(id==15040?-20:-4)) next=15106;
    } else if(age>=s->duration) next=15000;
    if(next) {
        int k=template_index(m,next);
        if(k>=0 && k+1<m->count && m->part[k+1].id==next && tech_roll(b,1000)>=500) k++;
        // ChangeState does not zero velocity unless the CNS requests it.
        int drift=id==15020 && next==15000 ? f->vx : 0;
        helper_action(b,f,k);
        if(drift && k>=0 && m->part[k].rv && abs(drift)>=8000) {
            f->x=bound_position(f->x+f->dir*drift/1000,wall(-1),wall(1));
            f->vx=(int64_t)drift*p->motion.friction/1000;
        }
        if(next==15000 || next==15106) f->y=0;
        return;
    }
    for(int k=0;k<4;k++) if(s->velocity[k][0]==age) {
        if(s->velocity[k][2]==2) f->vy=s->velocity[k][1];
        else f->vx=s->velocity[k][1];
    }
    f->x=bound_position(f->x+f->dir*f->vx/1000,wall(-1),wall(1));
    f->y+=f->vy/1000;
    if(s->kind==WAVE || (id==15105 && age>=2)) f->vy+=p->motion.gravity;
    if(id==15040 && age>10) f->vy+=2000;
    if(s->kind==ASSIST && id==15190 && f->vy) f->vy+=p->motion.gravity;
    if(s->kind==ASSIST && !f->vy) f->y=0;
    if((id==15000 || s->kind==ASSIST) && !f->y) f->vx=(int64_t)f->vx*p->motion.friction/1000;
}

// HitOverride -> 15001. Reuse the clone's own AIR Clsn2, without
// displacing the owner's hurtboxes or consuming damage on the owner.
static void helper_override(Actor *q,Rect attack,int damage,int stun) {
    Book *b=&q->book;
    for(int j=0;j<LIVE_PARTS;j++) {
        struct FreeShot *f=b->freeShot+j;
        if(!f->move) continue;
        Technique *m=b->list+f->move-1;
        Part *s=m->part+f->part;
        if(f->hurt || (f->mount && (s->id==3402 || guarded_mount(b))) ||
           m->key==RIDE_RAIN || m->key==RIDE_FLAME) continue;
        if(s->kind!=TEMPLATE && s->kind!=ASSIST && s->kind!=SHURIKEN) continue;
        int rects[256];ArtFrame frame;
        if(!tech_geometry(b,s,s->kind==SHURIKEN?f->age%4:helper_age(s,f->age),&frame,NULL,rects)) continue;
        for(int k=0;k<frame.nh;k++) {
            int *r=rects+4*k,sx=q->motion.sx,sy=q->motion.sy;
            if(attack.r<f->x+(f->dir>0?r[0]:-r[2])*sx/1000 ||
               attack.l>f->x+(f->dir>0?r[2]:-r[0])*sx/1000 ||
               attack.b<f->y+r[1]*sy/1000 || attack.t>f->y+r[3]*sy/1000) continue;
            if(s->kind==SHURIKEN) ricochet(b,f);
            else if(f->hp>0) {
                // ParentVarAdd uses GetHitVar(damage) on entry. Repeated
                // Clsn1 rectangles do not subtract it twice during HitOver.
                int reaction=template_index(m,f->mount?3480:f->y<0?15221:15220);
                f->hp=damage>=f->hp?0:f->hp-damage;
                f->hurt=stun>0?stun:1;
                helper_action(b,f,reaction);
            } else helper_action(b,f,template_index(m,15001));
            break;
        }
    }
}
