#pragma once
// Persistent, actor-bound Explod. Only compile literal P1 bindings with
// single-instance guards and an explicit animation or state selector.
static void overlay_rule(const Block *b,int source) {
    if(source!=-3 || strcmp(b->kind,"explod") || !b->origin || !b->position ||
       !b->attached || !b->persistent || !b->onTop || !b->image || !b->childId ||
       b->invalid || b->unknownTrigger || *b->trig[2] || *b->trig[3] || *b->trig[4] ||
       b->sx<=0 || b->sx>4000 || b->sy<=0 || b->sy>4000 ||
       abs(b->px)>4096 || abs(b->py)>4096 || raw.visualCount>=96) return;
    char guard[48];
    snprintf(guard,sizeof guard,"&(numexplod(%d)=0)",b->childId);
    const char *at=strstr(b->trig[0],guard);
    if(!at || (!strstr(b->trig[0],"stateno=") && !strstr(b->trig[0],"anim=") &&
               !strstr(b->trig[1],"anim="))) return;
    BoundRule *r=raw.visual+raw.visualCount;
    // One slot per animation. The numexplod guard is true before attaching.
    int n=snprintf(r->expr,sizeof r->expr,"1%.*s%s%s",(int)(at-b->trig[0]),b->trig[0],
                   at+strlen(guard),b->trig[1]);
    if(n<0 || n>=(int)sizeof r->expr || !*b->trig[1]) return;
    r->anim=b->image;r->x=b->px;r->y=b->py;r->sx=b->sx;r->sy=b->sy;
    raw.visualCount++;
}
static int overlay_test(Actor *p,int state,int anim,int tick,const char *expr);
static void read_overlays(Actor *p,FILE *air) {
    // No extra texture atlas. The ordinary decoder shares each SFF image
    // once with the rest of the actor, after loading all attacking states.
    static const int poses[]={10,11,12,40,41,42,43,44,47,100,500,501,20,110,7015,0};
    static const int states[]={10,11,12,40,50,50,50,50,52,100,500,501,20,110,7015,0};
    for(int k=0;k<REST+1+13 && raw.visualCount;k++) {
        int id=k<=REST?states[k]:p->motion.attack[k-REST-1];
        RawState *st=raw_state(id);
        int anim=k<=REST?initial_pose(p,poses[k]):st?st->anim:-1;
        if(anim<0 || (k>REST && !id)) continue;
        for(int i=0;i<raw.visualCount;i++) {
            BoundRule *r=raw.visual+i;
            int t=0;
            while(t<2 && !overlay_test(p,id,anim,t,r->expr)) t++;
            if(t==2) continue;
            BoundLayer *l=p->cmd.layer+k;
            Frame frames[24];
            int count=air_action(air,r->anim,p,frames,24);
            if(!count || !raw.onlyAdd || raw.loop>=count) continue;
            l->x=r->x;l->y=r->y;l->sx=r->sx;l->sy=r->sy;l->delay=t;l->count=count;
            for(int j=0;j<count;j++) {
                Frame *a=frames+j;
                l->frames[j]=(BoundFrame){a->offset/4,a->w,a->h,a->x,a->y,a->time,a->flip};
                l->length+=a->time;
                if(j<raw.loop) l->prefix+=a->time;
            }
            break;
        }
    }
}
