#include <assert.h>
#include "air_color.h"
int main(void) {
    unsigned char px[]={0,0,0,255};
    assert(air_color(0x123456,px,2)==0x123456);
    px[0]=64;px[1]=110;px[2]=255;
    assert(air_color(0xd01020,px,2)==0xff7eff);
    assert(air_color(0xd01020,px,4)==0xa876ff);
    assert(air_color(0xd01020,px,6)==0x900000);
    for(unsigned a=0;a<256;a++) for(unsigned b=0;b<256;b++) {
        unsigned dst=(a<<16)|((255-a)<<8)|a;
        unsigned char src[]={b,b,255-b,255};
        assert(air_add_rgb(dst,(b<<16)|(b<<8)|(255-b))==air_color(dst,src,2));
    }
    assert(air_add_rgb(0x00ffff,1)==0x00ffff);
    assert(air_add_rgb(0x55ffff,0x550001)==0xaaffff);
    assert(air_add_rgb(0xffffff,0xffffff)==0xffffff);
    for(unsigned a=0;a<256;a++) for(unsigned b=0;b<256;b++) for(unsigned k=0;k<256;k++) {
        unsigned dst=(a<<16)|((255-a)<<8)|a;
        unsigned char src[]={b,b,255-b,k};
        assert(air_add_coverage(dst,(b<<16)|(b<<8)|(255-b),k)==air_color(dst,src,2));
    }
    for(int t=0;t<183;t++) assert(wave_gain(t)==(unsigned)(t<140?256:256-t));
    for(unsigned k=0;k<=256;k++) for(unsigned b=0;b<=255;b++) {
        unsigned char rgba[]={b,255-b,b^73,120};
        unsigned packed=air_source(rgba,k);
        for(int i=0;i<3;i++) assert(((packed>>(16-i*8))&255)==rgba[i]*k/256);
        assert((packed>>24)==135);
    }
    px[3]=0;
    assert(!air_source(px,256));
    assert(air_color(0xd01020,px,2)==0xd01020);
}
