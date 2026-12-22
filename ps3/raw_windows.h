#pragma once
// Keep a complete schedule per statedef. Never combine pieces from two
// controllers, or count two trigger1 clauses as independent alternatives.
static void window_field(Block *b,const char *k,const char *v) {
    HitWindow *h=&b->hit;
    int pair[2]={0,0};
    if(!strcmp(k,"damage") || !strcmp(k,"pausetime") || !strcmp(k,"ground.velocity") ||
       !strcmp(k,"air.velocity")) {
        int speed=strstr(k,"velocity")!=NULL;
        int pause=!strcmp(k,"pausetime");
        if(!raw_vector(v,pair,strchr(v,',')?2:1,speed?-100:0,speed?100:pause?120:999)) {
            b->invalid=1;return;
        }
        if(speed) {
            if(*k=='a') {h->ax=4000*pair[0];h->ay=h->above=4000*pair[1];}
            else {h->gx=4000*pair[0];h->gy=4000*pair[1];}
        } else if(pause) {h->pause=pair[0];h->target=strchr(v,',')?pair[1]:pair[0];}
        else {h->damage=pair[0];h->chip=pair[1];}
    } else if(!strcmp(k,"ground.hittime")) b->invalid|=!raw_vector(v,&h->stun,1,0,300);
    else if(!strcmp(k,"envshake.time")) b->invalid|=!raw_vector(v,&h->shake,1,0,60);
    else if(!strcmp(k,"fall")) b->invalid|=!raw_vector(v,&h->fall,1,0,1);
    else if(!strcmp(k,"fall.recover")) b->invalid|=!raw_vector(v,&h->recover,1,0,1);
    else if(!strncmp(k,"palfx.",6)) b->invalid|=!raw_palette(&h->fx,k+6,v);
    else if(!strcmp(k,"hitsound") || !strcmp(k,"guardsound")) {
        if(!strcmp(v,"-1")) return;
        if(*v!='s' || !raw_vector(v+1,pair,2,0,65535)) {b->invalid=1;return;}
        int which=*k=='h'?0:3;
        h->sound[which][0]=pair[0];h->sound[which][1]=pair[1];
        if(!which) h->options=1;
    } else if(!strcmp(k,"p1stateno") || !strcmp(k,"p2stateno") ||
              !strcmp(k,"guard.pausetime")) b->invalid=1;
}
static int collect_elements(RawState *s,const Block *b) {
    if(b->unknownTrigger || *b->trig[0] || b->invalid || !b->hit.damage || !*b->trig[1]) return 0;
    int end=raw.windowCount;
    for(int group=1;group<=4;group++) {
        const char *expr=b->trig[group];
        if(!*expr) {
            for(int j=group+1;j<=4;j++) if(*b->trig[j]) return 0;
            break;
        }
        if(strncmp(expr,"&(",2)) return 0;
        expr+=2;
        for(;;) {
            int el=0,n=0;
            if(sscanf(expr,"animelem=%3d%n",&el,&n)!=1 || n<=0 || el<1 || el>64 ||
               end>=RAW_WINDOWS || end-s->firstWindow>=MAX_WINDOWS) return 0;
            for(int i=s->firstWindow;i<end;i++) if(raw.windows[i].element==el) return 0;
            HitWindow *h=raw.windows+end++;
            *h=b->hit;h->state=s->id;h->element=el;
            expr+=n;
            if(!strcmp(expr,")")) break;
            if(strncmp(expr,"||",2)) return 0;
            expr+=2;
        }
    }
    raw.windowCount=end;
    s->numWindows=end-s->firstWindow;
    return 1;
}
// Copy only reachable techniques after checking the actual AIR frame count.
// The SND references remain local group/sample pairs until the audio pass.
static void import_windows(Actor *p,RawState *s,Part *part) {
    WindowSet *w=&p->book.windows;
    if(s->hitDefs<2) return;
    if(s->badWindows || !s->numWindows || s->numWindows>MAX_WINDOWS-w->count) {
        p->cmd.skipped++;return;
    }
    for(int i=0;i<s->numWindows;i++)
        if(raw.windows[s->firstWindow+i].element>part->count) {p->cmd.skipped++;return;}
    for(int i=0;i<s->numWindows;i++) {
        HitWindow h=raw.windows[s->firstWindow+i];
        int j=w->count++;
        while(j && (w->hit[j-1].state>h.state ||
              (w->hit[j-1].state==h.state && w->hit[j-1].element>h.element))) {
            w->hit[j]=w->hit[j-1];j--;
        }
        w->hit[j]=h;
    }
    part->active=part->limit=part->hitmask=part->period=0;
}
