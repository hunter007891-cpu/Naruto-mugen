#pragma once

// State 2770 switches Trans from Add to AddAlpha (256-time,256).
// Apply the source factor before saturation, independently of edge coverage.
static inline unsigned wave_gain(int tick) {
    return tick<140?256u:tick>=256?0u:256u-tick;
}
static inline unsigned air_source(const unsigned char *c,unsigned gain) {
    if(!c[3]) return 0;
    unsigned rb=((unsigned)c[0]<<16)|c[2];
    unsigned g=c[1];
    if(gain!=256) {
        rb=((rb*gain)>>8)&0xff00ffu;
        g=g*gain>>8;
    }
    return ((255u-c[3])<<24)|rb|(g<<8);
}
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

// For additive AIR, only the available headroom in each lane is covered.
// 0x80 and a second shift implement exact nearest-integer division by 255.
static inline unsigned air_add_coverage(unsigned dst,unsigned src,unsigned alpha) {
    unsigned delta=air_add_rgb(dst,src)-dst;
    unsigned rb=(delta&0xff00ffu)*alpha+0x800080u;
    unsigned g=((delta>>8)&255u)*alpha+128;
    rb+=((rb>>8)&0xff00ffu);
    g+=g>>8;
    return dst+((rb>>8)&0xff00ffu)+(g&0xff00u);
}
