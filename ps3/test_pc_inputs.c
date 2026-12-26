#include "fight.c"
#include <assert.h>

// Sample through the same facing, physical-button and timing code as update().
static int pad(Actor *p,int held,int dir) {
    int edge=(held&~p->hold);
    p->hold=held;
    cmd_sample(p,held,dir);
    return player_motion(p,edge,held,dir);
}
static void fresh(Actor *p,int id) {
    p->hold=p->book.previous=0;
    memset(p->book.input,0,sizeof p->book.input);
    assert(bind_pc_inputs(p,id));
}
int main(void) {
    Actor *p=game.p;
    int completed=0;
    for(int id=0;id<134;id++) for(int dir=-1;dir<=1;dir+=2)
    for(int i=0;i<6;i++) {
        fresh(p,id);
        int turn=(i<3)==(dir>0)?RIGHT:LEFT;
        int key=(int[]){OK,RANDOM,HELP}[i%3];
        const MugenCommand *c=p->cmd.commands+i;
        int diag=c->text[0]=='~';
        assert(!pad(p,DOWN,dir));
        if(diag) assert(!pad(p,DOWN|turn,dir));
        assert(pad(p,turn|key,dir)==i+1);
        assert(!pad(p,turn|key,dir));
        completed++;
        // A held button counts only for the explicit /a, /b or /c syntax.
        fresh(p,id);
        assert(!pad(p,key,dir));
        assert(!pad(p,DOWN|key,dir));
        if(diag) assert(!pad(p,DOWN|turn|key,dir));
        assert(pad(p,turn|key,dir)==(strchr(c->text,'/')?i+1:0));
        fresh(p,id);
        assert(!pad(p,DOWN,dir));
        if(diag) assert(!pad(p,DOWN|turn,dir));
        for(int t=0;t<=c->time;t++) assert(!pad(p,turn,dir));
        assert(!pad(p,turn|key,dir));
        if(diag) {
            fresh(p,id);
            assert(!pad(p,DOWN,dir));
            assert(!pad(p,turn|key,dir));
        }
    }
    fresh(p,65);
    pad(p,DOWN,1);
    for(int i=0;i<20;i++) pad(p,RIGHT,1);
    assert(pad(p,RIGHT|OK,1)==1);
    fresh(p,0);
    pad(p,DOWN,1);pad(p,DOWN|RIGHT,1);pad(p,RIGHT,1);
    for(int i=0;i<9;i++) pad(p,RIGHT,1);
    assert(pad(p,RIGHT|OK,1)==1);
    assert(!bind_pc_inputs(p,134));
    printf("%d mirrored input patterns, releases, missing diagonals, expiry, held buttons and 25-tick window OK\n",completed);
}
