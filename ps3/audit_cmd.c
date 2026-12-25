// Offline diagnostic. Read a single unmodified CMD from stdin.
#include "fight.c"
int main(void) {
    Actor *p=game.p;
    FILE *f=tmpfile();
    if(!f) return 1;
    int c;
    while((c=getchar())!=EOF) if(fputc(c,f)==EOF) return 1;
    command_file(f,&p->cmd);
    script_file(f,p,1);
    fclose(f);
    int seen=0,parsed=0,ambiguous=0;
    for(int j=0;j<p->cmd.used;j++) {
        MugenRule *r=p->cmd.rules+j;
        Eval e={r->conditions,p,0,1,0,0,0};
        vm_expr(&e,0);
        if(e.ok && !*e.s) parsed++;
        else printf("UNRESOLVED\t%d\t%s\n",r->target,r->conditions);
    }
    for(int i=0;i<p->cmd.count;i++) {
        MugenCommand *m=p->cmd.commands+i;
        int links=0;
        for(int j=0;j<p->cmd.used;j++) if(p->cmd.rules[j].command==i) links++;
        if(links) seen++;
        if(links>1) ambiguous++;
        printf("CMD\t%s\t%s\t%d\t%d\t%d\n",m->name,m->text,m->time,m->buffer,links);
    }
    printf("SUMMARY\t%d\t%d\t%d\t%d\t%d\t%d\n",p->cmd.count,seen,ambiguous,p->cmd.used,parsed,p->cmd.skipped);
    return 0;
}
