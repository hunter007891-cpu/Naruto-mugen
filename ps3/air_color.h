#pragma once
// AIR A = src + dst, A1 = src + dst/2, S = dst - src.
// Apply texture coverage after saturation, including partially transparent edges.
static inline unsigned air_color(unsigned dst,const unsigned char *c,int mode) {
    unsigned result=0;
    for(int i=0;i<3;i++) {
        int shift=16-8*i,base=(dst>>shift)&255;
        int channel=mode==6?base-c[i]:c[i]+(mode==4?base/2:base);
        channel=channel<0?0:channel>255?255:channel;
        result|=(unsigned)((channel*c[3]+base*(255-c[3])+127)/255)<<shift;
    }
    return result;
}
