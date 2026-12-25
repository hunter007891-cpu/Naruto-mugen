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

// Saturate all three RGB lanes without letting a carry spill into
// an adjacent channel. The framebuffer uses 0x00RRGGBB.
static inline unsigned air_add_rgb(unsigned dst,unsigned src) {
    // The ninth bits of red and blue are independent. Adding packed
    // 0x00ffff + 1 in one word would propagate through a full green lane.
    unsigned rb=(dst&0xff00ffu)+(src&0xff00ffu);
    unsigned carry=rb&0x1000100u;
    unsigned green=(dst&0xff00u)+(src&0xff00u);
    return ((rb|(carry-(carry>>8)))&0xff00ffu) | (green>0xff00u?0xff00u:green);
}
