#include "camera.h"
#include <assert.h>
#include <stdio.h>
#include <string.h>
static Fight g;
int main(void) {
    for(int stage=0;stage<29;stage++) {
        int data[14];
        for(int j=0;j<14;j++) {
            unsigned char b[4];
            assert(fread(b,1,4,stdin)==4);
            data[j]=(int)((unsigned)b[0]<<24|b[1]<<16|b[2]<<8|b[3]);
        }
        memcpy(&g.stage,data,sizeof data);
        g.floor=data[0];
        for(int i=0;i<2;i++) {
            g.p[i].motion.height=240;
            g.p[i].motion.front=g.p[i].motion.rear=60;
            g.p[i].dir=i?-1:1;
        }
        int z=0,x=0,y=0,far=0;
        for(int t=0;t<240;t++) {
            int gap=t<80?1000:t<160?120:920;
            g.p[0].x=640-gap/2;g.p[1].x=640+gap/2;
            g.p[1].y=t>=160 && t<205?-360:0;
            follow_fighters(&g,!t,&z,&x,&y);
            assert(z>0 && y<=720);
            Backdrop bg=backdrop(&g,stage,z,x,y);
            assert(backdrop_row(&g,bg,y,0)>=bg.lo);
            assert(backdrop_row(&g,bg,y,719)<bg.hi);
            for(int i=0;i<2;i++) {
                int px=640+(g.p[i].x-x)*z/1000;
                assert(px>=60*z/1000 && px<=1280-60*z/1000);
                assert(y+(g.p[i].y-240)*z/1000>=144);
            }
            if(t==79) far=z;
            if(t==159) assert(z>far);
        }
    }
    puts("29 arenas, 6960 camera samples OK");
}
