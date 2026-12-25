#define main roster_main
#include "test_roster.c"
#undef main
static int active(Book *b,int kind) {
    int n=0;
    for(int i=0;i<LIVE_PARTS;i++) {
        struct FreeShot *f=b->freeShot+i;
        if(f->move && b->list[f->move-1].part[f->part].kind==kind) n++;
    }
    return n;
}
static void step(void) {
    static Menu m={.mode=VERSUS,.screen=FIGHT};
    update(&m,(int[]){0,0},(int[]){0,0});
}
int main(void) {
    Actor *p=game.p,*q=p+1;
    Book *b=&p->book;
    decode(q,stdin);decode(p,stdin);
    assert(switch_bank(p,0));
    assert(p->poses.count[DASH_FX]==5 && p->poses.count[AIR_RUN]==2);
    for(int d=-1;d<=1;d+=2) {
        for(int evade=0;evade<3;evade++) {
            reset(d,600);b->current=0;
            assert(start_tech(p,6,d)==1);
            int first=0;
            for(int t=0;t<120;t++) {
                if(b->tick==30 && evade==1) q->x+=d*240;
                if(evade==2) {q->subY=-500000;q->y=-500;q->vy=0;}
                step();
                if(q->hp<10000 && !first) {
                    first=b->tick;
                    assert(q->vy==-40000);
                }
            }
            printf("1501 side %d evade %d hit %d damage %d\n",d,evade,first,10000-q->hp);
            assert(10000-q->hp==(evade?0:80));
        }
        reset(d,500);b->current=0;
        assert(start_tech(p,4,d)==1);
        for(int t=0;t<35;t++) {assert(!active(b,ENTRY));step();}
        assert(active(b,ENTRY)==3);
        for(int t=0;t<240;t++) step();
        printf("1100 side %d damage %d\n",d,10000-q->hp);
        assert(q->hp<10000 && !b->current);
        p->power=499;
        assert(start_tech(p,4,d)<0 && p->power==499);
        helper_override(p,(Rect){-2500,-2500,2500,2500},10,3);
        assert(active(b,SMOKE)>0);
        for(int t=0;t<18;t++) step();
        assert(!active(b,SMOKE));
        reset(d,550);b->current=0;
        assert(start_tech(p,4,d)==1);
        for(int t=0;t<60;t++) step();
        assert(!b->current && active(b,TEMPLATE)==3);
        p->power=500;
        assert(start_tech(p,4,d)==1 && tech_current(b)->id==1150 && !p->power);
        for(int t=0;t<8;t++) {assert(!active(b,SHURIKEN));step();}
        assert(active(b,SHURIKEN)==3 && !active(b,TEMPLATE));
        for(int t=0;t<100;t++) step();
        printf("1150 side %d damage %d remaining %d\n",d,10000-q->hp,active(b,SHURIKEN));
        assert(q->hp<10000 && !active(b,SHURIKEN) && !active(b,RICOCHET));
        reset(d,420);
        assert(start_tech(p,9,d)==1);
        int count=0,hidden=0;
        for(int t=0;t<380;t++) {
            step();
            if(tech_current(b)) hidden+=wave_hidden(tech_current(b),b->tick);
            for(int j=0;j<LIVE_PARTS;j++) {
                struct FreeShot *f=b->freeShot+j;
                if(f->move && !f->age && b->list[f->move-1].part[f->part].kind==WAVE) count++;
            }
        }
        printf("3200 side %d spawns %d damage %d hidden %d\n",d,count,10000-q->hp,hidden);
        assert(count==108 && hidden==270 && q->hp<10000 && !b->current && !active(b,WAVE));
        for(int gap=180;gap<620;gap+=400) {
            reset(d,gap);
            assert(start_tech(p,8,d)==1);
            int follow=0,mask=0;
            for(int t=0;t<450;t++) {
                step();
                if(b->current && b->tick>57) follow=1;
                if(b->helperHit>=3111 && b->helperHit<=3113) mask|=1<<(b->helperHit-3111);
                if(b->contactState==3104) mask|=8;
            }
            printf("3100 side %d gap %d follow %d damage %d\n",d,gap,follow,10000-q->hp);
            assert(follow==(gap==180));
            assert(mask==(gap==180?15:0) && 10000-q->hp==(gap==180?300:0));
        }
    }
    int profiles=0;
    for(int id=0;id<134;id++) {
        if(id) decode(p,stdin);
        p->fighter=id;
        assert(switch_bank(p,0));
        for(int i=0;i<b->count;i++) {
            Technique *m=b->list+i;
            int entry=template_index(m,15002);
            if(entry<0) continue;
            for(int alt=0;alt<b->count;alt++) if(b->list[alt].key==m->key+24) {
                for(int d=-1;d<=1;d+=2) {
                    reset(d,550);b->current=b->pauseLeft=0;
                    assert(start_tech(p,m->key,d)==1);
                    for(int t=0;t<65;t++) step();
                    int live=active(b,TEMPLATE)+active(b,ASSIST);
                    int power=p->power;
                    assert(live && start_tech(p,m->key,d)==1 && b->current==alt+1);
                    for(int t=0;t<8;t++) step();
                    assert(p->power==power-b->list[alt].cost && active(b,SHURIKEN)==live);
                    printf("henge profile %d side %d count %d cost %d\n",id,d,live,power-p->power);
                    for(int t=0;t<100;t++) step();
                    assert(!active(b,SHURIKEN) && !active(b,RICOCHET));
                }
            }
            profiles++;
            int count=0,at=m->part[entry].start;
            for(int k=0;k<m->count;k++) if(m->part[k].kind==ENTRY) {
                count++;
                if(m->part[k].start>at) at=m->part[k].start;
            }
            for(int gap=300;gap<=500;gap+=200) {
                int hits=0;
                for(int d=-1;d<=1;d+=2) {
                    reset(d,gap);
                    b->current=b->pauseLeft=0;b->seed=id+1;
                    assert(start_tech(p,m->key,d)==1);
                    for(int t=0;t<at;t++) step();
                    assert(active(b,ENTRY)==count);
                    for(int t=0;t<300;t++) step();
                    hits+=q->hp<10000;
                }
                printf("profile %d state %d clones %d gap %d damage sides %d/2\n",id,m->id,count,gap,hits);
            }
        }
    }
    assert(profiles>=9);
}
