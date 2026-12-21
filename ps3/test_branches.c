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
                assert(start_tech(p,key,d)==1 && p->power==9000-cost);
                int start=p->hp,sent=0;
                for(int t=0;t<1250;t++) {
                    int held=buttons && b->current && b->tick+1<at[v]?buttons:0;
                    int strikeNow=!sent && reverse>=0 && gap!=950 && !b->pauseLeft && b->current && b->tick>=reverse+1;
                    sent|=strikeNow;
                    update(&menu,(int[]){0,strikeNow?OK:0},(int[]){held,strikeNow?OK:0});
                    if(p->combo>combo) combo=p->combo;
                    if(b->current && (state==1215 || (id==8 && state==1300))) {
                        int age,idx=body_age(m,b->tick,&age);
                        if(m->part[idx].id==(state==1215?1202:1303)) finish=1;
                    }
                }
                assert(!b->current && !b->capture && !q->freeze && q->state!=HURT && !p->y && !q->y);
                assert(p->hp<=game.life);
                int damage=10000-q->hp;
                if(reverse>=0 && gap==950) assert(!damage && !b->reversed);
                if(damage>peak) peak=damage;
                if(p->hp-start>hp) hp=p->hp-start;
                hits+=damage>0;retaliated+=!!b->reversed;count++;runs++;
            }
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
