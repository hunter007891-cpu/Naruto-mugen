#include <assert.h>
enum {W=1280,H=13};
#include "additive_rows.h"

static uint32_t rows[H][W],ref[H][W];
static unsigned char src[4][32][4];
int main(void) {
    for(int i=0;i<32;i++) for(int y=0;y<4;y++) {
        unsigned char *p=src[y][i];
        p[0]=i*41;p[1]=i*117;p[2]=253;
        p[3]=y==1 && i>=9 && i<20?0:y==2?i*9:y==3?0:255;
    }
    int map[W];
    for(int k=0;k<180;k++) {
        int x0=k%23,x1=k%3?W-k%7:x0+k%25,top=2-k%9,h=2+k%22;
        unsigned gain=(unsigned[]){256,64,128,192,116,74}[k%6];
        for(int x=x0;x<x1;x++) {
            int u=(x-x0)*32/(x1-x0);
            map[x]=k%2?u:31-u;
        }
        for(int y=0;y<H;y++) for(int x=0;x<W;x++) {
            ref[y][x]=rows[y][x]=(7919u*x+53017u*y+336731u*k)&0xffffff;
            if(y<top || y>=top+h || x<x0 || x>=x1)continue;
            unsigned char px[4];
            memcpy(px,src[(y-top)*4/h][map[x]],4);
            for(int j=0;j<3;j++) px[j]=px[j]*gain/256;
            ref[y][x]=air_color(ref[y][x],px,2);
        }
        additive_rows(rows,src[0][0],32,4,top,h,x0,x1,map,gain);
        assert(!memcmp(ref,rows,sizeof rows));
    }
}
