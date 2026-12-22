#include "fight.c"
#include <assert.h>
int main(int argc,char **argv) {
    Actor *p=game.p;
    int ok=0;
    for(int j=1;j<argc;j++) {
        int loaded=raw_load(p,argv[j],0);
        printf("%s %d %d %d %d %d %u %d %d %d %d %d\n",loaded?"OK":"ERROR",raw.n,raw.start[0][0],raw.start[0][1],raw.start[0][2],raw.frames,p->length[0],p->introSamples,p->artCount[0],p->motion.attack[4],p->motion.attack[5],j);
        if(loaded) {
            ok++;
            if(p->book.windows.count) fprintf(stderr,"windows %s %d\n",argv[j],p->book.windows.count);
            for(int k=0;k<p->book.count;k++) {
                Technique *m=p->book.list+k;ArtFrame f;
                assert(((m->key>0 && m->key<=9) || (m->key>=34 && m->key<58)) && m->cost>=0);
                assert(tech_frame(&p->book,m->part,m->duration-1,&f,NULL));
                fprintf(stderr,"extra %d command %d state %d\n",j,m->key,m->id);
            }
            if(strstr(argv[j],"/G6_Naruto_Kid/G6_Naruto_Kid.def")) {
                assert(p->motion.attack[0]==200 && p->motion.attack[1]==300 && p->motion.attack[2]==400);
                assert(p->length[0] && p->count[IDLE] && p->active[LIGHT]);
                int h=contact_target(p,0,0);
                assert(h>=0 && p->motion.attack[h]==210);
            }
        }
        fflush(stdout);
    }
    fprintf(stderr,"%d/%d loaded\n",ok,argc-1);
    return !ok;
}
