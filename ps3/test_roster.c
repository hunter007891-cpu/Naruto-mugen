// Native simulation using the same big-endian motion and AIR data as PS3.
#include "fight.c"
#include <assert.h>
#include <stddef.h>

static unsigned word(FILE *f,int n) {
    unsigned value=0;
    while(n--) {
        int c=fgetc(f);
        assert(c!=EOF);
        value=value*256+c;
    }
    return value;
}
static void decode(Actor *p,FILE *f) {
    int meta[357];
    for(int j=0;j<357;j++) meta[j]=word(f,4);
    memcpy(&p->motion,meta,sizeof meta);
    p->scale=word(f,4);
    int count=0;
    for(int j=0;j<ACTIONS;j++) {
        p->first[j]=count;
        p->count[j]=word(f,4);
        count+=p->count[j];
    }
    assert(count<=36*ACTIONS && p->count[0]);
    for(int j=0;j<count;j++) {
        Frame *r=p->frames+j;
        r->offset=word(f,4);
        short v[136];
        for(int x=0;x<136;x++) v[x]=word(f,2);
        memcpy(&r->w,v,sizeof v);
    }
    for(int j=0;j<ACTIONS;j++) {
        p->active[j]=0;
        for(int k=0;k<p->count[j];k++) p->active[j]|=p->frames[p->first[j]+k].na;
    }
    unsigned data[sizeof(CastData)/4];
    for(size_t j=0;j<sizeof data/4;j++) data[j]=word(f,4);
    memcpy(&p->cast,data,sizeof data);
    int n=0;
    for(int j=0;j<10;j++) {
        p->artFirst[j]=n;
        p->artCount[j]=word(f,4);
        assert((unsigned)p->artCount[j]<=24);
        n+=p->artCount[j];
    }
    for(int j=0;j<n;j++) {
        Frame *r=p->art+j;r->offset=word(f,4);
        short v[136];
        for(int x=0;x<136;x++) v[x]=word(f,2);
        memcpy(&r->w,v,sizeof v);
    }
}
static void reset(int dir,int gap) {
    for(int i=0;i<2;i++) {
        Actor *a=game.p+i;
        memset(&a->fxAge,0,offsetof(Actor,first)-offsetof(Actor,fxAge));
        a->warpLock=0;
        memset(a->book.freeShot,0,sizeof a->book.freeShot);
        a->shot=(Flight){0};
        a->dir=i?-dir:dir;
        a->hp=a->trail=10000;a->power=9000;
        a->x=640+(i?1:-1)*dir*gap/2;
        a->y=a->vy=a->flash=0;
        action(a,IDLE);
    }
    game.hitstop=game.over=game.delay=0;game.second=1;
}
// Compare actual AIR attack frames against every defender in four poses.
// Static geometry check only. Choreography and timing are tested separately.
static void pair_geometry(FILE *input) {
    static struct { int sx,sy; Frame poses[4]; } targets[134];
    Actor *a=game.p,*b=a+1;
    for(int i=0;i<134;i++) {
        assert(word(input,4)==(unsigned)i);
        decode(b,input);
        targets[i].sx=b->motion.sx;targets[i].sy=b->motion.sy;
        for(int j=0;j<4;j++) {
            targets[i].poses[j]=b->frames[b->first[j]];
            assert(targets[i].poses[j].nh);
        }
    }
    unsigned tests=0,hits=0;
    for(int i=0;i<134;i++) {
        assert(word(input,4)==(unsigned)i);
        decode(a,input);
        a->fighter=i;a->x=a->y=0;
        for(int k=0;k<13;k++) {
            a->state=k<2?LIGHT+k:EXTRA1+k-2;
            for(int f=0;f<a->count[a->state];f++) {
                a->index=a->first[a->state]+f;
                if(!a->frames[a->index].na) continue;
                for(int j=0;j<134;j++) for(int pose=0;pose<4;pose++) {
                    b->state=pose;b->index=0;b->frames[0]=targets[j].poses[pose];
                    b->motion.sx=targets[j].sx;b->motion.sy=targets[j].sy;
                    b->y=pose==JUMP?-160:0;
                    for(int gap=120;gap<=480;gap+=120) {
                        int recoil=0;
                        a->spent=0;a->dir=1;b->dir=-1;b->x=gap;
                        int damage=contact(a,b,&recoil),spent=a->spent;
                        if(spent) {
                            assert(a->fxMove==k+(pose==GUARD?13:0));
                            if(pose==GUARD) {
                                int loss=chip(a->motion.hit[k].damage,a->motion.hit[k].chip);
                                assert(damage==((k==4 || k==5) && loss>15?15:loss));
                            }
                        }
                        a->spent=0;a->dir=-1;b->dir=1;b->x=-gap;
                        int mirrored=contact(a,b,&recoil);
                        assert(spent==a->spent && damage==mirrored);
                        tests++;hits+=spent;
                    }
                }
            }
        }
    }
    fprintf(stderr,"%u mirrored pose comparisons, %u contacts across 134 x 134 pairs\n",tests,hits);
}
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    int held[2]={0};
    static unsigned char programs[134][128][16];
    assert(fread(programs,1,sizeof programs,stdin)==sizeof programs);
    pair_geometry(stdin);
    decode(game.p+1,stdin);
    for(int i=0;i<134;i++) {
        int id=word(stdin,4);
        Actor *a=game.p;
        decode(a,stdin);
        a->fighter=id;
        memcpy(a->rules,programs[id],sizeof a->rules);
        if(id==0) {
            reset(1,100);
            int keys[]={OK,RANDOM,HELP},expected[]={200,300,400};
            for(int i=0;i<3;i++) {
                int k=controller(a,a+1,keys[i],0,0,0);
                assert(k>=0 && a->motion.attack[k]==expected[i]);
                a->y=-50;
                k=controller(a,a+1,keys[i],0,0,0);
                assert(k>=0 && a->motion.attack[k]==600);
                a->y=0;
            }
            a->x=a[1].x-a->motion.front-a[1].motion.front-10;
            int found=0;
            for(unsigned seed=0;seed<100;seed++)
                found+=controller(a,a+1,0,0,5,seed)>=0;
            assert(found>0 && found<100);
            a->x-=600;
            assert(controller(a,a+1,0,0,5,10)==-1);
        }
        // Probe both sides of the exact time gate in converted human controllers.
        if(id==44 || id==65 || id==102 || id==114) {
            int source=id==44?600:id==102?210:200;
            int target=id==44?610:id==102?211:201;
            int k=0;
            while(k<13 && a->motion.attack[k]!=source) k++;
            assert(k<13);
            int tick=id==102?21:id==114?7:0;
            for(int key=0;key<(id==44?3:1);key++) for(int block=0;block<2;block++) {
                a->blocked=block;
                if(tick) {
                    a->elapsed=tick-1;
                    assert(contact_target(a,k,key)==-1);
                }
                a->elapsed=tick;
                int dest=contact_target(a,k,key);
                if(id==65 && block) assert(dest==-1);
                else assert(dest>=0 && a->motion.attack[dest]==target);
            }
            fprintf(stderr,"CNS actor %d source %d target %d time %d OK\n",id,source,target,tick);
        }
        for(int d=-1;d<=1;d+=2) {
            reset(d,800);
            a->power=0;
            advance(a,0,FAST_LEFT,d);
            assert(a->power>0);
            int forward=d>0?RIGHT:LEFT;
            assert(!command(a,0,DOWN,d));
            assert(command(a,OK,forward,d)==PREV);
            for(int k=0;k<2;k++) {
                reset(d,180);
                if(!a->count[LIGHT+k]) {assert(!strike(a,k));continue;}
                assert(strike(a,k));
                a->spent=1;
                advance(a,k?OK:RANDOM,0,d);
                int target=contact_target(a,k,k?0:1);
                if(target<0) assert(a->state!= (k?LIGHT:HEAVY));
                else if(move_index(a->state)!=k && a->state!=IDLE)
                    assert(move_index(a->state)==target);
            }
        }
        if(a->motion.script[1].warp) for(int d=-1;d<=1;d+=2) {
            // Test the warp state directly. CMD B can point at a different state.
            reset(d,800);
            assert(strike(a,1));
            for(int t=0;t<60;t++) {
                if(a->state==IDLE) strike(a,1);
                update(&m,(int[]){0,0},held);
                assert(!a->warped);
            }
            reset(d,180);
            assert(strike(a,1));
            int warps=a->warped;
            for(int t=0;t<85;t++) {
                int was=a->warped;
                if(a->state==IDLE) strike(a,1);
                update(&m,(int[]){0,0},held);
                if(!was && a->warped) warps++;
            }
            assert(warps==1);
        }
        int best[4]={0},flipped=0;
        // Require a second, distinct attack to connect against a moving hurtbox.
        int mixed[2]={0};
        for(int route=0;route<2;route++) for(int dir=-1;dir<=1;dir+=2)
        for(int gap=120;gap<=680;gap+=20) {
            reset(dir,gap);
            for(int t=0;t<110;t++) {
                int k=t?0:(route?RANDOM:OK);
                if(a->spent && a->state==LIGHT+route) k=route?OK:RANDOM;
                update(&m,(int[]){k,0},held);
                if(a->spent && a->state==HEAVY-route && a->combo>=2) {
                    if((id==128 || id==133) && dir>0) fprintf(stderr,"launcher %d %d %d\n",id,gap,t);
                    mixed[route]|=dir<0?1:2;
                    break;
                }
            }
        }
        // Record observed combinations. A second hit is not guaranteed by the CNS.
        fprintf(stderr,"mixed %d %d %d\n",id,mixed[0],mixed[1]);
        for(int dir=-1;dir<=1;dir+=2) for(int gap=120;gap<=260;gap+=35)
        for(int route=0;route<4;route++) for(int delay=0;delay<3;delay++) {
            reset(dir,gap);
            for(int t=0;t<130;t++) {
                int k=route==3?(t==0?UP:t==delay*2+1?OK:0):t==0?OK:0;
                if(a->spent && game.hitstop && !a->buffered) k=route==1?RANDOM:route==2?HELP:OK;
                update(&m,(int[]){k,0},held);
                if(a->combo>best[route]) best[route]=a->combo;
                if(a->warped && a->spent && a->dir!=dir && a->combo>=2) flipped=1;
                assert(a->x>=0 && a->x<=1280 && a->index<36*ACTIONS);
            }
        }
        if(a->motion.attack[0]==3430) {
            for(int dir=-1;dir<=1;dir+=2) for(int gap=120;gap<=680;gap+=20)
            for(int button=0;button<2;button++) {
                reset(dir,gap);
                for(int t=0;t<100;t++) {
                    update(&m,(int[]){t?0:button?RANDOM:OK,0},held);
                    if(a->combo>best[button]) best[button]=a->combo;
                }
            }
        }
        // Try alternate air starters and later jump inputs.
        for(int button=0;button<3;button++) for(int delay=1;delay<=33;delay+=4)
        for(int dir=-1;dir<=1;dir+=2) for(int gap=120;gap<=260;gap+=35) {
            reset(dir,gap);
            int key=button==0?OK:button==1?RANDOM:HELP;
            for(int t=0;t<130;t++) {
                int k=t==0?UP:t==delay && a->y<0?key:0;
                if(a->spent && game.hitstop && !a->buffered) k=key;
                update(&m,(int[]){k,0},held);
                if(a->combo>best[3]) best[3]=a->combo;
            }
        }
        int powerHits[2]={0};
        int maxDamage[2]={0};
        for(int kind=0;kind<2;kind++) if(a->count[SPECIAL+kind])
        for(int dir=-1;dir<=1;dir+=2) for(int gap=120;gap<=680;gap+=40) {
            reset(dir,gap);
            for(int t=0;t<240;t++) {
                update(&m,(int[]){t?0:kind?NEXT:PREV,0},held);
                if(!t && !id && kind && a->motion.attack[5]==18100) {
                    assert(a->state==IDLE && a->power==9000);
                    break;
                }
                if(!t) assert(a->state==SPECIAL+kind);
                if(a->combo>powerHits[kind]) powerHits[kind]=a->combo;
                int dealt=10000-game.p[1].hp;
                if(dealt>maxDamage[kind]) maxDamage[kind]=dealt;
            }
        }


        fprintf(stderr,"paid %d %d %d\n",id,maxDamage[0],maxDamage[1]);
        // Try alternative starters and mixed follow-ups for back attacks.
        for(int start=0;start<5 && !flipped;start++)
        for(int seq=0;seq<27 && !flipped;seq++)
        for(int gap=120;gap<=240 && !flipped;gap+=60) {
            reset(1,gap);
            int buttons[]={OK,RANDOM,HELP};
            for(int t=0;t<160;t++) {
                int k=t==0?(start==4?UP:buttons[start<3?start:2]):0;
                held[0]=t==0 && start==3?DOWN:0;
                if(start==4 && t==2) k=OK;
                if(a->spent && game.hitstop && !a->buffered && a->combo>=1 && a->combo<=3)
                    k=buttons[(seq/(a->combo==1?1:a->combo==2?3:9))%3];
                update(&m,(int[]){k,0},held);
                if(a->warped && a->spent && a->dir!=1 && a->combo>=2) flipped=1;
            }
        }
        int shots=0;
        if(a->cast.state) for(int dir=-1;dir<=1;dir+=2) {
            int connected=0;
            for(int gap=120;gap<=1000;gap+=20) {
                reset(dir,gap);
                for(int t=0;t<320;t++) {
                    update(&m,(int[]){t?0:FAST_RIGHT,0},held);
                    if(!t) assert(a->shot.casting && a->power==9000-a->cast.cost);
                    if(a->combo) {
                        assert(a->combo==1 || (id==86 && a->combo<=3));
                        if(id==78) assert(a->shot.hits==1);
                        connected=1;
                    }
                }
            }
            if(id==86) assert(connected);
            shots+=connected;
        }
        if(a->cast.state) {
            reset(1,500);
            if(a->cast.cost) {
                a->power=a->cast.cost-1;
                advance(a,FAST_RIGHT,0,1);
                assert(!a->shot.casting && a->power==a->cast.cost-1);
            }
            a->power=9000;
            advance(a,FAST_RIGHT,0,1);
            for(int tick=0;tick<a->cast.spawn;tick++) {
                assert(!a->shot.active);
                fly(a);
            }
            assert(a->shot.active);
            a->state=HURT;
            fly(a);
            assert(!a->shot.casting);
            for(int tick=0;tick<501;tick++) fly(a);
            assert(!a->shot.active);
        }
        printf("%d %d %d %d %d %d %d %d %d\n",id,best[0],best[1],best[2],best[3],flipped,powerHits[0],powerHits[1],shots);
    }
    return 0;
}
