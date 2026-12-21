// Check loaded profile identities and reject foreign transformations.
#include "fight.c"
#include <assert.h>
int main(int argc,char **argv) {
    Actor *a=game.p;
    if(argc==3) {
        // The harness redirects a single slot to another valid profile.
        a->fighter=atoi(argv[1]);
        if(switch_bank(a,0) || a->book.count || a->book.routeCount) {
            fprintf(stderr,"accepted foreign data in %s slot %d\n",argv[2],a->fighter);
            return 1;
        }
        printf("rejected foreign %s slot %d\n",argv[2],a->fighter);
        return 0;
    }
    a->fighter=0;
    assert(switch_bank(a,0));
    assert(!switch_bank(a,134) && a->book.count);
    // Compare each compressed stream with the build-time table.
    FILE *f=fopen(ROOT "poses.bin","rb");
    assert(f);
    for(int i=0;i<134;i++) {
        U8 entry[8];
        assert(get_at(f,8*i,entry,8));
        unsigned n=network32(entry+4);
        assert(n<=sizeof packed && get_at(f,network32(entry),packed,n));
        assert(crc32(0,packed,n)==expected[i].poses);
    }
    fclose(f);
    a->fighter=134;assert(!switch_bank(a,0)); // Tobi is not form 134.
    for(int i=0;i<134;i++) {
        a->fighter=i;
        assert(switch_bank(a,0));
        assert(!switch_bank(a,i==117?138:134));
        assert(!switch_bank(a,i==110?134:138));
    }
    puts("134 base slots and foreign form guards OK");
}
