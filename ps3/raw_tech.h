#pragma once
// Extra folders can define more specials than the original two legacy
// slots. Compile direct, grounded HitDefs into the existing per-player
// book while SFF is open. No filesystem access in the combat loop.
static void raw_word(U8 **out,unsigned v) {
    U8 *p=*out;
    p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;
    *out+=4;
}
static int direct_technique(Actor *p,FILE *air,int key,int cost,RawState *state) {
    Book *b=&p->book;
    if(!state || !state->id || state->air || !state->damage || cost<0 || cost>9000 ||
       b->count>=24 || p->recipe[0]==key || p->recipe[1]==key) return 0;
    Frame frames[64];
    int n=air_action(air,state->anim,p,frames,64);
    int size=0,active=0,length=0;
    for(int i=0;i<n;i++) {
        Frame *r=frames+i;
        if(r->w<1 || r->h<1 || r->time>600 || r->offset%4 ||
           r->offset/4+(unsigned)r->w*r->h>(unsigned)raw.used) return 0;
        size+=40+16*(r->na+r->nh);
        active+=r->na;length+=r->time;
    }
    if(!active || !length || length>480 || size>TECH_BYTES-b->size) return 0;
    int offset=b->size,pixel=offset+size;
    U8 *stream=b->bytes+offset;
    for(int i=0;i<n;i++) {
        Frame *r=frames+i;
        int pixels=r->w*r->h;
        if(pixels>(TECH_BYTES-pixel)/4) return 0;
        int words[]={pixel,r->w,r->h,r->x,r->y,1000,r->flip,r->time,r->na,r->nh};
        for(int j=0;j<10;j++) raw_word(&stream,words[j]);
        for(int j=0;j<r->na+r->nh;j++) {
            Rect z=j<r->na?r->attack[j]:r->hurt[j-r->na];
            raw_word(&stream,z.l);raw_word(&stream,z.t);
            raw_word(&stream,z.r);raw_word(&stream,z.b);
        }
        U8 *dst=b->bytes+pixel;
        for(int j=0;j<pixels;j++) raw_word(&dst,p->pixels[r->offset/4+j]);
        pixel+=pixels*4;
    }
    Technique *m=b->list+b->count++;
    m->id=state->id;m->key=key;m->cost=cost;m->count=1;m->duration=length;
    m->part[0]=(Part){.id=state->id,.duration=length,.offset=offset,.count=n,
        .vx=state->speed,.push=state->vx,.lift=state->vy,.stun=state->stun,.limit=1,
        .pause=state->pause,.targetPause=state->pause,.damage=state->damage,
        .chip=state->guard,.attack=1};
    for(int j=0;j<4;j++) m->part[0].velocity[j][0]=-1;
    b->size=pixel;
    return 1;
}
static int raw_technique(Actor *p,FILE *air,int index) {
    return raw.cost[index]>0 && direct_technique(p,air,index+1,raw.cost[index],raw_state(raw.special[index]));
}
static void link_commands(Actor *p,FILE *air) {
    Book *b=&p->book;
    for(int i=0;i<p->cmd.used;i++) {
        MugenRule *r=p->cmd.rules+i;
        RawState *s=raw_state(r->target);
        if(!s || r->cost<0 || r->cost>9000) continue;
        r->slot=raw_slot(p,s->id);
        if(r->slot>=0) continue;
        int j=0;
        while(j<b->count && b->list[j].id!=s->id) j++;
        if(j==b->count && !direct_technique(p,air,34+j,s->gain<0?-s->gain:0,s)) continue;
        r->tech=1;r->slot=j;
    }
}
static void raw_tech_audio(Book *b,FILE *snd) {
    int16_t samples[8000];
    for(int i=0;i<b->count;i++) {
        Technique *m=b->list+i;
        RawState *s=raw_state(m->id);
        if(!s) continue;
        int n=pcm(snd,s->sound[0],samples,8000,16000);
        if(n<=0 || n>(TECH_BYTES-b->size)/2) continue;
        m->sounds=1;m->sound[0][1]=b->size;m->sound[0][2]=n;
        for(int k=0;k<n;k++) {
            b->bytes[b->size++]=(uint16_t)samples[k]>>8;
            b->bytes[b->size++]=(uint16_t)samples[k]&255;
        }
    }
}
