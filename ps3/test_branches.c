// Mirror every additional route and each release threshold against real AIR data.
#define main roster_main
#include "test_roster.c"
#undef main
int main(int argc,char **argv) {
    assert(argc==2);
    FILE *file=fopen(argv[1],"r");assert(file);
    Menu menu={.mode=VERSUS,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    decode(q,stdin);q->fighter=100;
    assert(switch_bank(q,0));
    char line[4096];
    int actor=-1,runs=0;
    puts("id\tstate\tdir\trelease\tconnect\tdamage\theal\treversals\tcombo\tfinisher\tcount");
    while(fgets(line,sizeof line,file)) {
        int id,state,key,cost;
        assert(sscanf(line,"%d\t%*[^\t]\t%d\t%d\t%*[^\t]\t%d",&id,&state,&key,&cost)==4);
        assert(id>=actor && id<134);
        while(actor<id) {decode(p,stdin);actor++;}
        p->fighter=id;
        assert(switch_bank(p,0));
        Book *b=&p->book;
        Technique *m=NULL;
        for(int i=0;i<b->count;i++) if(b->list[i].id==state && b->list[i].key==key) m=b->list+i;
        assert(m);
        int prison=(id==68 || id==70 || id==82) && state==1400;
        int split=((prison && id!=68) || (state==1300 && (id==34 || id==45 || id==72 || id==113)))?500:0;
        int cinematic=((id==16 || id==69) && state==3100) || (id==106 && state==3200);
        if(cinematic) split=2000;
        if(prison) {
            int sphere=0;
            for(int j=0;j<m->count;j++) {
                Part *e=&m->part[j];
                if(e->id!=831 || e->kind!=2)continue;
                assert(e->duration==195 && e->near>0 && e->near<195);
                assert(art_tick(e,e->near)==0 && art_tick(e,194)==194%e->near);
                sphere++;
            }
            assert(sphere==1);
        }
        int variants=0,at[4]={0},buttons=0,reverse=-1,healing=0;
        for(int j=0;j<m->count;j++) {
            Part *e=m->part+j;
            if(e->kind!=EVENT_TRACK) continue;
            if(e->near==HEAL_OP) healing=1;
            if(e->near==OVERRIDE_OP) reverse=e->start;
            if(e->near==REVERSE_OP) {
                reverse=e->start;
                ArtFrame f;
                while(reverse<e->start+e->duration && tech_frame(b,m->part,reverse,&f,NULL) && !f.n) reverse++;
                assert(reverse<e->start+e->duration);
            }
            if(e->near==CHARGE_OP) {
                assert(variants<4);at[variants++]=e->x;
                buttons=e->y==0?OK:e->y==1?RANDOM:HELP;
            }
        }
        for(int d=-1;d<=1;d+=2) for(int v=0;v<(variants?variants:1);v++) {
            int peak=0,hits=0,hp=0,retaliated=0,combo=0,finish=0,count=0;
            for(int gap=110;gap<=950;gap+=40) {
                reset(d,gap);game.life=1000;
                p->hp=healing?100:1000;
                b->current=b->pauseLeft=0;
                assert(start_tech(p,key,d)==1 && p->power==9000-cost+split);
                int start=p->hp,sent=0,screenTicks=0,climbed=0;
                for(int t=0;t<1250;t++) {
                    int held=buttons && b->current && b->tick+1<at[v]?buttons:0;
                    int strikeNow=!sent && reverse>=0 && gap!=950 && !b->pauseLeft && b->current && b->tick>=reverse+1;
                    sent|=strikeNow;
                    update(&menu,(int[]){0,strikeNow?OK:0},(int[]){held,strikeNow?OK:0});
                    screenTicks+=capture_scene(b);
                    climbed|=p->y<0;
                    if(p->combo>combo) combo=p->combo;
                    if(b->current && (state==1215 || (id==8 && state==1300))) {
                        int age,idx=body_age(m,b->tick,&age);
                        if(m->part[idx].id==(state==1215?1202:1303)) finish=1;
                    }
                }
                assert(!b->current && !b->capture && !q->freeze && q->state!=HURT && !p->y && !q->y);
                assert(p->hp<=game.life);
                int damage=10000-q->hp;
                if(cinematic) {
                    assert(damage==(screenTicks?(id==106?400:350):0));
                    assert(!screenTicks || screenTicks==(id==106?380:400));
                    assert(!capture_scene(b));
                }
                if(state==18100)assert(climbed);
                if(split)assert(p->power==9000-cost+(damage?0:split));
                if(prison) {
                    assert(!damage || damage==145);
                    assert(q->power==(damage?7955:9000));
                    assert(p->power==9000-cost+(damage?0:split));
                }
                if(reverse>=0 && gap==950) assert(!damage && !b->reversed);
                if(damage>peak) peak=damage;
                if(p->hp-start>hp) hp=p->hp-start;
                hits+=damage>0;retaliated+=!!b->reversed;count++;runs++;
            }
            if(cinematic) {
                reset(d,150);game.life=1000;
                update(&menu,(int[]){0,0},(int[]){0,BACK});
                assert(q->state==GUARD && start_tech(p,key,d)==1);
                for(int t=0;t<550;t++) {
                    update(&menu,(int[]){0,0},(int[]){0,BACK});
                    assert(!capture_scene(b) && !b->capture && q->hp==10000);
                }
                assert(!b->current && p->power==9000-cost+split);
            }
            if(prison) {
                // Guard, interrupted hold, lethal damage disabled until
                // the finisher and clamping the target's meter at zero.
                for(int mode=0;mode<3;mode++) {
                    reset(d,150);game.life=1000;q->hp=20;q->power=50;
                    if(!mode) {
                        update(&menu,(int[]){0,0},(int[]){0,BACK});
                        assert(q->state==GUARD);
                    }
                    assert(start_tech(p,key,d)==1);
                    int caught=0,stopped=0;
                    for(int t=0;t<450;t++) {
                        update(&menu,(int[]){0,0},(int[]){0,mode==0?BACK:0});
                        caught|=b->capture;
                        if(mode==1 && q->power<50 && !stopped) {
                            action(p,HURT);p->stun=8;stopped=q->hp;
                        }
                        if(mode==2 && q->hp==1)stopped=1;
                        if(game.over)break;
                    }
                    if(!mode)fprintf(stderr,"guard %d %d %d %d %d %d\n",id,d,caught,q->hp,q->power,p->power);
                    if(!mode)assert(!caught && q->hp==20 && q->power==50 && p->power==9000-cost+split);
                    if(mode==1)assert(caught && stopped && q->hp==stopped && !b->capture && q->power==39);
                    if(mode==2)assert(caught && stopped && !q->hp && !q->power);
                }
            }
            fprintf(stderr,"profile %d state %d dir %d peak %d hits %d heal %d\n",id,state,d,peak,hits,hp);
            assert(healing ? hp>0 && !hits : hits>0);
            if(reverse>=0) assert(retaliated>0 && retaliated<count);
            if(id==8 && state==1300) assert(finish && peak==214);
            if(id==55 && state==1215) assert(finish && peak==160);
            if(id==55 && state==1100) assert(peak==20);
            if(id==19 && state==1200) assert(peak==231);
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                   id,state,d,at[v],hits,peak,hp,retaliated,combo,finish,count);
        }
    }
    fprintf(stderr,"%d trials\n",runs);
    assert(runs>0);fclose(file);
}
