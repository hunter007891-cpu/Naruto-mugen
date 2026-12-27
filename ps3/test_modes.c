// Drive the same installed state banks through input, lifetime and teardown.
#define main roster_main
#include "test_roster.c"
#undef main
static Menu menu={.mode=TRAINING,.screen=FIGHT};
static Actor *a=game.p,*q=game.p+1;
static void step(int edge,int held) {
    update(&menu,(int[]){edge,0},(int[]){held,0});
}
static int root(void) {
    Technique *m=tech_current(&a->book);
    return m?m->id:0;
}
static int helper(void) {
    Book *b=&a->book;
    struct FreeShot *f=live_mount(b);
    return f?b->list[f->move-1].part[f->part].id:0;
}
static void setup(int side,int gap,int cost,int button) {
    Book *b=&a->book;
    reset(side,gap);
    b->mist=(Mist){0};b->current=b->tick=b->pauseLeft=b->mountButton=0;
    memset(b->input,0,sizeof b->input);
    game.endTick=0;game.time=0;
    a->power=cost;
    step(0,DOWN);step(button,DOWN|button);
    assert(!a->power);
}
static void fog(int side,int back,int air) {
    Book *b=&a->book;
    setup(side,400,2500,RANDOM);
    assert(root()==3100);
    for(int t=1;t<=130;t++) {
        step(0,0);
        assert((!!b->mist.owner)==(t>=30));
        assert(mist_active(b)==(t>=130));
    }
    assert(!root() && b->mist.age==100);
    Mist v=b->mist;
    Part *fog=b->list[v.owner-1].part+v.part;
    assert(fog->id==991 && fog->duration==240 && fog->count==30);
    for(v.age=0;v.age<v.end;v.age++) {
        int local=v.age<250?v.age:v.age-250;
        int frame=local/8;
        if(frame>=30) frame=8+(frame-8)%22;
        ArtFrame f;
        assert(tech_frame(b,fog,mist_art_tick(&v,fog),&f,NULL));
        assert(f.element==frame);
    }
    a->power=3000;
    assert(start_tech(a,8,side)==-1 && a->power==3000);
    int d=side*(back?-1:1)>0?RIGHT:LEFT;
    if(air) {step(UP,UP);step(0,0);}
    step(d,d);step(0,0);step(d,d);
    assert(root()==(back?2070:2060));
    int start=a->x;
    for(int t=1;t<=17;t++)step(0,0);
    assert(!root() && (a->x-start)*side*(back?-1:1)>0);
    for(int t=0;t<110;t++)step(0,0);
    b->mist.evade=1;
    assert(override_contact(q,a,1) && root()==3005);
    while(root()) step(0,0);
    for(int t=0;t<1200 && b->mist.age<1249;t++)step(0,0);
    assert(mist_active(b) && b->mist.age==1249);
    step(0,0);
    assert(!b->mist.owner && !b->mist.evade);
    assert(start_tech(a,8,a->dir)==1);
    for(int t=0;t<40;t++)step(0,0);
    assert(b->mist.owner);
    round_end();
    assert(!b->mist.owner);
    printf("mist\t%d\t%d\t%d\t1150\n",side,back,air);
}
static void mount(int side,int button) {
    Book *b=&a->book;
    setup(side,button==2?820:560,2000,OK);
    assert(root()==3000);
    for(int t=1;t<=95;t++) {
        step(0,0);
        assert(helper()==(t<35?0:t<95?3400:3401));
    }
    struct FreeShot *f=live_mount(b);
    assert(f && f->hp==400 && f->life==1000);
    assert(start_tech(a,7,side)==-1);
    if(button<0) {
        int hits=0;
        for(int t=0;t<1400 && helper();t++) {
            step(0,0);
            if(helper()==3432 || helper()==3430 || helper()==3433)hits++;
        }
        assert(!helper() && hits);
        printf("auto\t%d\t%d\t%d\t%d\n",side,button,hits,10000-q->hp);
        return;
    }
    step(UP,UP);step(0,0);step(0,R3);
    assert(root()==3001 && a->y==-528);
    int key=(int[]){OK,RANDOM,HELP}[button];
    step(key,key);
    assert(root()==3005+button && helper()==((int[]){3430,3432,3433}[button]));
    int water=0;
    for(int t=0;t<70;t++) {
        step(0,0);
        for(int j=0;j<LIVE_PARTS;j++) {
            struct FreeShot *h=b->freeShot+j;
            if(h->move && b->list[h->move-1].part[h->part].id==3437) water++;
        }
    }
    assert(root()==3001 && (!!water)==(button==2));
    int dealt=10000-q->hp;
    assert(dealt==(button==0?40:50));
    step(0,R3|DOWN);
    assert(!root());
    for(int t=0;t<100;t++)step(0,0);
    assert(!a->y);
    printf("ride\t%d\t%d\t%d\t%d\n",side,button,water,dealt);
    round_end();assert(!helper());
}
static void mounted_special(int side,int which,int low) {
    setup(side,which==0?880:560,2000,OK);
    Book *b=&a->book;
    b->seed=120;
    for(int t=0;t<95;t++) step(0,0);
    step(UP,UP);step(0,0);step(0,R3);
    assert(root()==3001);
    for(int t=0;t<12;t++) step(0,0);
    if(which<0) {
        int held=low?R3:FAST_LEFT;
        a->power=low?500:2935;
        step(0,held);
        assert(root()==504);
        for(int t=0;t<10;t++)step(0,held);
        if(low) {
            assert(a->power==600);
            step(0,0);
        }
        assert(root()==3001 && a->power==(low?610:3000));
        printf("charge\t%d\t%d\n",side,a->power);
        return;
    }
    int f=side>0?RIGHT:LEFT,key=(int[]){OK,RANDOM,HELP}[which];
    int cost=which==2?3000:2000;
    a->power=cost-low;
    step(DOWN,DOWN);step(f,DOWN|f);step(0,f);step(key,f|key);
    assert(root()==(low?3005:3008)+which && a->power==(low?cost-1:0));
    if(low) return;
    int drops=0,fall=0,smoke=0,orb=0,landed=0;
    for(int t=0;t<350;t++) {
        step(0,0);
        if(root()==3010 && b->tick>=105) orb++;
        for(int k=0;k<LIVE_PARTS;k++) {
            struct FreeShot *g=b->freeShot+k;
            if(!g->move) continue;
            Part *s=&b->list[g->move-1].part[g->part];
            if((s->id==431 || s->id==432)) {
                if(!g->age)drops++;
                if(g->y<0) fall++;
                else landed++;
            }
            if(s->id==3160 && !g->age)smoke++;
        }
    }
    printf("special\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",side,which,root(),a->y,10000-q->hp,drops,fall,landed,smoke,orb);
    assert(q->hp==10000-((int[]){280,128,130})[which]);
    assert(root()==(which==2?0:3001) && a->y==(which==2?0:-528));
    if(which==0)assert(smoke==14);
    if(which==1)assert(drops==12 && fall && landed);
    if(which==2)assert(orb);
    round_end();assert(!helper());
}
int main(void) {
    game.life=10000;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    FILE *f=fopen("controllers.bin","rb");assert(f);
    for(int id=0;id<134;id++) {
        decode(a,stdin);
        if(id!=47 && id!=82)continue;
        a->fighter=id;assert(switch_bank(a,0));
        assert(!fseek(f,id*sizeof a->rules,SEEK_SET) && fread(a->rules,1,sizeof a->rules,f)==sizeof a->rules);
        unsigned seed=a->book.seed;
        if(id==47)for(int d=-1;d<=1;d+=2)
            for(int special=-1;special<=2;special++)for(int low=0;low<=1;low++)
                mounted_special(d,special,low);
        a->book.seed=seed;
        for(int d=-1;d<=1;d+=2) for(int j=0;j<4;j++)
            if(id==47)mount(d,j-1);else fog(d,j&1,j/2);
    }
    fclose(f);
}
