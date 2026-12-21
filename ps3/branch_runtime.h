#pragma once
// Hidden branch records occupy normal, bounded part slots. No script text
// is interpreted on the rendering thread, and no heap is needed per tick.
static int valid_event(const Part *e) {
    if(!e->hidden || e->attack || e->near<HEAL_OP || e->near>CHASE_OP) return 0;
    switch(e->near) {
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
    if(b->branchEnd && b->tick>=b->branchEnd) return 0;
    for(int j=0;j<m->count;j++) {
        Part *e=m->part+j;
        if(e->kind!=EVENT_TRACK) continue;
        if(e->near==REVERSE_OP && b->tick==m->part[0].duration && !b->reversed) return 0;
        if(b->tick<e->start || b->tick>=e->start+e->duration) continue;
        switch(e->near) {
        case CHARGE_OP: {
            int button=e->y==0?OK:e->y==1?RANDOM:HELP;
            if(!b->branchEnd && b->tick>=e->x &&
               (!(b->held&button) || b->tick==e->start+e->duration-1)) {
                destination=e->far;
                end=e->limit;
            }
            break;
        }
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
        ArtFrame f;int boxes[64];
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
