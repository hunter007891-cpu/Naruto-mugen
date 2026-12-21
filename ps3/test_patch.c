// Run the actual records from gains393.tsv through both player update loops.
#define main roster_main
#include "test_roster.c"
#undef main
int main(int argc,char **argv) {
    assert(argc==2);
    FILE *gains=fopen(argv[1],"r");assert(gains);
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *p=game.p,*q=p+1;
    decode(q,stdin);q->fighter=100;
    assert(switch_bank(q,0));
    int actor=-1,n=0;
    char line[4096];
    puts("id\tstate\tside\tcontacts\tpeakDamage\tmaxHold\tbinds\tcost");
    while(fgets(line,sizeof line,gains)) {
        int id,state,key,cost;
        assert(sscanf(line,"%d\t%*[^\t]\t%d\t%d\t%*[^\t]\t%d",&id,&state,&key,&cost)==4);
        assert(id>=actor && id<134);
        while(actor<id) { decode(p,stdin);actor++; }
        p->fighter=id;
        assert(switch_bank(p,0));
        for(int d=-1;d<=1;d+=2) {
            int maxDmg=0,maxHold=0,contacts=0,maxBinds=0;
            for(int gap=110;gap<=950;gap+=40) {
                reset(d,gap);
                Book *b=&p->book;
                b->current=b->pauseLeft=0;
                assert(start_tech(p,key,d)==1 && tech_current(b)->id==state && p->power==9000-cost);
                int binds=0,hold=0,last=-1;
                for(int t=0;t<1250;t++) {
                    update(&m,(int[]){0,0},(int[]){0,0});
                    if(q->state==HURT) hold++;
                    if(b->capture && q->y<0 && abs(q->x-p->x)!=last) {
                        last=abs(q->x-p->x);binds++;
                    }
                }
                assert(!b->current && !b->capture && !q->freeze && q->state!=HURT);
                int damage=10000-q->hp;
                if(damage>maxDmg) maxDmg=damage;
                if(hold>maxHold) maxHold=hold;
                if(binds>maxBinds) maxBinds=binds;
                contacts+=!!(damage || hold);
            }
            assert(contacts>0);
            if(id==1 && state==17400) assert(maxDmg==170 && maxBinds==4 && contacts<22);
            if(id==11 && state==1500) assert(!maxDmg && maxHold==115);
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,state,d,contacts,maxDmg,maxHold,maxBinds,cost);
        }
        n++;
    }
    assert(n);fclose(gains);
}
