#pragma once
// Keep the original roster slot. An alternate bank only replaces this actor's commands.
static int switch_bank(Actor *p,int form) {
    int id=form?form:p->fighter;
    // A selection ID (including Tobi 134) is not a form bank.
    if((unsigned)p->fighter>=134 || (form && !(p->fighter==117 && form>=134 && form<=137)
       && !(p->fighter==110 && form==138))) return 0;
    FILE *bank=fopen(ROOT "tech.bin","rb"),*links=fopen(ROOT "cancel.bin","rb");
    Book *b=&p->book;
    unsigned seed=b->seed;
    memset(b,0,offsetof(Book,bytes));b->seed=seed;
    int ok=get_at(links,id*640,b->gates,640) && load_book(b,bank,id) && load_poses(p,id);
    if(ok) ok=crc32(0,(Bytef *)b->gates,640)==expected[id].gates && load_cues(b,id) && prepare_helpers(p,id) && read_titles(p,id) && bind_pc_inputs(p,p->fighter);
    if(bank) fclose(bank);
    if(links) fclose(links);
    if(!ok) {
        b->count=b->routeCount=0;
        memset(&p->poses,0,offsetof(PoseSet,frames));
    }
    p->form=ok?form:0;
    action(p,IDLE);
    return ok;
}
static int form_input(Actor *a,int key) {
    if(a->state>WALK || a->y || a->vy || a->shot.casting || a->shot.active ||
       a->book.current || a->freeze || (a->fighter!=117 && a->fighter!=110)) return 0;
    if(a->form) {
        if(!(key&BACK)) return 0;
        if(start_tech(a,11,a->dir)<=0) switch_bank(a,0);
        return 1;
    }
    int form=a->fighter==110?(key&BACK?138:0):
             key&OK?134:key&RANDOM?135:key&HELP?136:key&BACK?137:0;
    if(!form) return 0;
    if(a->power>=(form==138?500:3000)) {
        if(!switch_bank(a,form) || start_tech(a,10,a->dir)<=0) switch_bank(a,0);
    }
    return 1;
}
// Resolve per-button contacts, including Helper(ID),MoveHit. No auto-chain on miss.
static int branch_attack(Actor *p,int button,int technique) {
    Book *b=&p->book;
    int k=move_index(p->state);
    if(button<0 || button>2 || (!technique && k<0)) return 0;
    Technique *m=tech_current(b);
    if(technique && (!m || m->key<12)) return 0;
    int state=technique?m->id:p->motion.attack[k];
    int age=technique?b->tick:p->elapsed;
    // A landing starts a new command clock. Only the active body can cancel.
    if(technique && m->events) for(int j=0;j<m->count;j++) {
        Part *e=m->part+j;
        if(e->kind==EVENT_TRACK && e->near==AIR_CANCEL_OP && e->id==state &&
           b->contactState==state && b->contactType==2 && age==e->start && button==e->x) {
            for(int a=10;a<13;a++) if(p->motion.attack[a]==e->far) {
                int old=b->current;
                b->current=0;
                if(strike(p,a)) { b->prior=state;return 1; }
                b->current=old;
            }
            return 0;
        }
        if(e->kind==EVENT_TRACK && e->near==LAND_OP && b->tick>=e->far) {
            int t;
            state=m->part[body_age(m,b->tick,&t)].id;
            age=t;
            break;
        }
    }
    for(int i=0;i<b->routeCount;i++) {
        U8 *r=b->routes[i];
        if(ctrl_u16(r)!=state || !(r[6]&(1<<button)) || age<r[8]) continue;
        int helper=ctrl_u16(r+4),target=ctrl_u16(r+2);
        int contact=helper?(b->helperHit==helper?b->helperType:0):
                    b->contactState==state?(b->contactType==2?1:b->contactType==3?2:0):0;
        if(r[7]==4 && technique && helper) {
            int expired=0;
            for(int j=0;j<m->count;j++) {
                const Part *h=m->part+j;
                if(h->kind==1 && h->id==helper && age>=h->start+h->duration) expired=1;
            }
            if(!expired) continue;
        } else if(!(contact&r[7])) continue;
        for(int j=0;j<13;j++) if(p->motion.attack[j]==target) {
            if(!technique && contact_target(p,k,button)>=0) return 0;
            int old=b->current;
            b->current=0;
            if(strike(p,j)) {b->prior=state;return 1;}
            b->current=old;
            return 0;
        }
        if(p->y || p->vy) {
            // Only a declared airborne starter may continue in the air.
            int aerial=0;
            for(int l=0;l<b->routeCount && !ctrl_u16(b->routes[l]);l++)
                if(b->routes[l][7]) {
                    int first=ctrl_u16(b->routes[l]+2);
                    if(first==state) aerial=1;
                    // A confirmed continuation of this starter can also cancel.
                    for(int z=0;z<b->routeCount && !aerial;z++)
                        if(ctrl_u16(b->routes[z])==first && ctrl_u16(b->routes[z]+2)==state) aerial=1;
                }
            if(!aerial) continue;
        }
        for(int j=0;j<b->count;j++) if(b->list[j].key>=12 && b->list[j].id==target)
            return start_tech(p,b->list[j].key,p->dir)>0;
    }
    return 0;
}
