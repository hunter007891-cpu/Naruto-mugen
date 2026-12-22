// Cross-check the shipped records and the independent, offline CNS reader.
#include "fight.c"
#include <assert.h>
static void direct(Actor *p) {
    FILE *f=tmpfile();
    assert(f);
    fputs("[Statedef 2222]\n[State 2222]\ntype=HitDef\ntrigger1=AnimElem = 2 || AnimElem = 4\n"
          "damage=20,3\npausetime=3,7\nhitsound=S2,4\n"
          "[State 2222]\ntype=HitDef\ntrigger1=AnimElem=6\ntrigger2=AnimElem=8\n"
          "damage=60,7\nground.velocity=-4,-2\npalfx.time=5\n"
          "[Statedef 2223]\n[State 2223]\ntype=HitDef\ntrigger1=AnimElem=2\ndamage=10\n"
          "[State 2223]\ntype=HitDef\ntrigger1=AnimElem=3\ntrigger1=var(3)=1\ndamage=50\n"
          "[Statedef 2224]\n[State 2224]\ntype=HitDef\ntrigger1=AnimElem=2\ndamage=10\n"
          "[State 2224]\ntype=HitDef\ntrigger1=AnimElem=2\ndamage=20\n",f);
    rewind(f);
    memset(&raw,0,sizeof raw);memset(p,0,sizeof *p);
    script_file(f,p,0);fclose(f);
    WindowSet *w=&p->book.windows;
    Part part={.count=7,.active=4};
    import_windows(p,raw_state(2222),&part);
    assert(!w->count && part.active==4);
    part.count=8;
    import_windows(p,raw_state(2223),&part);
    import_windows(p,raw_state(2224),&part);
    assert(!w->count && part.active==4 && p->cmd.skipped==3);
    import_windows(p,raw_state(2222),&part);
    assert(w->count==4 && !part.active);
    const HitWindow *a=element_window(w,2222,3),*b=element_window(w,2222,8);
    assert(a && a->element==2 && a->pause==3 && a->target==7 && a->sound[0][1]==4);
    assert(b && b->element==8 && b->chip==7 && b->fx.time==5 && b->gx==-16000);
    raw_tech_audio(p,NULL);
    assert(!a->sound[0][1]);
}
int main(void) {
    Actor *p=game.p,*q=p+1;
    Book *b=&p->book;
    WindowSet *w=&b->windows;
    int n=0,profiles=0;
    for(int i=0;i<134;i++) if(windowCRC[i]) {
        p->fighter=i;assert(switch_bank(p,0));
        n+=w->count;profiles++;
    }
    assert(profiles==9 && n==51);
    for(int d=-1;d<=1;d+=2) {
        p->fighter=60;assert(switch_bank(p,0));
        assert(!element_window(w,1002,1) && !element_window(w,1003,4));
        const HitWindow *a=element_window(w,1002,3),*h=element_window(w,1002,4);
        assert(a && a->element==2 && a->damage==50 && h && h->damage==100);
        assert(h->sound[0][1] && h->sound[3][1] && h->release.state);
        q->state=GUARD; element_contact(b,h,q,9,d);
        assert(!w->live[0].dir && !q->tint.fx.time);
        q->state=HURT; element_contact(b,h,q,9,d);
        assert(w->live[0].dir==d && q->tint.fx.time==35);
        for(int t=1;t<=35;t++) {
            impact_tick(p);impact_tick(q);contact_tick(b);
            assert(w->live[0].dir==(t<15?d:0));
        }
        assert(!q->tint.fx.time);
    }
    direct(p);
    puts("51 elements, 9 profiles, guard, both directions, helper lifetime and direct imports OK");
}
