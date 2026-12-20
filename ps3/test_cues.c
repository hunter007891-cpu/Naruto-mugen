#define main roster_main
#include "test_roster.c"
#undef main
// Decode the shipped bank. Check voice lifetime independently of the renderer.
static int mix_frame(CueBank *c) {
    int nonzero=0;
    for(int j=0;j<800;j++) nonzero+=cue_mix(c)!=0;
    return nonzero;
}
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    Book *b=&p->book;
    CueBank *c=&b->cues;
    decode(q,stdin);decode(p,stdin);
    for(int i=0;i<139;i++) {
        c->count=c->voices=0;
        load_cues(b,i);
        assert(c->count>0);
        int sounds=0;
        for(int j=0;j<c->count;j++) {
            Cue *e=c->events+j;
            if(e->kind) continue;
            c->voices=0;
            play_voice(c,e);play_voice(c,e);
            assert(c->voices==1);
            c->active[0].pos=3*e->length-1;
            cue_mix(c);
            assert(!c->voices);
            sounds++;
        }
        printf("profile %d sounds %d\n",i,sounds);
        assert(sounds);
    }
    U8 short_header[4]={0,0,0,1};
    assert(!read_cues(c,short_header,short_header+4));
    // Use the same character on both sides, as in the supplied reference.
    *q=*p;
    for(int d=-1;d<=1;d+=2) for(int key=1;key<=8;key+=key==1?6:1) {
        assert(switch_bank(p,0) && switch_bank(q,0));
        reset(d,key==8?220:500);
        assert(start_tech(p,key,d)==1);
        int heard=0,tail=0,peak=0,loop=0,fx=0;
        for(int t=0;t<410;t++) {
            update(&m,(int[]){0,0},(int[]){0,0});
            if(b->current && key==1 && b->tick==100) {
                int age;
                Technique *tech=tech_current(b);
                assert(tech->part[body_age(tech,100,&age)].id==1002 && age>=5 && age<=10);
                loop=1;
            }
            if(p->combo>peak) peak=p->combo;
            for(int j=0;j<BURSTS;j++) fx+=c->burst[j].cue && !c->burst[j].age;
            int out=mix_frame(c);
            heard+=out;
            if(!b->current) tail+=out;
            assert(!q->book.cues.voices);
        }
        printf("dir %d key %d combo %d damage %d audio %d tail %d sparks %d\n",
               d,key,peak,10000-q->hp,heard,tail,fx);
        assert(heard && tail && !b->current && !c->voices);
        if(key==1) assert(peak==15 && loop && q->hp==9864);
        if(key==8) assert(peak==5 && q->hp==9700 && fx>=5);
        if(key==7) assert(peak==1 && q->hp==9740);
    }
}
