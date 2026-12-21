#include "fight.c"
#include <assert.h>
#include "camera.h"
static unsigned bg[1920*1080];
static Foreground layers;
int main(void) {
    scan_catalog();
    assert(catalog.maps==2);
    for(int i=0;i<2;i++) {
        const char *path=source_def(1,BASE_MAPS+i);
        int n=raw_scene(path,bg,&layers);
        assert(n && layers.count && game.music[0]);
        assert(game.panoHi>game.panoLo);
        game.floor=game.stage.floor;
        int z=0,x=0,y=0;
        for(int k=0;k<360;k++) {
            game.p[0].x=k*3;game.p[1].x=1280-k*3;
            game.p[0].y=k%2?-320:0;
            follow_fighters(&game,k==0,&z,&x,&y);
            Backdrop b=backdrop(&game,i+BASE_MAPS,z,x,y);
            assert(b.zoom>0 && b.zoom<3000);
            assert(backdrop_row(&game,b,y,0)>=game.panoLo);
            assert(backdrop_row(&game,b,y,719)<game.panoHi);
        }
        FILE *m=fopen(game.music,"rb");assert(m);fclose(m);
        fprintf(stderr,"%s %d layers, %d animated front, %s\n",path,n,layers.count,game.music);
        for(int y=0;y<1080;y+=6) for(int x=0;x<1920;x+=6) {
            unsigned c=bg[y*1920+x];
            putchar(c>>16);putchar(c>>8);putchar(c);
        }
    }
}
