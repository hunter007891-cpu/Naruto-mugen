// Native regression against exported boxes. Feed check_all_contacts.py output.
#include <assert.h>
#include "fight.c"

static int word(void) {
    unsigned char b[4];
    assert(fread(b,1,4,stdin)==4);
    return (int)((unsigned)b[0]<<24 | b[1]<<16 | b[2]<<8 | b[3]);
}

int main(void) {
    int slots=0,boxes=0;
    Actor *p=game.p,*q=p+1;
    q->motion.sx=q->motion.sy=1000;
    q->frames[0].nh=1;
    for(int i=0;i<134;i++) {
        p->fighter=i? -1:0; // Exercise raw AIR coordinates, before character-specific helper displacement.
        int meta[357];
        for(int j=0;j<357;j++) meta[j]=word();
        memcpy(&p->motion,meta,sizeof meta);
        for(int k=0;k<13;k++) {
            int n=word(),active=0;
            int state=k<2?LIGHT+k:EXTRA1+k-2;
            p->count[state]=n;
            p->power=9000;
            if(!i && k==5 && p->motion.attack[k]==18100) {
                // The base CMD requires a different form. Check geometry independently.
                assert(!strike(p,k) && p->power==9000);
                action(p,state);
            } else assert(strike(p,k)==!!n);
            if(!n) continue;
            slots++;
            for(int j=0;j<n;j++) {
                Frame *f=p->frames+j;
                f->na=1;
                p->index=j;
                int num=word();
                for(int h=0;h<num;h++) {
                    int l=word(),t=word(),r=word(),b=word();
                    f->attack[0]=(Rect){l,t,r,b};
                    unsigned mask=p->motion.mask[k];
                    if(mask && (j<31 && !(mask&((1u<<(j+1))-1)))) continue;
                    active++;
                    for(int d=-1;d<=1;d+=2) {
                        int recoil=0;
                        p->dir=d;p->spent=0;p->age=0;
                        int tip=d*r*meta[0]/1000;
                        q->x=tip+d;q->y=t*meta[1]/1000;
                        contact(p,q,&recoil);
                        assert(!p->spent);
                        q->x=tip;
                        contact(p,q,&recoil);
                        assert(p->spent);
                        boxes++;
                    }
                }
            }
            if(!active) fprintf(stderr,"No active element at actor %d slot %d\n",i,k);
            assert(active);
        }
    }
    printf("%d slots, %d mirrored boundary pairs OK\n",slots,boxes);
}
