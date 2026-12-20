#include "fight.c"
#include <assert.h>
static void sequence(const char *pattern,const int *ticks,int count,int yes) {
    CommandSet *b=&game.p[0].cmd;
    memset(b,0,sizeof *b);
    assert(cmd_compile(b->commands,pattern,20,3));
    b->count=1;
    for(int i=0;i<count;i++) cmd_update(b,ticks[i]);
    assert(!!b->commands->active==yes);
}
int main(void) {
    Actor *p=game.p;
    sequence("~D,DF,F,a+b",(int[]){2,10,8,8|16|32},4,1);
    sequence("~D,DF,F,a+b",(int[]){2,10,8,8|16},4,0);
    sequence("F,D,DF,x",(int[]){8,2,10,10|128},4,1);
    sequence("~3B,F,a",(int[]){4,4,4,8,24},5,1);
    sequence("~3B,F,a",(int[]){4,4,8,24},4,0);
    sequence("~a",(int[]){16,0},2,1);
    sequence("D,DF,F,D,DF,F,z",(int[]){2,10,8,2,10,8,520},7,1);
    sequence("D,DB,B,b",(int[]){2,6,4,36},4,1);
    assert(!cmd_compile(p->cmd.commands,"~99999F,b",15,1));
    FILE *f=tmpfile();
    assert(f);
    fputs("[Defaults]\ncommand.time=12\ncommand.buffer.time=2\n"
          "[Command]\nname=\"test\"\ncommand=~D, DF, F, a+b\n"
          "[StateDef -1]\n[State -1, activation]\ntype=ChangeState\nvalue=2020\n"
          "triggerall=command=\"test\"\ntriggerall=power>=500\n"
          "trigger1=ctrl && statetype != A\ntrigger2=movehit\n",f);
    memset(&p->cmd,0,sizeof p->cmd);
    command_file(f,&p->cmd);script_file(f,p,1);fclose(f);
    assert(p->cmd.used==2 && p->cmd.commands[0].time==12);
    p->cmd.vars[2]=7;
    assert(vm_test(p,0,"var(2)+3*2=13&&(life=0||power>500)"));
    assert(!vm_test(p,0,"1/0") && !vm_test(p,0,"!unknown") && !vm_test(p,0,"2*9999999"));
    for(int dir=-1;dir<=1;dir+=2) {
        p->state=IDLE;p->power=499;p->book.current=0;
        int forward=dir>0?RIGHT:LEFT;
        cmd_sample(p,0,dir);cmd_sample(p,DOWN,dir);cmd_sample(p,DOWN|forward,dir);
        cmd_sample(p,forward,dir);cmd_sample(p,forward|OK|RANDOM,dir);
        assert(p->cmd.commands[0].active==2);
        MugenRule *rule=p->cmd.rules;
        assert(rule->target==2020 && rule->cost==500 && !vm_test(p,0,rule->conditions));
        p->power=500;
        assert(vm_test(p,0,rule->conditions));
        p->book.count=1;
        p->book.list[0]=(Technique){.key=34,.id=2020,.cost=500,.duration=10,.count=1};
        rule->slot=0;rule->tech=1;
        assert(cmd_dispatch(p,dir)==1 && p->book.current==1 && !p->power);
    }
    puts("CMD timing, charge, release, simultaneous buttons, mirrored inputs and trigger groups OK");
}
