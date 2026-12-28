// Exercise the entire no-cancel path including the AIR frame after release.
#define main roster_main
#include "test_roster.c"
#undef main
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    Book *b=&a->book;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    int verified=0;
    for(int id=0;id<=95;id++) {
        decode(a,stdin);
        if(id!=41 && id!=49 && id!=50 && id!=51 && id!=52 && id!=95) continue;
        a->fighter=id;assert(switch_bank(a,0));
        for(int i=0;i<b->count;i++) {
            Technique *move=b->list+i;
            if(!(move->pinEnd || move->anchor)) continue;
            for(int d=-1;d<=1;d+=2) {
                reset(d,640);
                assert(start_tech(a,move->key,d)>0 && tech_current(b)==move);
                int last=-1,origin=0,land=0;
                for(int t=0;b->current && t<300;t++) {
                    int age,now=b->tick;
                    assert(body_age(move,now,&age)==0);
                    if(move->anchor) {
                        int j=move->anchor-1;
                        if(now==move->part[j].start) {
                            origin=q->x+d*(75*4-width(a,d)-width(q,-d));
                            q->x-=d*100;
                        }
                        if(now>=move->part[j].start) {
                            for(int k=1;k<move->count;k++)
                                assert(b->ready[k]==2 && b->spawn[k][0]==origin && !b->spawn[k][1]);
                            assert(!b->helperType);
                        }
                    } else {
                        if(now>=move->pinStart && now<move->pinEnd) assert(age==move->pinAge);
                        if(now==move->pinEnd) assert(age==move->pinAge+1);
                        if(move->landing) {
                            Part *tail=move->part+move->landing-1;
                            if(now>=tail->start && now<move->pinEnd && now!=last) {
                                ArtFrame f;
                                assert(tech_frame(b,tail,now-tail->start,&f,NULL));
                                assert(!f.n && !f.nh && f.element==(land<3?0:land<6?1:2));
                                assert(tech_y(b,tail,move->landing-1,now-tail->start)==0);
                                land++;
                            }
                        }
                    }
                    last=now;
                    update(&m,(int[]){0,0},(int[]){0,0});
                }
                assert(!b->current && last==move->duration-1 && a->state==IDLE);
                assert(land==(move->landing?11:0));
                printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",id,move->id,d,
                       move->pinStart,move->pinEnd,move->pinAge,land,last+1);
                verified++;
            }
        }
    }
    assert(verified==18);
}
