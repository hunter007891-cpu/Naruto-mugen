// Use the installed banks. Verify each author-defined spawn and resource cost.
#include "fight.c"
#include <assert.h>

static void check_move(int slot,int id,int key,int cost,int first,int expected,int hp) {
    Actor *actor=game.p;
    Book *b=&actor->book;
    actor->fighter=slot;
    assert(switch_bank(actor,0));
    actor->power=cost-1;
    assert(start_tech(actor,key,1)<0 && actor->power==cost-1);
    actor->power=cost;
    assert(start_tech(actor,key,1)==1 && !actor->power);
    Technique *m=tech_current(b);
    assert(m && m->id==id && actor->titles[b->current-1][0]);
    int n=0;
    for(int j=0;j<m->count;j++){
        Part *a=m->part+j;
        if(a->kind!=ENTRY) continue;
        assert(a->start==first+(slot==24 || slot==116?n:0));
        assert(a->period==hp);
        n++;
    }
    assert(n==expected);
    if(slot==6) {
        assert(m->duration==320 && !wave_hidden(m,39) && wave_hidden(m,40));
        assert(wave_hidden(m,309) && !wave_hidden(m,310));
        int choices=0;
        for(int j=0;j<b->cues.count;j++) {
            Cue *e=b->cues.events+j;
            if(e->state==3050 && !e->kind && e->flags) choices++;
        }
        assert(choices>0);
        int count=0;
        for(int t=0;t<m->duration;t++) {
            b->tick=t;
            spawn_group(actor);
            for(int k=0;k<LIVE_PARTS;k++) {
                struct FreeShot *f=b->freeShot+k;
                if(f->move && m->part[f->part].kind==WAVE) {
                    assert(t>=30 && t<300 && t%5==0);
                    count++;
                }
            }
            memset(b->freeShot,0,sizeof b->freeShot);
        }
        assert(count==108);
        printf("108 wave spawns, %d random sound entries, recovery at 310 OK\n",choices);
    } else if(hp) {
        b->tick=first;
        spawn_group(actor);
        struct FreeShot *f=b->freeShot;
        assert(f->move && f->hp==hp);
        helper_action(b,f,template_index(m,15000));
        Rect box={-5000,-5000,5000,5000};
        helper_override(actor,box,30,4);
        helper_override(actor,box,30,4);
        assert(f->hp==hp-30 && f->hurt==4);
        for(int t=0;t<4;t++) advance_shots(b);
        assert(f->move && !f->hurt && m->part[f->part].id==15000);
        helper_override(actor,box,hp,2);
        for(int t=0;t<500;t++) advance_shots(b);
        assert(!f->move);
    }
    printf("slot=%d state=%d cost=%d entries=%d HP=%d OK\n",slot,id,cost,n,hp);
}
int main(void) {
    check_move(6,3000,7,2000,30,0,0);
    check_move(24,1200,1,1000,31,3,0);
    check_move(41,1100,4,1000,50,1,120);
    check_move(70,1100,4,1000,35,2,0);
    check_move(82,1100,4,1000,35,2,0);
    check_move(108,1400,3,1000,35,1,100);
    check_move(113,1500,6,1000,35,1,100);
    check_move(116,1200,1,1000,31,2,0);
}
