#pragma once
// Each helper has its own lifetime. Explods remain tied to P2 after it expires.
static void emit_contact(Book *b,int slot) {
    WindowSet *w=&b->windows;
    ContactEmitter *e=&w->fx;
    int dir=w->live[slot].dir;
    int ref=e->ref[tech_roll(b,4)];
    int x=4*dir*(e->x+tech_roll(b,e->rx));
    int y=4*(e->y-tech_roll(b,e->ry));
    impact_spawn(&b->impacts,ref,-1,x,y,dir,0);
}
static void contact_tick(Book *b) {
    WindowSet *w=&b->windows;
    for(int i=0;i<2;i++) if(w->live[i].dir) {
        int age=++w->live[i].age;
        if(age>=w->fx.life) w->live[i].dir=0;
        else if(age%w->fx.period==0) emit_contact(b,i);
    }
}
static void element_contact(Book *b,const HitWindow *hit,Actor *q,int age,int facing) {
    int guard=q->state==GUARD;
    int k=guard?3:hit->options?tech_roll(b,hit->options):0;
    if(hit->sound[k][1]) {
        Cue e={.offset=hit->sound[k][0],.length=hit->sound[k][1]};
        play_voice(&b->cues,&e);
    }
    if(guard) return;
    if(game.shake<hit->shake) game.shake=hit->shake;
    if(hit->fx.time && age>=hit->fx.after) {
        q->tint.fx=hit->fx;q->tint.age=0;tint_phase(&q->tint);
    }
    WindowSet *w=&b->windows;
    if(w->fx.state==hit->state && age+1>=w->fx.after)
        for(int j=0;j<2;j++) if(!w->live[j].dir) {
            w->live[j].dir=facing;w->live[j].age=0;
            emit_contact(b,j);
            break;
        }
}

// Follow the authored edge, separation and timeout exits. LifeAdd belongs
// to the release state, so a later interruption must cancel it.
static void rebound_tick(Actor *a) {
    Rebound *r=&a->rebound;
    if(!r->state || a->state!=HURT) return;
    Actor *other=game.p+(a==game.p);
    int side=-a->dir;
    int edge=side*(wall(side)-a->x)-width(a,side);
    int distance=side*(a->x-other->x)-width(a,-side)-width(other,side);
    if(edge<4*r->edge || distance>=4*r->distance || a->reboundAge++>=r->ticks) {
        a->vx=4000*a->dir*r->exitX;a->vy=4000*r->exitY;
        a->landedDamage=r->loss;
        r->state=0;
    }
}
