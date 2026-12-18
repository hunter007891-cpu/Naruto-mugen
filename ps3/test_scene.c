#include "fight.c"
#include <assert.h>
static unsigned bg[1920*1080];
static Foreground layers;
int main(int argc,char **argv) {
    int ok=0;
    for(int i=1;i<argc;i++) {
        memset(&game.stage,0,sizeof game.stage);
        game.music[0]=0;
        int n=raw_scene(argv[i],bg,&layers);
        printf("%s %d %d %d %s\n",n?"OK":"ERROR",n,layers.count,game.stage.floor,argv[i]);
        if(n) ok++;
        assert(layers.count<=MAX_FRONT);
    }
    fprintf(stderr,"%d/%d maps\n",ok,argc-1);
    return ok?0:1;
}
