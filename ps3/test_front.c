// Test the big-endian PS3 stage stream on a development host.
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <math.h>
#include <string.h>
#include <zlib.h>
#include "view.h"
typedef uint32_t Pixel;
static Pixel screen[H][W];
static int read_all(gzFile f,void *dst,size_t n) {
    if(!f || n%4 || gzread(f,dst,n)!=(int)n) return 0;
    for(size_t j=0;j<n;j+=4) {
        unsigned char *p=(unsigned char *)dst+j;
        uint32_t x=(uint32_t)p[0]<<24|p[1]<<16|p[2]<<8|p[3];
        memcpy(p,&x,4);
    }
    return 1;
}
static Pixel blend(Pixel a,Pixel b,unsigned k) {return k?b:a;}
#include "foreground.h"
int main(int argc,char **argv) {
    int maps=0,n=0;
    for(int j=1;j<argc;j++) {
        gzFile f=gzopen(argv[j],"rb");
        assert(f && gzseek(f,480*270*4,SEEK_SET)==480*270*4);
        if(read_front(f)) {
            n+=frontBg.count;
            maps++;
            for(int t=0;t<3;t++) draw_front(t?900*t:0,950,480+t*170,600,610);
        } else assert(!frontBg.count && gzeof(f));
        gzclose(f);
    }
    assert(maps==10 && n==26);
    assert(!read_front(NULL) && !frontBg.count);
    assert(bg_sample(-1,20,20,10)==9 && bg_sample(-1,0,20,10)==-1);
    assert(bg_axis(0,500,1000,50,(int[3]){0},40,1000,0,640)==610);
    printf("%d independent layers in %d maps, tiling, parallax and reset OK\n",n,maps);
}
