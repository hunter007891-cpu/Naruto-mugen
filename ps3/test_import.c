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
    // Indexed texture larger than the RGBA workspace, with only two
    // nontransparent pixels. Cropping must keep the pivot and palette.
    FILE *large=tmpfile();assert(large);
    const int pitch=2048,rows=513;
    U8 indexedHeader[40]={0};
    indexedHeader[8]=16;indexedHeader[12]=8;indexedHeader[20]=39;indexedHeader[23]=255;
    assert(fwrite(indexedHeader,1,24,large)==24);
    assert(!fseek(large,24+pitch*511+7,SEEK_SET));
    fputc(1,large);fputc(1,large);
    assert(!fseek(large,24+pitch*rows-1,SEEK_SET));fputc(0,large);
    sprites.file=large;sprites.count=sprites.countPal=1;sprites.version=2;sprites.alpha=1;
    sprites.rec[0]=(SpriteRec){.g=3,.i=4,.w=pitch,.h=rows,.off=24,.len=pitch*rows,.x=8,.y=512};
    raw.used=1;Frame crop={0};
    assert(raw_pixels(&crop,3,4,p) && bigIndexed && raw.used==3);
    assert(crop.x==-1 && crop.y==-1 && crop.w==2 && crop.h==1 && p->pixels[2]==0x270000ff);
    sff_close();memset(&raw,0,sizeof raw);
    // An imported neutral animation must not replay its one-time entrance.
    FILE *air=tmpfile();
    assert(air);
    fputs("[Begin Action 0]\n-1,0,0,0,1\nLoopStart\n-1,0,0,0,1\n-1,0,0,0,1\n"
          "[Begin Action 20]\n-1,0,0,0,1\n-1,0,0,0,-1\n",air);
    fputs("[Begin Action 21]\nClsn2Default: 1\nClsn2[0] = -6,-7,8,9\n-1,0,0,0,4,H\nLoopStart\n-1,0,0,0,6,H\n",air);
    fputs("[Begin Action 200]\nClsn1: 1\nClsn1[0] = 1,2,3,4\n-1,0,0,0,4\n",air);
    raw.start[0][0]=200;raw.n=raw.used=1;
    raw.states[0]=(RawState){.id=200,.anim=200,.damage=1};
    assert(raw_animations(p,air));
    fclose(air);
    assert(p->loopStart[IDLE]==1 && p->loopStart[WALK]==1);
    assert(p->poses.loop[STEP]==1);
    assert(p->poses.walkBody && p->poses.count[WALK_BACK]==2 && p->poses.loop[WALK_BACK]==1);
    p->pose=WALK_BACK+1;p->poseTime=26;
    assert(stance(p)->time==6 && stance(p)->flip && stance(p)->hurt[0].l==-6);
    FILE *velocity=tmpfile();assert(velocity);
    fputs("[Velocity]\nwalk.back=-2.5\njump.fwd=3.25\njump.back=-2.5\n",velocity);
    rewind(velocity);script_file(velocity,p,0);fclose(velocity);
    assert(p->motion.back==10000 && p->poses.jumpFwd==13000 && p->poses.jumpBack==-10000);
    p->pose=STEP+1;p->poseTime=27;
    assert(stance(p)==p->poses.frames+p->poses.first[STEP]+1);
    action(p,IDLE);
    for(int t=0;t<8;t++) {
        advance(p,0,0,1);
        assert(p->index==1+t%2);
    }
    memset(p,0,sizeof *p);memset(&raw,0,sizeof raw);
    sequence("~D,DF,F,a+b",(int[]){2,10,8,8|16|32},4,1);
    sequence("~D,DF,F,a+b",(int[]){2,10,8,8|16},4,0);
    sequence("F,D,DF,x",(int[]){8,2,10,10|128},4,1);
    sequence("~3B,F,a",(int[]){4,4,4,8,24},5,1);
    sequence("~3B,F,a",(int[]){4,4,8,24},4,0);
    sequence("~a",(int[]){16,0},2,1);
    sequence("D,DF,F,D,DF,F,z",(int[]){2,10,8,2,10,8,520},7,1);
    sequence("D,DB,B,b",(int[]){2,6,4,36},4,1);
    assert(!cmd_compile(p->cmd.commands,"~99999F,b",15,1));
    sequence("~D,DF,F,a+b",(int[]){2,10,8|16|32},3,1);
    sequence("F,F",(int[]){8,8},2,0);
    sequence("F,F",(int[]){8,0,8},3,1);
    sequence("a,a",(int[]){16,16},2,0);
    sequence("/$D,b",(int[]){10|32},1,1);
    sequence("~D,DF,F,a",(int[]){2,10,8,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,0,16},24,0);
    FILE *f=tmpfile();
    assert(f);
    fputs("[Remap]\na=b\nb=x\n[Command]\nname=\"remap\"\ncommand=B,a+b\nbuffer.time=1\n",f);
    memset(&p->cmd,0,sizeof p->cmd);
    command_file(f,&p->cmd);fclose(f);
    assert(!strcmp(p->cmd.commands[0].text,"B,b+x"));
    cmd_tick(&p->cmd,4,1);
    cmd_tick(&p->cmd,4|32|128,1);
    for(int t=0;t<8;t++) cmd_tick(&p->cmd,0,1);
    assert(!p->cmd.commands[0].active);
    cmd_update(&p->cmd,0);
    assert(p->cmd.commands[0].active);
    cmd_update(&p->cmd,0);
    assert(!p->cmd.commands[0].active);
    f=tmpfile();
    assert(f);
    fputs("[Defaults]\ncommand.time=12\ncommand.buffer.time=2\n"
          "[Command]\nname=\"test\"\ncommand=~D, DF, F, a+b\n"
          "[StateDef -1]\n[State -1, activation]\ntype=ChangeState\nvalue=2020\n"
          "triggerall=command=\"test\"\ntriggerall=power>=500\n"
          "trigger1=ctrl || movehit\ntrigger1=statetype != A\ntrigger2=movehit\n",f);
    memset(&p->cmd,0,sizeof p->cmd);
    command_file(f,&p->cmd);script_file(f,p,1);fclose(f);
    assert(p->cmd.used==2 && p->cmd.commands[0].time==12);
    p->cmd.vars[2]=7;
    assert(vm_test(p,0,"var(2)+3*2=13&&(life=0||power>500)"));
    assert(!vm_test(p,0,"1/0") && !vm_test(p,0,"!unknown") && !vm_test(p,0,"2*9999999"));
    assert(vm_test(p,0,"ifelse(var(2)=[7,10),abs(-4),0)=4"));
    assert(vm_test(p,0,"7!=(7,11]&&6=(2+1)*2&&3=min(4,max(2,3))"));
    assert(vm_test(p,0,"!numpartner||numpartner&&(sysvar(4)!=[8,9])"));
    assert(!vm_test(p,0,"7=(7,10]") && !vm_test(p,0,"1=[1,2") && !vm_test(p,0,"!sysvar(7)"));
    assert(!vm_test(p,0,"ifelse(1,1,unknown)") && !vm_test(p,0,"ifelse(1,9)"));
    for(int dir=-1;dir<=1;dir+=2) {
        p->state=IDLE;p->power=499;p->book.current=0;
        int forward=dir>0?RIGHT:LEFT;
        cmd_sample(p,0,dir);cmd_sample(p,DOWN,dir);cmd_sample(p,DOWN|forward,dir);
        cmd_sample(p,forward,dir);cmd_sample(p,forward|OK|RANDOM,dir);
        assert(p->cmd.commands[0].active==2);
        MugenRule *rule=p->cmd.rules;
        assert(rule->target==2020 && rule->cost==500 && !vm_test(p,0,rule->conditions));
        p->power=500;
        p->y=-10;assert(!vm_test(p,0,rule->conditions));p->y=0;
        assert(vm_test(p,0,rule->conditions));
        p->book.count=1;
        p->book.list[0]=(Technique){.key=34,.id=2020,.cost=500,.duration=10,.count=1};
        rule->slot=0;rule->tech=1;
        assert(cmd_dispatch(p,dir)==1 && p->book.current==1 && !p->power);
    }
    p->book.list[0].part[0]=(Part){.kind=ASSIST,.id=700};
    p->book.freeShot[0]=(struct FreeShot){.move=1};
    assert(vm_test(p,0,"numhelper=1&&numhelper(700)=1&&numhelper(701)=0"));
    assert(vm_test(p+1,0,"numhelper(700)=0"));
    p->book.freeShot[0].move=0;
    assert(vm_test(p,0,"numhelper=0"));
    puts("CMD timing, charge, release, simultaneous buttons, mirrored inputs and trigger groups OK");
    f=tmpfile();assert(f);
    fputs("[Command]\nname=a\ncommand=a\n[Command]\nname=b\ncommand=b\n"
          "[Statedef -1]\n[State -1, Split]\ntype=ChangeState\nvalue=ifelse(statetype=A,600,200)\n"
          "triggerall=command=\"a\" || command=\"b\"\ntrigger1=ctrl\n",f);
    memset(&p->cmd,0,sizeof p->cmd);p->book.current=0;action(p,IDLE);
    command_file(f,&p->cmd);script_file(f,p,1);fclose(f);
    assert(p->cmd.used==4);
    for(int i=0;i<2;i++) for(int air=0;air<2;air++) {
        p->y=-100*air;
        cmd_sample(p,0,1);cmd_sample(p,i?RANDOM:OK,1);
        MugenRule *rule=p->cmd.rules+2*i;
        assert(rule->target==600 && rule[1].target==200);
        assert(vm_test(p,0,rule->conditions)==air && vm_test(p,0,rule[1].conditions)==!air);
    }
    p->y=0;
    puts("Intervals, conditionals, alternative CMD buttons and split air/ground targets OK");
    int el;
    assert(literal_tick("&(animelem=3)",&el)==0 && el==3);
    assert(literal_tick("&(time=9)",&el)==9 && !el);
    assert(literal_tick("&(time=0)&&(var(2))",&el)<0);
    assert(literal_tick("&(time=500)",&el)<0);
    f=tmpfile();assert(f);
    fputs("[Statedef 99001]\nanim=511\n"
          "[State 99001,1]\ntype=PlaySnd\ntrigger1=Time = 3\nvalue=S3,9\n"
          "[State 99001,2]\ntype=PlaySnd\ntrigger1=AnimElem=4\nvalue=2,1\n"
          "[State 99001,3]\ntype=HitDef\ntrigger1=AnimElem=2\npausetime=3,11\ndamage=8\n",f);
    rewind(f);
    int before=raw.events;
    script_file(f,p,0);fclose(f);
    RawState *extra=raw_state(99001);
    assert(extra && extra->pause==3 && extra->targetPause==11 && extra->firstElement==2);
    assert(raw.events==before+2 && raw.play[before].tick==3 && raw.play[before+1].element==4);
    f=tmpfile();assert(f);
    fputs("[Statedef 99002]\nanim=512\n[State 99002,1]\ntype=LifeAdd\ntrigger1=time=46\nvalue=LifeMax/5\n"
          "[State 99002,2]\ntype=ChangeState\ntrigger1=time=90\nvalue=0\n"
          "[Statedef 99003]\nanim=512\n[State 99003,1]\ntype=LifeAdd\ntriggerall=var(2)\ntrigger1=time=46\nvalue=500\n",f);
    rewind(f);script_file(f,p,0);fclose(f);
    assert(raw_state(99002)->heal==5 && !raw_state(99003)->heal);
    f=tmpfile();assert(f);
    fputs("[Begin Action 512]\n-1,0,0,0,30\n",f);rewind(f);
    raw.used=1;memset(&p->book,0,sizeof p->book);
    assert(direct_technique(p,f,4,1000,raw_state(99002)));fclose(f);
    action(p,IDLE);game.life=1000;p->hp=700;p->power=1000;
    assert(start_tech(p,4,1)==1);
    for(int i=1;i<=90;i++) {
        advance_tech(p);
        assert(p->hp==(i<46?700:900));
    }
    assert(!p->book.current && !p->power);
    f=tmpfile();assert(f);
    fputs("[Statedef 99004]\nanim=514\n[State 99004,1]\ntype=HitDef\ntrigger1=TimeMod=4,1\ndamage=12,3\n"
          "[Statedef 99005]\nanim=514\n[State 99005,1]\ntype=HitDef\ntrigger1=AnimElem=1 || AnimElem=3\ntrigger2=AnimElem=5\ndamage=8\n"
          "[Statedef 99006]\nanim=514\n[State 99006,1]\ntype=HitDef\ntriggerall=var(2)\ntrigger1=TimeMod=4,1\ndamage=12\n",f);
    rewind(f);script_file(f,p,0);fclose(f);
    assert(raw_state(99004)->hitPeriod==4 && raw_state(99004)->firstHit==1);
    assert(raw_state(99005)->hitElements==21 && !raw_state(99006)->hitPeriod);
    f=tmpfile();assert(f);fputs("[Begin Action 514]\nClsn1Default: 1\nClsn1[0]=-3,-3,3,3\n",f);
    for(int j=0;j<5;j++) fputs("-1,0,0,0,3\n",f);
    rewind(f);
    int bytes=p->book.size;
    assert(direct_technique(p,f,5,500,raw_state(99004)));
    assert(direct_technique(p,f,6,500,raw_state(99005)));fclose(f);
    assert(p->book.size==bytes+2*5*56); // reused pixels from the preceding clip
    Part *repeated=&p->book.list[1].part[0],*multi=&p->book.list[2].part[0];
    assert(!direct_window(repeated,0,0) && direct_window(repeated,4,1)==1 && direct_window(repeated,5,1)==2);
    assert(direct_window(multi,4,1)==1 && direct_window(multi,7,2)==3 && direct_window(multi,12,4)==5);
    Actor *defender=p+1;
    defender->frames[0].nh=1;defender->frames[0].hurt[0]=(Rect){-1,-1,1,1};
    defender->dir=-1;p->motion.sx=p->motion.sy=1000;
    defender->motion.sx=defender->motion.sy=1000;
    for(int i=0;i<2;i++) {
        p->power=500;
        assert(start_tech(p,5+i,1)==1);
        int strikes=0;
        for(int t=0;t<15;t++) {
            int recoil=0;
            defender->x=t<4?100:0;
            int damage=tech_contact(p,defender,&recoil);
            assert(damage==(i?(t==4 || t==6 || t==12?8:0):(t==4 || t==5 || t==9 || t==13?12:0)));
            strikes+=!!damage;
            advance_tech(p);
        }
        assert(strikes==4-i && !p->book.current);
    }
    before=raw.events;
    f=tmpfile();assert(f);
    fputs("[Statedef 99007]\nanim=514\n[State 99007,1]\ntype=PlaySnd\nvalue=S5,51\n"
          "triggerall=time < 200\ntrigger1=TimeMod=30,0\n"
          "[State 99007,2]\ntype=PlaySnd\nvalue=S2,6\ntrigger1=time=100\ntrigger2=time=150\ntrigger3=time=200\ntrigger4=time=200\n"
          "[State 99007,3]\ntype=PlaySnd\nvalue=S1,1\ntrigger1=time=30\ntrigger2=var(1)\n",f);
    rewind(f);script_file(f,p,0);fclose(f);
    assert(raw.events==before+10);
    for(int i=0;i<10;i++) assert(raw.play[before+i].tick==(i<7?30*i:100+50*(i-7)));
    puts("PlaySnd TimeMod, alternate triggers and duplicate trigger rejection OK");
    puts("Direct TimeMod, multiple AIR activations, literal conditions and shared pixels OK");
    puts("Direct timed LifeAdd and conditional rejection OK");
    puts("Timed PlaySnd, AIR element triggers and asymmetric HitDef pause OK");
    memset(&raw,0,sizeof raw);memset(p,0,sizeof *p);
    f=tmpfile();assert(f);
    fputs("[Statedef 190]\nanim=190\n[Statedef 191]\nanim=15000\n"
          "[State 191, alt]\ntype=VarSet\nv=13\nvalue=1\ntrigger1=time=0\n"
          "[Statedef -3]\n[State -3, setup]\ntype=VarSet\ntrigger1=1\nv=14\nvalue=1\n"
          "[State -3, outfit]\ntype=VarSet\ntrigger1=var(14)=1\nv=11\n"
          "value=0+ifelse(var(2)=1&&var(14)=0,15000,ifelse(var(2)=0&&var(14)=1,2000,ifelse(var(2)=1&&var(14)=1,23000,0)))\n"
          "[Statedef 20]\n[State 20,back]\ntype=ChangeAnim\nvalue=21+var(11)\n",f);
    rewind(f);script_file(f,p,0);fclose(f);
    initial_form(p);
    assert(initial_intro()==190 && !p->cmd.vars[13] && initial_pose(p,21)==2021);
    int offset=123;
    assert(!vm_initial_value(p,0,"ifelse(1,4,unimplemented)",&offset) && offset==123);
    assert(!vm_initial_value(p,0,"ifelse(1,-1,0)",&offset) && offset==123);
    puts("Primary intro, nested costume offsets and rejected invalid expressions OK");
}
