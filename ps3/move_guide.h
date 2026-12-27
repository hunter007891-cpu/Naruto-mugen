#pragma once
// The guide reads only the active actor. Do not run scripts or load assets on pause.
enum { GUIDE_ROWS=4 };
// Attack storage order is not button order. Use the same human starter
// records as controller(), ignoring CPU routes and down-only variants.
static inline int guide_slot(const Actor *a,int button,int air) {
    // The CMD route table supersedes the old form's normal attacks.
    if(a->book.routeCount && !a->book.routes[0][0] && !a->book.routes[0][1]) return -1;
    for(int i=0;i<128 && a->rules[i][0];i++) {
        const unsigned char *r=a->rules[i];
        int k=(r[0]>>4)-1;
        if((r[0]&15) || r[5] || !(r[1]&(1<<button)) || (r[2]&48)==32) continue;
        if((r[2]&3) && (r[2]&3)!=air+1) continue;
        if(k>=0 && k<13 && a->motion.attack[k]>0) return k;
    }
    int k=air?10+button:button;
    return a->motion.attack[k]>0?k:-1;
}
// The route table may include destinations without a playable track.
// Include installed combo continuations and their landing transitions.
static inline int guide_chain(const Book *b,const unsigned char *r) {
    int from=r[0]*256+r[1],to=r[2]*256+r[3];
    for(int j=0;j<b->count;j++) {
        const Technique *m=b->list+j;
        if(m->key<12 || m->key>24) continue;
        if(m->id==to) return 1;
        if(!m->events) continue;
        for(int i=0;i<m->count;i++) {
            const Part *e=m->part+i;
            if(e->kind!=EVENT_TRACK || e->near!=LAND_OP) continue;
            int t;
            if(from==m->part[body_age(m,e->far,&t)].id) return 1;
        }
    }
    return 0;
}
static inline int template_index_for_guide(const Technique *t) {
    for(int j=0;j<t->count;j++) if(t->part[j].kind==ENTRY && t->part[j].id==3400 &&
            t->part[j].near==-3400) return 1;
    return 0;
}
static inline int guide_count(const Actor *a) {
    int count=0;
    if(a->cmd.used) {
        for(int i=0;i<a->cmd.used;i++) count+=a->cmd.rules[i].slot>=0;
        return count;
    }
    for(int j=0;j<6;j++) if(guide_slot(a,j%3,j/3)>=0) count++;
    for(int i=0;i<a->book.count;i++) {
        int k=a->book.list[i].key;
        if(k<=11 || (k>24 && k<MIST_FORWARD) || k>=RIDE_CHARGE) count++;
    }
    for(int b=0;b<3;b++) {
        int k=guide_slot(a,b,0);
        if(k>=0) for(int j=0;j<3;j++) if(a->motion.script[k].link[j]&255) count++;
    }
    for(int i=0;i<a->book.count;i++) {
        const Technique *m=a->book.list+i;
        if(m->events) for(int k=0;k<m->count;k++)
            count+=m->part[k].kind==EVENT_TRACK && m->part[k].near==AIR_CANCEL_OP;
    }
    for(int i=0;i<a->book.routeCount;i++) count+=guide_chain(&a->book,a->book.routes[i]);
    return count;
}
static inline int guide_pages(const Actor *a) {
    int n=guide_count(a);
    return n?(n+GUIDE_ROWS-1)/GUIDE_ROWS:1;
}
