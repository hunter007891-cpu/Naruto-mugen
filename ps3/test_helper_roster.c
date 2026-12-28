// Enter the source technique directly, then require real collision, the
// original directional command and entry into its exact destination state.
#define main roster_main
#include "test_roster.c"
#undef main
#include "helper_gates.h"
int main(void) {
    Menu m={.mode=VERSUS,.screen=FIGHT};
    Actor *a=game.p,*q=a+1;
    Book *b=&a->book;
    decode(q,stdin);q->fighter=100;assert(switch_bank(q,0));
    int slot=-1;
    puts("slot\troot\thelper\tpart\tside\tsourceKey\tcontact\ttarget\tgap\ttick");
    for(unsigned i=0;i<sizeof helper_gates/sizeof *helper_gates;i++) {
        const struct HelperGate *g=helper_gates+i;
        while(slot<g->slot) {decode(a,stdin);slot++;}
        a->fighter=slot;assert(switch_bank(a,0));
        int source=0;
        for(int k=0;k<b->count;k++) if(b->list[k].id==g->state) source=b->list[k].key;
        for(int d=-1;d<=1;d+=2) {
            int contact=0,accepted=0,at=0,time=0;
            for(int n=0;source && !accepted && n<b->count;n++) {
                Technique *dst=b->list+n;
                int key=dst->key;
                if(key<1 || key>9) continue;
                int listed=0;
                for(int j=0;j<g->count;j++)
                    if(helper_targets[g->first+j].id==dst->id) listed=1;
                if(!listed) continue;
                for(int gap=40;!accepted && gap<=640;gap+=8) {
                    reset(d,gap);
                    b->current=b->pauseLeft=b->previous=0;
                    memset(b->input,0,sizeof b->input);
                    assert(bind_pc_inputs(a,slot));
                    assert(start_tech(a,source,d)>0);
                    int phase=0;
                    for(int t=0;t<150 && b->current && tech_current(b)->id==g->state;t++) {
                        int h=0,edge=0;
                        if(b->helperType && b->helperHit==g->part) {
                            contact=1;
                            if(!phase && b->tick>=g->after) {
                                for(int j=0;j<tech_current(b)->count;j++) {
                                    const Part *part=tech_current(b)->part+j;
                                    if(part->id==g->part && part_age(b,part,j)>=g->helperAfter)
                                        phase=1;
                                }
                            }
                        }
                        if(phase) {
                            int side=((key>3 && key<=6)?-d:d)>0?RIGHT:LEFT;
                            if(key>=7 || phase==3) edge=(int[]){OK,RANDOM,HELP}[(key-1)%3];
                            h=key>=7 || phase==1?DOWN:phase==2?DOWN|side:side;
                            if(phase>3 || (phase>1 && key>=7)) h=edge=0;
                            phase++;
                        }
                        // Walk P2 into a P2BodyDist trap after its creation.
                        // A stationary opponent is not guaranteed to touch it.
                        int step=g->shift && t>=4 && t<10?(d>0?RIGHT:LEFT):0;
                        update(&m,(int[]){edge,0},(int[]){h|edge,step});
                        if(b->current==n+1) {
                            assert(phase && contact && !b->helperType);
                            accepted=dst->id;at=gap;time=t;break;
                        }
                    }
                }
            }
            assert(source && contact && accepted);
            printf("%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\t%d\n",
                slot,g->state,g->helper,g->part,d,source,contact,accepted,at,time);
        }
    }
}
