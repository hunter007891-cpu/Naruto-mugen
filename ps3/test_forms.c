#include "fight.c"
#include <assert.h>
// Exercise original PC folders directly, bypassing the prepared profile cache.
int main(int argc,char **argv) {
    Actor *a=game.p,*q=a+1;
    game.life=1000;
    assert(argc==2 || argc==3);
    struct {const char *name;int idle,state,anim;} cases[]={
        {"G6_Naruto_Kid_1_Tail",15000,15200,15200},
        {"G6_Naruto_Kid",0,200,200},
        {"G6_Sasuke_Kid_CS2",15000,15200,15200},
        {"G6_Sasuke_Kid",0,200,200},
        {"G6_Sasuke_Hebi_CS2",15000,15200,15200},
        {"G6_Jiraiya_Sennin",15000,15200,15200},
        {"G6_Might_Guy_8_Gates",15000,15200,15200},
        {"G6_Naruto_4_Tails",15000,11200,11200},
        {"G6_Naruto_KCM2",15000,11200,11200},
        {"G6_Minato_Jonin",15000,200,15200},
        {"G6_Pain",0,200,200},
        {"G6_Obito_Rikudou",2000,2200,2200}
    };
    for(unsigned k=0;k<sizeof cases/sizeof cases[0];k++) {
        char path[512];
        const char *name=cases[k].name;
        snprintf(path,sizeof path,"%s/chars/%s/%s.def",argv[1],name,name);
        assert(raw_load(a,path,0));
        if(argc==3 && k<4) {
            const int slot[]={1,0,12,11};
            unsigned char row[480*4];
            snprintf(path,sizeof path,"%s/h%d.gz",argv[2],slot[k]);
            gzFile file=gzopen(path,"rb");assert(file);
            for(int y=0;y<138;y++) {
                assert(gzread(file,row,sizeof row)==sizeof row);
                for(int x=0;x<240;x++) {
                    unsigned actual=a->portrait[240*y+x],expected=network32(row+4*x);
                    assert(actual==expected || (!(actual&255) && !(expected&255)));
                }
            }
            gzclose(file);
        }
        int id=cases[k].state;
        if(!k) {
            assert(a->cmd.layer[REST].count==12 && a->cmd.layer[REST].prefix==48);
            assert(a->cmd.layer[STEP].count==4 && a->cmd.layer[REST+1].count);
        }
        if(k==1) assert(!a->cmd.layer[REST].count);
        // Pain.cns 191 enables torn clothes. The primary 190 never selects 191.
        if(!strcmp(name,"G6_Pain")) assert(initial_intro()==190 && !a->cmd.vars[13] && !a->cmd.vars[11]);
        printf("%s idle=%d walk=%d state=%d animation=%d\n",name,initial_pose(a,0),initial_pose(a,20),
               raw.start[0][0],raw_state(raw.start[0][0])->anim);
        assert(initial_pose(a,0)==cases[k].idle && initial_pose(a,20)==cases[k].idle+20);
        assert(raw.start[0][0]==id && raw_state(id)->anim==cases[k].anim);
        if(id!=2200) {
            assert(a->motion.attack[0]==id);
            if(id==15200 || id==11200) {
                for(int i=0;i<3;i++) {
                    action(a,IDLE);
                    cmd_sample(a,0,1);
                    cmd_sample(a,((int[]){OK,RANDOM,HELP})[i],1);
                    assert(cmd_dispatch(a,1));
                    int slot=move_index(a->state);
                    assert(slot>=0 && a->motion.attack[slot]==id+i*100);
                }
            }
        }
    }
    q->motion.sx=q->motion.sy=4000;
    q->frames[0].nh=1;q->frames[0].hurt[0]=(Rect){-4,-60,4,-50};
    for(int dir=-1;dir<=1;dir+=2) {
        game.hitstop=a->freeze=q->freeze=0;
        action(a,IDLE);
        a->x=640;q->x=a->x+dir*80;q->dir=-dir;
        cmd_sample(a,0,dir);cmd_sample(a,OK,dir);
        assert(cmd_dispatch(a,dir));
        Technique *m=tech_current(&a->book);
        assert(m && m->id==2200 && m->count==2 && !m->part[0].attack);
        Part *h=m->part+1;
        assert(h->id==2205 && h->active==5 && h->duration==10 && h->x==20 && h->y==-55);
        for(int t=0;t<12;t++) {
            int recoil=0;
            assert(vm_test(a,2200,"numhelper(2205)")==(t<10));
            int damage=tech_contact(a,q,&recoil);
            assert(damage==(t==5?20:0));
            if(t==5) assert(vm_test(a,2200,"(helper(2205),movehit)"));
            advance_tech(a);
        }
        while(a->book.current) advance_tech(a);
    }
    puts("Bound helper 2205 contact, both sides, exactly once at tick 5 OK");
}
