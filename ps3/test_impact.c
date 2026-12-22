// Verify the actual release data, then exercise direct imports without a bank.
#include "fight.c"
#include <assert.h>

static ImpactSprite *unique(ImpactSet *a,int id) {
    ImpactSprite *found=NULL;
    for(int i=0;i<IMPACT_LIVE;i++) {
        ImpactSprite *s=a->live+i;
        if(s->ref && s->id==id) {assert(!found);found=s;}
    }
    return found;
}

static void imported(Actor *p) {
    FILE *f=tmpfile();
    assert(f);
    fputs("[Statedef 22]\n[State 22]\ntype = HitDef\ntrigger1 = 1\n"
          "palfx.time = 7\npalfx.sinadd = 0, 4, -1, 8\nguard.pausetime = 6, 3\n"
          "[Statedef 15]\n[State 15]\ntype=HitDef\ntrigger1=1\nguard.pausetime=0, 5\n"
          "[Statedef 7]\n[State 7]\ntype=HitDef\ntrigger1=1\npalfx.time=5\npalfx.add=1,2,3*time\n",f);
    rewind(f);
    memset(&raw,0,sizeof raw);
    script_file(f,p,0);
    fclose(f);
    raw_impacts(p);
    const ImpactRule *r=impact_rule(&p->book,22);
    assert(r && r->fx.time==7 && r->fx.period==8 && r->fx.wave[2]==-1);
    assert(!r->attached && !r->guard && !r->hit && r->guardPause==6 && r->guardTarget==3);
    assert(impact_rule(&p->book,15)->guardPause==0);
    assert(!impact_rule(&p->book,7) && !impact_rule(&p->book,1000) && p->cmd.skipped);
}

// Test a guard at a constant relative position without the round manager's five-hit guard break.
static void guard_window(int dir,int miss) {
    Actor *p=game.p,*q=p+1;
    p->fighter=11;p->power=9000;
    assert(switch_bank(p,0));
    p->x=640-dir*60;q->x=640+dir*60;
    p->motion.front=q->motion.front=52;
    p->motion.sx=p->motion.sy=q->motion.sx=q->motion.sy=4000;
    q->dir=-dir;q->state=GUARD;q->y=miss?-1500:0;
    q->frames[0]=(Frame){.nh=1,.hurt={{-15,-60,15,0}}};
    assert(start_tech(p,1,dir)==1 && p->power==8500);
    int hits=0;
    for(int t=0;p->book.current && t<250;t++) {
        int recoil=0;
        game.hitstop=p->freeze=q->freeze=0;
        q->x=p->x+120*dir;
        int damage=tech_contact(p,q,&recoil);
        if(damage) {
            assert(!miss && damage==9);
            assert(game.hitstop==3 && p->freeze==2 && !q->freeze);
            assert(!tech_contact(p,q,&recoil)); // Same tick cannot hit twice.
            hits++;
        }
        assert(!q->tint.fx.time && !unique(&p->book.impacts,9028));
        advance_tech(p);impact_tick(p);
    }
    assert(!p->book.current && (miss?!hits:hits>1));
    printf("dir=%d miss=%d blocked=%d\n",dir,miss,hits);
}

int main(void) {
    Actor *p=game.p,*q=p+1;
    Book *b=&p->book;
    for(int i=0;i<139;i++) assert(load_impact(b,i));
    assert(!load_impact(b,-1) && !load_impact(b,139));
    assert(load_impact(b,11));
    const ImpactRule *r=impact_rule(b,1000);
    assert(r && r->launch==80 && r->vy==-4 && r->vx==-4);
    assert(r->id==9028 && r->attached && r->life==35 && r->fx.time==45);
    assert(r->guardPause==5 && r->guardTarget==3);
    for(int d=-1;d<=1;d+=2) {
        q->dir=-d;q->motion.front=52;q->x=800;q->state=GUARD;
        impact_contact(b,r,q,0,d,75);
        ImpactSprite *s=unique(&b->impacts,0);
        assert(s && s->x==800-d*20 && s->y==-100 && s->dir==d);
        assert(!q->tint.fx.time && !unique(&b->impacts,9028));
        q->state=IDLE;
        impact_contact(b,r,q,0,d,75);
        assert(tint_rgb(&q->tint,0x123456)==0x5fddff);
        for(int i=1;i<=45;i++) {
            impact_tick(p);impact_tick(q);
            if(i==3) {
                assert(tint_rgb(&q->tint,0x123456)!=0x5fddff);
                impact_contact(b,r,q,0,d,78);
            }
            s=unique(&b->impacts,9028);
            if(i<35) assert(s && s->age==i);
            else assert(!s);
            assert(q->tint.fx.time);
        }
        for(int j=0;j<3;j++) impact_tick(q);
        assert(!q->tint.fx.time && tint_rgb(&q->tint,0x123456)==0x123456);
    }
    for(int d=-1;d<=1;d+=2) for(int miss=0;miss<2;miss++) guard_window(d,miss);
    for(int i=0;i<2;i++) {
        Actor *a=game.p+i,*v=game.p+1-i;
        a->fighter=55;v->fighter=i?121:111;
        assert(switch_bank(a,0) && switch_bank(v,0));
        a->power=9000;a->state=IDLE;a->y=a->vy=0;
        assert(start_tech(a,7,1)==1);
        Book *book=&a->book;
        Technique *m=tech_current(book);
        assert(m && m->id==1400 && book->impacts.parent==1401);
        v->state=HURT;
        int tested=0;
        for(int j=0;j<m->count;j++) {
            Part *s=m->part+j;
            if(s->kind || s->id!=1401) continue;
            Frame f;
            book->capture=1;
            book->tick=s->start+19;assert(!captured_pose(v,&f));
            book->tick++;assert(captured_pose(v,&f));
            assert(f.nh==(i?2:5) && f.w && f.h);
            book->capture=0;assert(!captured_pose(v,&f));
            book->capture=1;book->tick=s->start+30;assert(!captured_pose(v,&f));
            tested++;
        }
        assert(tested);
        book->current=book->capture=0;
    }
    puts("Target pose 5051 in both player slots, capture gate and exit OK");
    imported(p);
    puts("139 records, both sides, guard, 35-tick Explod, 45-tick PalFX, direct CNS and expiry OK");
}
