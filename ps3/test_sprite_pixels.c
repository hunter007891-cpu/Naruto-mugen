// Development-only cross-check of the native SFF reader against the PC
// exporter. Compare visible RGBA (transparent RGB is not displayed).
#include "sff.h"
int main(int argc,char **argv) {
    int duplicates=argc==3 && !strcmp(argv[2],"--duplicates");
    if((argc!=2 && !duplicates) || !sff_open(argv[1]) || sprites.version!=2) return 2;
    for(unsigned i=0;i<sprites.count;i++) {
        const SpriteRec *s=sprites.rec+i;
        if(sprite_id(s->g,s->i)!=(int)i) continue;
        if(duplicates) {
            unsigned j=0;
            while(j<i && (sprites.rec[j].g!=s->g || sprites.rec[j].i!=s->i)) j++;
            if(j==i) continue;
        }
        int w,h;
        if(!decode_sprite(i,&w,&h)) {
            fprintf(stderr,"failed sprite %u,%u\n",s->g,s->i);
            return 1;
        }
        uLong crc=0;
        U8 row[8192*4];
        for(int y=0;y<h;y++) {
            for(int x=0;x<w;x++) {
                unsigned c=stage_pixel(y*w+x);
                for(int k=0;k<4;k++) row[4*x+k]=c>>(24-8*k);
            }
            crc=crc32(crc,row,4*w);
        }
        printf("%u %u %d %d %d %d %08lx %d\n",s->g,s->i,w,h,s->x,s->y,crc,bigIndexed);
    }
    sff_close();
    return 0;
}
