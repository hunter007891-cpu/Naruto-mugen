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
    pair_geometry(stdin);
    decode(game.p+1,stdin);
    for(int i=0;i<134;i++) {
        int id=word(stdin,4);
        Actor *a=game.p;
        decode(a,stdin);
        a->fighter=id;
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
                assert(strike(a,k));
                a->spent=1;
                advance(a,k?OK:RANDOM,0,d);
                assert(a->state==(k?LIGHT:HEAVY));
            }
            if(id<=1 || id==115) {
                reset(d,800);
                for(int t=0;t<155;t++)
                    update(&m,(int[]){t==0?PREV:0,0},held);
                assert(game.p[1].hp<10000);
                fprintf(stderr,"special %d dir %d damage %d\n",id,d,10000-game.p[1].hp);
            }
            if(id<=1) {
                reset(d,800);
                int crossed=0,rose=0;
                for(int t=0;t<190;t++) {
                    update(&m,(int[]){t==0?FAST_LEFT:0,0},held);
                    if(a->summon>=35) {
                        rose|=a->clone[2].y<=-230;
                        crossed|=a->clone[2].leap<0 && a->clone[2].dir==-d;
                    }
                }
                assert(rose && crossed);
                assert(!a->summon && game.p[1].hp<10000);
                // Disperse only the clone whose hurtbox overlaps the incoming strike.
                reset(d,800);
                Actor *foe=game.p+1;
                a->summon=36;
                a->clone[0].x=foe->x-d*90;
                a->clone[0].dir=d;
                a->clone[0].index=a->first[WALK];
                a->clone[0].done=a->clone[0].attacking=0;
                a->clone[1].done=a->clone[2].done=17;
                if(id==1) {
                    action(foe,LIGHT);
                    while(!foe->frames[foe->index].na && foe->index+1<foe->first[LIGHT]+foe->count[LIGHT])
                        foe->index++;
                    assert(!helpers(a,foe) && !a->clone[0].done);
                    a->clone[0].attacking=0;
                    a->clone[0].index=a->first[WALK];
                }
                action(foe,HEAVY);
                while(!foe->frames[foe->index].na && foe->index+1<foe->first[HEAVY]+foe->count[HEAVY])
                    foe->index++;
                assert(!helpers(a,foe) && a->clone[0].done==1 && a->hp==10000);
                for(int block=0;block<2;block++) {
                    reset(d,170);
                    int buttons[2]={0,block?BACK:0};
                    int peak=0,airTicks=0;
                    for(int t=0;t<230;t++) {
                        buttons[0]=t==0?DOWN:t==1?(d>0?LEFT:RIGHT):0;
                        update(&m,(int[]){t==1?HELP:0,0},buttons);
                        if(-foe->y>peak) peak=-foe->y;
                        if(foe->y<0) airTicks++;
                    }
                    fprintf(stderr,"height %d duration %d\n",peak,airTicks);
                    assert(block?peak==0:peak>=440 && airTicks>=100);
                    int damage=10000-game.p[1].hp;
                    fprintf(stderr,"Barrage %d d%d guard%d damage %d power %d\n",id,d,block,damage,a->power);
                    assert(damage==(block?6:198) && a->power==(block?8500:6000));
                }
            }
        }
        if(a->motion.script[1].warp) for(int d=-1;d<=1;d+=2) {
            reset(d,800);
            for(int t=0;t<60;t++) {
                update(&m,(int[]){RANDOM,0},held);
                assert(!a->warped);
            }
            reset(d,180);
            int warps=0;
            for(int t=0;t<85;t++) {
                int was=a->warped;
                update(&m,(int[]){RANDOM,0},held);
                if(!was && a->warped) warps++;
            }
            assert(warps==1);
        }
        if(id>=11 && id<=21 && a->motion.attack[4]==1000)
        for(int d=-1;d<=1;d+=2) for(int jump=0;jump<=1;jump++) {
            reset(d,800);
            Actor *b=a+1;
            for(int t=0;t<130;t++)
                update(&m,(int[]){t?0:PREV,jump && t==72?UP:0},held);
            if(jump) {
                assert(b->hp==10000);
                assert(d*(a->x-b->x)>0);
                assert(abs(a->x-wall(d))<=a->motion.front+a->motion.rear);
            } else assert(b->hp<10000);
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
        assert(mixed[0]==3 || mixed[1]==3);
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
                if(!t) assert(a->state==SPECIAL+kind);
                if(a->combo>powerHits[kind]) powerHits[kind]=a->combo;
                int dealt=10000-game.p[1].hp;
                if(dealt>maxDamage[kind]) maxDamage[kind]=dealt;
            }
        }
        if(id==34) assert(maxDamage[1]==215);
        if(id==115) assert(maxDamage[0]==82);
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
}
