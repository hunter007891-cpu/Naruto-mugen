#include <assert.h>
#include "air_color.h"
int main(void) {
    unsigned char px[]={0,0,0,255};
    assert(air_color(0x123456,px,2)==0x123456);
    px[0]=64;px[1]=110;px[2]=255;
    assert(air_color(0xd01020,px,2)==0xff7eff);
    assert(air_color(0xd01020,px,4)==0xa876ff);
    assert(air_color(0xd01020,px,6)==0x900000);
    px[3]=0;
    assert(air_color(0xd01020,px,2)==0xd01020);
}
