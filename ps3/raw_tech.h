#pragma once
// Extra folders can define more specials than the original two legacy
// slots. Compile direct, grounded HitDefs into the existing per-player
// book while SFF is open. No filesystem access in the combat loop.
static void raw_word(U8 **out,unsigned v) {
    U8 *p=*out;
    p[0]=v>>24;p[1]=v>>16;p[2]=v>>8;p[3]=v;
    *out+=4;
}
static int direct_clip(Actor *p,FILE *air,int key,int cost,RawState *state,int body) {
    Book *b=&p->book;
    if(!state || !state->id || state->air || (!body && !state->damage && !state->heal) || cost<0 || cost>9000 ||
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
    int healing=state->heal && !state->damage;
    if(healing && state->exitTick) length=state->exitTick;
    if(healing && (state->healAt>=length || state->healEnd<=state->healAt)) return 0;
    if(!n || (!body && !active && !healing) || !length || length>480 || size>TECH_BYTES-b->size) return 0;
    int tick=state->firstHit;
    if(state->firstElement>n) return 0;
    for(int i=1;i<state->firstElement;i++) tick+=frames[i-1].time;
    if(tick>=length) return 0;
    if(state->hitElements && n<30 && ((unsigned)state->hitElements>>n)) return 0;
    int offset=b->size,pixel=offset+size,used=offset?raw.bookUsed:0;
    U8 *stream=b->bytes+offset;
    for(int i=0;i<n;i++) {
        Frame *r=frames+i;
        int pixels=r->w*r->h;
        unsigned bytes=(unsigned)pixels*4;
        int at=pixel;
        for(int j=0;j<used;j++) {
            if(raw.bookPixels[j].source==r->offset && raw.bookPixels[j].bytes==bytes) {
                at=(int)raw.bookPixels[j].offset;
                break;
            }
        }
        if(at==pixel && pixels>(TECH_BYTES-pixel)/4) return 0;
        int words[]={at,r->w,r->h,r->x,r->y,1000,r->flip,r->time,r->na,r->nh};
        for(int j=0;j<10;j++) raw_word(&stream,words[j]);
        for(int j=0;j<r->na+r->nh;j++) {
            Rect z=j<r->na?r->attack[j]:r->hurt[j-r->na];
            raw_word(&stream,z.l);raw_word(&stream,z.t);
            raw_word(&stream,z.r);raw_word(&stream,z.b);
        }
        if(at!=pixel) continue;
        if(used<SFF_MAX) {
            raw.bookPixels[used].source=r->offset;
            raw.bookPixels[used].bytes=bytes;
            raw.bookPixels[used++].offset=at;
        }
        U8 *dst=b->bytes+pixel;
        for(int j=0;j<pixels;j++) raw_word(&dst,p->pixels[r->offset/4+j]);
        pixel+=pixels*4;
    }
    raw.bookUsed=used;
    Technique *m=b->list+b->count++;
    m->direct=1;m->id=state->id;m->key=key;m->cost=cost;m->count=1;m->duration=length;
    m->part[0]=(Part){.id=state->id,.duration=length,.offset=offset,.count=n,
        .vx=state->speed,.push=state->vx,.lift=state->vy,.stun=state->stun,.limit=!(state->hitPeriod || state->hitElements),
        .period=state->hitPeriod,.hitmask=state->hitElements,
        .pause=state->pause,.targetPause=state->targetPause,.active=tick,.damage=state->damage,
        .chip=state->guard,.attack=1};
    for(int j=0;j<4;j++) m->part[0].velocity[j][0]=-1;
    if(!healing && !body) import_windows(p,state,&m->part[0]);
    if(healing) {
        m->part[0].attack=0;
        m->part[1]=(Part){.id=state->id,.offset=offset,.count=n,.hidden=1,.kind=EVENT_TRACK,
            .near=HEAL_OP,.start=state->healAt,.duration=state->healEnd-state->healAt,
            .x=state->heal,.y=state->divisor};
        m->events=1;m->count=2;
    }
    b->size=pixel;
    return 1;
}
static int direct_technique(Actor *p,FILE *air,int key,int cost,RawState *state) {
    RawState *bound=raw_bound(state);
    if(!bound) return direct_clip(p,air,key,cost,state,0);
    // Reuse the same encoder for parent and bound helper. Commit only after
    // both AIR clips fit, and keep collision on the helper alone.
    Book *b=&p->book;
    int size=b->size,used=raw.bookUsed,slot=b->count,windows=b->windows.count;
    if(slot>=23 || !direct_clip(p,air,key,cost,state,1)) return 0;
    RawState child=*bound;
    child.air=0;
    Technique *m=b->list+slot;
    if(!direct_clip(p,air,key,0,&child,0) || m->duration<bound->disarm ||
       b->list[slot+1].duration<bound->disarm) {
        b->size=size;b->count=slot;raw.bookUsed=used;b->windows.count=windows;
        memset(m,0,2*sizeof *m);
        return 0;
    }
    m->count=2;m->part[0].attack=0;
    Part *a=m->part+1;
    *a=b->list[slot+1].part[0];
    a->kind=1;a->x=child.bx;a->y=child.by;a->vx=0;
    a->active=child.arm;a->duration=child.disarm;
    memset(m+1,0,sizeof *m);b->count--;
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
// Build the same sorted voice bank as the prepared profiles. Decode only
// reachable states and reuse a sample across all occurrences in this folder.
static void raw_tech_audio(Actor *p,FILE *snd) {
    Book *b=&p->book;
    CueBank *c=&b->cues;
    static int16_t samples[48000];
    static struct {SoundId id;int off,n;} cache[CUE_MAX];
    int used=0,bytes=0;
    for(int j=0;snd && j<13+2*b->count;j++) {
        Technique *m=j>=13?b->list+(j-13)/2:NULL;
        int part=m?(j-13)%2:0;
        if(part && (m->count<2 || m->part[1].kind!=1)) continue;
        int id=m?m->part[part].id:p->motion.attack[j];
        RawState *s=id?raw_state(id):NULL;
        if(!s) continue;
        int first=c->count;
        for(int k=0;k<raw.events+3 && c->count<CUE_MAX;k++) {
            SoundId sound;
            int tick=0;
            if(k>=raw.events) {
                int which=k-raw.events;
                if(!m || (!which && c->count!=first)) continue;
                sound=s->sound[which];tick=-which;
            } else {
                if(raw.play[k].state!=id) continue;
                sound=raw.play[k].sound;tick=raw.play[k].tick;
                int el=raw.play[k].element;
                if(el && m) {
                    if(el>m->part[part].count) continue;
                    for(int r=1;r<el;r++) {
                        ArtFrame frame;
                        if(!tech_frame(b,m->part+part,tick,&frame,NULL)) {tick=m->duration;break;}
                        tick+=frame.time;
                    }
                } else if(el) {
                    int a=j<2?LIGHT+j:EXTRA1+j-2;
                    if(el>p->count[a]) continue;
                    for(int r=1;r<el;r++) tick+=p->frames[p->first[a]+r-1].time;
                }
                if(tick>480 || (m && tick>=m->duration)) continue;
            }
            if(sound.group<0) continue;
            int z=0;
            while(z<used && (cache[z].id.group!=sound.group || cache[z].id.number!=sound.number)) z++;
            if(z==used) {
                int n=pcm(snd,sound,samples,48000,16000);
                if(n<=0 || n>(CUE_BYTES-bytes)/2) continue;
                cache[z].id=sound;cache[z].off=bytes;cache[z].n=n;used++;
                U8 *data=(U8 *)c->data;
                for(int r=0;r<n;r++) {
                    data[bytes++]=(uint16_t)samples[r]>>8;
                    data[bytes++]=(uint16_t)samples[r]&255;
                }
            }
            int slot=c->count++;
            while(slot && c->events[slot-1].state>id) {
                c->events[slot]=c->events[slot-1];slot--;
            }
            c->events[slot]=(Cue){.state=id,.tick=tick,.offset=cache[z].off,.length=cache[z].n};
        }
    }
    for(int i=0;i<b->windows.count;i++) {
        HitWindow *h=b->windows.hit+i;
        for(int k=0;k<=3;k+=3) {
            SoundId id={h->sound[k][0],h->sound[k][1]};
            h->sound[k][0]=h->sound[k][1]=0;
            if(!snd || id.group<0) continue;
            int z=0;
            while(z<used && (cache[z].id.group!=id.group || cache[z].id.number!=id.number)) z++;
            if(z==used) {
                if(used>=CUE_MAX) {p->cmd.skipped++;continue;}
                int n=pcm(snd,id,samples,48000,16000);
                if(n<=0 || n>(CUE_BYTES-bytes)/2) {p->cmd.skipped++;continue;}
                cache[z].id=id;cache[z].off=bytes;cache[z].n=n;used++;
                U8 *data=(U8 *)c->data;
                for(int r=0;r<n;r++) {
                    data[bytes++]=(uint16_t)samples[r]>>8;
                    data[bytes++]=(uint16_t)samples[r]&255;
                }
            }
            h->sound[k][0]=cache[z].off;h->sound[k][1]=cache[z].n;
        }
    }
    c->used=bytes;
}
