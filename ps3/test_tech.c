#include "fight.c"
#include <assert.h>
// Read the actual release, including every offset and every frame end.
static int input_key(Actor *p,int id,int key) {
    assert(bind_pc_inputs(p,id));
    game.hitstop=p->freeze=0; // independent trial, no prior opponent pause
    Book *b=&p->book;
    b->previous=0;
    memset(b->input,0,sizeof b->input);
    int button=(int[]){OK,RANDOM,HELP}[(key-1)%3];
    int turn=key<=3?RIGHT:LEFT;
    if(key<=6) {
        cmd_sample(p,DOWN,1);
        assert(!player_motion(p,0,DOWN,1));
        if(p->cmd.commands[key-1].text[0]=='~') {
            cmd_sample(p,DOWN|turn,1);
            assert(!player_motion(p,0,DOWN|turn,1));
        }
    } else turn=DOWN;
    cmd_sample(p,turn|button,1);
    return player_motion(p,button,turn|button,1);
}
int main(int argc,char **argv) {
    assert(argc==2);
    FILE *f=fopen(argv[1],"rb");assert(f);
    Actor *p=game.p,*q=p+1;
    int count=0,loaded=0,frames=0,contacts=0;
    for(int i=0;i<134;i++) {
        Book *b=&p->book;
        memset(b,0,offsetof(Book,bytes));
        if(!load_book(b,f,i)) {fprintf(stderr,"load failure %d\n",i);return 1;}
        if(b->count) loaded++;
        for(int j=0;j<b->count;j++) {
            Technique *m=b->list+j;
            if(m->key>9) continue;
            count++;
            for(int k=0;k<m->count;k++) {
                Part *s=m->part+k;
                ArtFrame a;int boxes[4*TECH_CLSN];
                assert(tech_frame(b,s,100000,&a,boxes));frames+=s->count;
            }
            // Isolate each route. A launcher may finish before its landing.
            p->y=p->vy=p->subY=0;
            memset(b->freeShot,0,sizeof b->freeShot);
            p->power=m->cost-1;
            assert(start_tech(p,m->key,1)==-1);
            p->power=m->cost;
            // Some moves reserve a portion of the entry cost for confirmed contact.
            int deferred=0;
            for(int k=0;k<m->count;k++) {
                Part *e=m->part+k;
                if(e->kind==EVENT_TRACK && (e->near==DEFER_COST_OP || e->near==ENTRY_POWER_OP)) deferred+=e->x;
            }
            // A larger CNS debit than the activation threshold saturates at zero.
            assert(deferred>=-9000 && deferred<=m->cost);
            if(deferred<0) deferred=0;
            int actual=input_key(p,i,m->key);
            if(actual!=m->key) fprintf(stderr,"input %d state %d key %d actual %d freeze %d hitstop %d used %d\n",i,m->id,m->key,actual,p->freeze,game.hitstop,p->cmd.used);
            assert(actual==m->key);
            assert(start_tech(p,actual,1)==1 && p->power==deferred);
            assert(tech_current(b)==m);
            p->x=400;q->x=640;p->motion.front=q->motion.front=52;
            p->motion.sx=p->motion.sy=q->motion.sx=q->motion.sy=4000;
            q->frames[0]=(Frame){.nh=1,.hurt={{-15,-60,15,0}}};
            int landed=0;
            for(int t=0;t<1500 && b->current;t++) {
                int recoil=0;
                if(tech_contact(p,q,&recoil)>0) landed++;
                advance_tech(p);
            }
            assert(!b->current);
            contacts+=!!landed;
            if(i==18 && m->id==3200) {
                assert(!landed);
                p->power=m->cost;
                assert(start_tech(p,9,1)==1);
                q->x=1400;
                while(b->current) {
                    int recoil=0;
                    if(tech_contact(p,q,&recoil)>0) {assert(b->tick>=40);landed++;}
                    advance_tech(p);
                }
                assert(landed>0 && landed<=22);
            }
            if(i==0 && m->id==1000) assert(landed);
            if((i==0 && m->id==1000) || (i==18 && m->id==3200))
                printf("actor %d state %d cost %d ticks %d hits %d\n",i,m->id,m->cost,m->duration,landed);
        }
    }
    fclose(f);
    for(int dir=-1;dir<=1;dir+=2) {
        Book *b=&p->book;
        int forward=dir>0?RIGHT:LEFT,back=dir>0?LEFT:RIGHT;
        for(int j=0;j<3;j++) {
            int keys[]={RANDOM|OK,RANDOM|HELP,OK|HELP};
            recipe(b,0,back,dir);recipe(b,0,back|DOWN,dir);recipe(b,0,DOWN,dir);
            recipe(b,0,forward|DOWN,dir);
            assert(recipe(b,keys[j],forward,dir)==7+j);
            assert(!recipe(b,0,forward|keys[j],dir));
        }
        recipe(b,0,DOWN,dir);
        for(int t=0;t<20;t++) recipe(b,0,0,dir);
        assert(!recipe(b,OK|RANDOM,forward,dir));
    }
    printf("%d actors %d paths %d frames %d connect at 240 units, chord tests OK\n",loaded,count,frames,contacts);
}
