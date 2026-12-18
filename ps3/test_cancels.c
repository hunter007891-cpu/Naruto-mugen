// Cross-check the PS3 reader with the actual records from all 134 fighters.
#include "fight.c"
#include <assert.h>
int main(void) {
    Actor *p=game.p;
    Book *b=&p->book;
    FILE *links=fopen("cancel.bin","rb"),*tech=fopen("tech.bin","rb");
    assert(links && tech);
    int profiles=0,rows=0,normal=0,possible=0;
    for(int i=0;i<134;i++) {
        memset(b,0,offsetof(Book,bytes));
        assert(load_book(b,tech,i));
        assert(fread(b->gates,1,640,links)==640);
        char name[32];snprintf(name,sizeof name,"m%d.bin",i);
        FILE *motion=fopen(name,"rb");unsigned char ids[52];
        assert(motion && get_at(motion,63*4,ids,sizeof ids));fclose(motion);
        profiles+=ctrl_u16(b->gates)!=0;
        for(int j=0;j<640 && ctrl_u16(b->gates+j);j+=10) {
            unsigned char *r=b->gates+j;
            int state=ctrl_u16(r),event=ctrl_u16(r+2),mask=ctrl_u16(r+8);
            rows++;
            assert(event<=3 && mask>0 && mask<512 && ctrl_u16(r+4)<=ctrl_u16(r+6));
            int slot=-1;
            for(int k=0;k<13;k++) if(network32(ids+4*k)==state) slot=k;
            if(slot<0 || slot>=10) continue;
            normal++;
            p->state=slot<2?LIGHT+slot:EXTRA1+slot-2;
            p->motion.attack[slot]=state;p->elapsed=ctrl_u16(r+4);
            b->contactState=state;b->contactType=event==3?3:2;
            for(int n=0;n<b->count;n++) {
                Technique *m=b->list+n;
                if(m->key>9) continue;
                if(!(mask&(1<<(m->key-1)))) continue;
                assert(cancel_allowed(p,m->key));
                possible++;
            }
        }
        if(i) continue;
        p->motion.attack[0]=200;p->power=499;
        action(p,LIGHT);
        assert(!cancel_allowed(p,1));
        for(int d=-1;d<=1;d+=2) {
            int f=d>0?RIGHT:LEFT;
            for(int type=2;type<=3;type++) {
                action(p,LIGHT);p->power=499;
                b->contactState=200;b->contactType=type;
                assert(start_tech(p,1,d)<0 && p->power==499);
                p->power=500;
                freeze_input(p,0,DOWN,d);freeze_input(p,0,DOWN|f,d);freeze_input(p,OK,f,d);
                assert(b->pending==1 && !b->current);
                assert(start_tech(p,b->pending,d)==1 && !p->power);
                assert(tech_current(b)->id==1000 && !b->pending);
                action(p,HURT);
                assert(!b->current && !b->contactType && !cancel_allowed(p,1));
            }
        }
    }
    fclose(tech);fclose(links);
    printf("%d profiles, %d rules, %d ground slots matched, %d candidate transitions. Kid 200 -> 1000 both sides, guard, hit, miss, power and reset OK\n",profiles,rows,normal,possible);
}
