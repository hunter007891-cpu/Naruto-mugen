// The argument order is the original PC roster, with each folder's DEF.
#include "fight.c"
#include <assert.h>
int main(int argc,char **argv) {
    Actor *a=game.p;
    puts("slot\tloaded\tframes\tticks\tjump_fwd\tjump_back\twalk_crc");
    for(int j=1;j<argc;j++) {
        int ok=raw_load(a,argv[j],0);
        PoseSet *s=&a->poses;
        unsigned crc=0;
        if(ok && s->count[WALK_BACK]) {
            assert(s->walkBody && s->length[WALK_BACK]>0);
            action(a,IDLE);
            advance(a,LEFT,LEFT,1);
            Frame *f=stance(a);
            assert(a->pose==WALK_BACK+1 && f && a->dir==1 && a->x<0);
            assert(f->offset+f->w*f->h*4u<=sizeof a->pixels);
            // The host may be little-endian. Compare visible colors in RGBA order.
            for(int k=0;k<s->count[WALK_BACK];k++) {
                Frame *frame=s->frames+s->first[WALK_BACK]+k;
                unsigned size=frame->w*frame->h;
                assert(frame->offset+4*size<=sizeof a->pixels);
                for(unsigned n=0;n<size;n++) {
                    uint32_t value=a->pixels[frame->offset/4+n];
                    unsigned char rgba[4]={value>>24,value>>16,value>>8,value};
                    crc=crc32(crc,rgba,4);
                }
            }
        }
        printf("%d\t%d\t%d\t%d\t%d\t%d\t%08x\n",j-1,ok,ok?s->count[WALK_BACK]:0,
                ok?s->length[WALK_BACK]:0,ok?s->jumpFwd:0,ok?s->jumpBack:0,crc);
        fflush(stdout);
    }
}
