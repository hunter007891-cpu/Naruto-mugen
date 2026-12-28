#pragma once
#include "helper_gates.h"

// An attached hit belongs to a part of the current technique. A detached
// projectile, an earlier state, or another fighter's contact cannot unlock it.
static int helper_present(const Book *b,const Technique *m,int id) {
    for(int j=0;j<m->count;j++) {
        const Part *s=m->part+j;
        if(!s->kind || s->id!=id || b->released[j] || s->kind>=TEMPLATE) continue;
        int age=part_age(b,s,j);
        if(age>=0 && age<s->duration) return 1;
    }
    for(int j=0;j<LIVE_PARTS;j++) {
        const struct FreeShot *f=b->freeShot+j;
        if(f->move<1 || f->move>b->count) continue;
        const Technique *owner=b->list+f->move-1;
        if((unsigned)f->part<(unsigned)owner->count && owner->part[f->part].id==id) return 1;
    }
    return 0;
}

static int helper_cancel_allowed(const Actor *p,int state,int age,int target) {
    const Book *b=&p->book;
    if(!p->cmd.baseMotions || p->cmd.used || p->form || b->current<1 || b->current>b->count ||
       b->helperType<1 || b->helperType>2 || !b->helperHit) return 0;
    const Technique *m=b->list+b->current-1;
    int j=b->helperPart-1;
    if(j<0 || j>=m->count || !b->hits[j] || b->released[j]) return 0;
    const Part *part=m->part+j;
    if(!part->kind || !part->attack || part->id!=b->helperHit) return 0;
    int t=part_age(b,part,j);
    if(t<0 || t>=part->duration) return 0;
    for(unsigned i=0;i<sizeof helper_gates/sizeof *helper_gates;i++) {
        const struct HelperGate *g=helper_gates+i;
        if(g->slot!=p->fighter || g->state!=state || g->part!=part->id ||
           !(g->events&b->helperType) || age<g->after || t<g->helperAfter) continue;
        for(int k=0;k<g->count;k++) {
            const struct HelperTarget *dst=helper_targets+g->first+k;
            if(dst->id!=target || p->power<dst->power || (dst->var3 && p->cmd.vars[3])) continue;
            if(dst->missing && (dst->missing==g->helper || helper_present(b,m,dst->missing))) continue;
            return 1;
        }
    }
    return 0;
}
