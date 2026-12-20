#pragma once
#include "move_guide.h"
static const char *pad_name(const Menu *m,int side,int n) {
    static const int slots[]={0,2,3,4,5,6,1};
    return buttons[m->cfg.map[side][slots[n]]];
}
static void guide_line(const Menu *m,int side,int index,int y) {
    const Actor *a=game.p+side;
    const char *keys="abcxyz";
    if(a->cmd.used) {
        for(int i=0;i<a->cmd.used;i++) {
            const MugenRule *r=a->cmd.rules+i;
            if(r->slot<0 || index--) continue;
            const MugenCommand *c=a->cmd.commands+r->command;
            char input[96]={0};
            for(const char *p=c->text;*p && strlen(input)<74;p++) {
                const char *buttonKey=strchr(keys,*p);
                size_t n=strlen(input);
                if(buttonKey || *p=='s') snprintf(input+n,sizeof input-n,"%s",buttonKey?pad_name(m,side,buttonKey-keys):"R3");
                else input[n]=*p;
            }
            label(192,y,INK,"CMD  %.24s   #%d   energia >= %d",c->name,r->target,r->cost);
            label(192,y+27,0x8b2923,"%.56s",input);
            label(192,y+54,INK,"%.56s",r->conditions);
            return;
        }
        return;
    }
    for(int j=0;j<13;j++) if(a->motion.attack[j]>0 && (j<3 || j>=10) && !index--) {
        label(192,y,INK,"Ataque #%d  /  %s",a->motion.attack[j],j>=10?"no ar":"no solo");
        label(192,y+32,0x8b2923,"%s",pad_name(m,side,j%10));
        return;
    }
    for(int i=0;i<a->book.count;i++) {
        const Technique *t=a->book.list+i;
        int k=t->key;
        if((k>11 && k<=24) || index--) continue;
        int repeat=k>24;
        if(repeat) k-=24;
        label(192,y,INK,"#%d  %.32s   energia %d",t->id,a->titles[i][0]?a->titles[i]:"Estado",t->cost);
        if(k>=1 && k<=9) {
            label(192,y+27,0x8b2923,"%s %s",k<4?"D, DF, F +":k<7?"D, DB, B +":"D +",pad_name(m,side,(k-1)%3));
            label(192,y+54,INK,"%s",repeat?"Repetir com clones ativos":"Atalho do port  /  no solo");
        } else if(k==10 || k==11) {
            int buttonIndex=k==11 || a->fighter==110?6:i==0?0:i==2?1:i==4?2:6;
            label(192,y+32,0x8b2923,"D + %s  /  %s",pad_name(m,side,buttonIndex),k==11?"Voltar":"Transformar");
        }
        return;
    }
    for(int k=0;k<3;k++) for(int j=0;j<3;j++) {
        int to=(a->motion.script[k].link[j]&255)-1;
        if(to<0 || index--) continue;
        label(192,y,INK,"Rota prevista  #%d > #%d",a->motion.attack[k],to<13?a->motion.attack[to]:0);
        label(192,y+32,0x8b2923,"%s > %s  /  no contato",pad_name(m,side,k),pad_name(m,side,j));
        return;
    }
}
static void show_guide(const Menu *m) {
    int side=game.guideSide;
    Actor *a=game.p+side;
    paper("LISTA DE GOLPES");
    label(192,158,INK,"P%d   %d/%d    D baixo   F frente   B tras",side+1,game.guidePage+1,guide_pages(a));
    for(int j=0;j<GUIDE_ROWS;j++) guide_line(m,side,game.guidePage*GUIDE_ROWS+j,200+j*89);
    if(!guide_count(a)) label(-1,295,INK,"Sem comandos confirmados");
    label(192,562,INK,"Cima/baixo: pagina   Lado: P1/P2   %s: voltar",buttons[m->cfg.map[game.pauseOwner][1]]);
}
