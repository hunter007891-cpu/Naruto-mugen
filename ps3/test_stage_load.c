#include "jpeg.c"
#include <assert.h>
#include <stdio.h>
static unsigned char work[10*1048576];
static unsigned regular[1920*1080],shared[1920*1080];
int main(int argc,char **argv) {
    assert(argc==2);
    size_t peak=0;
    for(int i=0;i<29;i++) {
        char path[512];
        snprintf(path,sizeof path,"%s/s%d.jpg",argv[1],i);
        assert(photo(path,regular,1920,1080));
        assert(stage_photo(path,shared,1920,1080,work,sizeof work));
        assert(!arena && used>0 && !memcmp(regular,shared,sizeof regular));
        if(used>peak) peak=used;
        assert(!stage_photo(path,shared,1919,1080,work,sizeof work));
    }
    assert(!stage_photo("missing-stage.jpg",shared,1920,1080,work,sizeof work));
    printf("29/29 stage panoramas pixel identical, %zu bytes peak shared workspace. Missing and mismatched files rejected.\n",peak);
}
