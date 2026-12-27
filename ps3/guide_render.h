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
            // A held direction and a button often occupy different triggerall
            // lines. Show both and use the attack's label, not just "holddown".
            const MugenCommand *part[2]={c,NULL};
            const char *other=strstr(r->conditions,"command=\"");
            if(other && !strstr(r->conditions,"||")) {
                other=strstr(other+9,"command=\"");
                if(other) for(int k=0;k<a->cmd.count;k++) {
                    const MugenCommand *m=a->cmd.commands+k;
                    size_t n=strlen(m->name);
                    if(!strncmp(other+9,m->name,n) && other[9+n]=='"') {part[1]=m;break;}
                }
            }
            char input[96]={0};
            for(int j=0;j<2 && part[j];j++) {
                if(j) strcat(input," + ");
                for(const char *p=part[j]->text;*p && strlen(input)<74;p++) {
                    const char *buttonKey=strchr(keys,*p);
                    size_t n=strlen(input);
                    if(buttonKey || *p=='s') snprintf(input+n,sizeof input-n,"%s",buttonKey?pad_name(m,side,buttonKey-keys):"R3");
                    else input[n]=*p;
                }
            }
            label(338,y,INK,"CMD  %.18s   #%d   energia >= %d",part[1]?part[1]->name:c->name,r->target,r->cost);
            label(338,y+27,0x8b2923,"%.47s",input);
            label(338,y+54,INK,"%.47s",r->conditions);
            return;
        }
        return;
    }
    for(int j=0;j<6;j++) {
        int slot=guide_slot(a,j%3,j/3);
        if(slot<0 || index--) continue;
        label(338,y,INK,"Ataque #%d  /  %s",a->motion.attack[slot],j>=3?"no ar":"no solo");
        label(338,y+32,0x8b2923,"%s",pad_name(m,side,j%3));
        return;
    }
    for(int i=0;i<a->book.count;i++) {
        const Technique *t=a->book.list+i;
        int k=t->key;
        if((k>=MIST_FORWARD && k<RIDE_CHARGE) || (k>11 && k<=24) || index--) continue;
        if(k>=RIDE_CHARGE) {
            label(338,y,INK,"Gamaken  /  #%d   energia %d",t->id,t->cost);
            if(k==RIDE_CHARGE) {
                label(338,y+27,0x8b2923,"Segure R3 ou %s",buttons[m->cfg.map[side][7]]);
                label(338,y+54,INK,"Carga montado  /  ate 3000");
            } else {
                int button=k-RIDE_FLAME;
                label(338,y+27,0x8b2923,"D, DF, F + %s",pad_name(m,side,button));
                label(338,y+54,INK,"Montado  /  CMD %d quadros",a->cmd.commands[button].time);
            }
            return;
        }
        int repeat=k>24;
        if(repeat) k-=24;
        int debit=t->cost;
        for(int j=0;j<t->count;j++) if(t->part[j].kind==EVENT_TRACK && t->part[j].near==ENTRY_POWER_OP)
            debit-=t->part[j].x;
        const char *title=a->titles[i][0]?a->titles[i]:"Estado";
        if(debit==t->cost) label(338,y,INK,"#%d  %.24s   energia %d",t->id,title,t->cost);
        else label(338,y,INK,"#%d %.17s min %d usa %d",t->id,title,t->cost,debit);
        if(k>=1 && k<=9) {
            const MugenCommand *c=k<=a->cmd.baseMotions?a->cmd.commands+k-1:NULL;
            if(c) {
                const char *end=strrchr(c->text,',');
                label(338,y+27,0x8b2923,"%.*s + %s%s",(int)(end-c->text),c->text,
                      end[1]=='/'?"segurar ":"",pad_name(m,side,(k-1)%3));
                label(338,y+54,INK,"CMD  /  %d quadros%s",c->time,repeat?"  /  clones ativos":"");
            } else {
                label(338,y+27,0x8b2923,"%s %s",k<4?"D, DF, F +":k<7?"D, DB, B +":"D +",pad_name(m,side,(k-1)%3));
                int follow=0;
                if(template_index_for_guide(t)) {
                    label(338,y+54,INK,"R3 no ar / D + R3 para descer");
                    follow=1;
                }
                for(int j=0;j<t->count;j++) {
                    const Part *e=t->part+j;
                    if(e->kind==EVENT_TRACK && e->near==MIST_OP) {
                        label(338,y+54,INK,"Nevoa / F,F ou B,B / %d quadros",e->far);
                        follow=1;
                    }
                    if(e->kind==EVENT_TRACK && e->near==HELD_FINISH_OP) {
                        label(338,y+54,INK,"Manter no acerto / %d-%d / +%d",e->start,e->far-1,e->x);
                        follow=1;
                    }
                }
                if(!follow) label(338,y+54,INK,"%s",repeat?"Repetir com clones ativos":"Atalho do port  /  no solo");
            }
        } else if(k==10 || k==11) {
            int buttonIndex=k==11 || a->fighter==110?6:i==0?0:i==2?1:i==4?2:6;
            label(338,y+32,0x8b2923,"D + %s  /  %s",pad_name(m,side,buttonIndex),k==11?"Voltar":"Transformar");
        }
        return;
    }
    for(int b=0;b<3;b++) for(int j=0;j<3;j++) {
        int k=guide_slot(a,b,0);
        if(k<0) continue;
        int to=(a->motion.script[k].link[j]&255)-1;
        if(to<0 || index--) continue;
        label(338,y,INK,"Rota prevista  #%d > #%d",a->motion.attack[k],to<13?a->motion.attack[to]:0);
        label(338,y+32,0x8b2923,"%s > %s  /  no contato",pad_name(m,side,b),pad_name(m,side,j));
        return;
    }
    for(int i=0;i<a->book.count;i++) {
        const Technique *t=a->book.list+i;
        if(t->events) for(int k=0;k<t->count;k++) {
            const Part *e=t->part+k;
            if(e->kind!=EVENT_TRACK || e->near!=AIR_CANCEL_OP || index--) continue;
            label(338,y,INK,"Combo aereo  #%d > #%d",t->id,e->far);
            label(338,y+27,0x8b2923,"%s  /  se acertar",pad_name(m,side,e->x));
            label(338,y+54,INK,"Somente no quadro %d",e->start);
            return;
        }
    }
    for(int j=0;j<a->book.routeCount;j++) {
        const unsigned char *r=a->book.routes[j];
        if(!guide_chain(&a->book,r) || index--) continue;
        if(!r[0] && !r[1]) label(338,y,INK,"Inicio CMD  #%d",r[2]*256+r[3]);
        else label(338,y,INK,"Combo CNS  #%d > #%d",r[0]*256+r[1],r[2]*256+r[3]);
        const char *condition=r[7]==1?"se acertar":r[7]==2?"na defesa":"acerto ou defesa";
        if(r[7]==4) condition="apos o auxiliar";
        if(!r[0] && !r[1]) condition=r[7]?"no ar":"no solo";
        char input[48]={0};
        for(int k=0;k<3;k++) if(r[6]&(1<<k)) {
            size_t used=strlen(input);
            snprintf(input+used,sizeof input-used,"%s%s",used?" ou ":"",pad_name(m,side,k));
        }
        label(338,y+27,0x8b2923,"%s  /  %s",input,condition);
        if(r[4] || r[5]) label(338,y+54,INK,"Helper #%d   a partir de %d",r[4]*256+r[5],r[8]);
        else if(r[8]) label(338,y+54,INK,"A partir do quadro %d",r[8]);
        return;
    }
}
static void show_guide(const Menu *m) {
    int side=game.guideSide;
    Actor *a=game.p+side;
    paper("LISTA DE GOLPES");
    label(338,158,INK,"P%d   %d/%d    D baixo   F frente   B tras",side+1,game.guidePage+1,guide_pages(a));
    for(int j=0;j<GUIDE_ROWS;j++) guide_line(m,side,game.guidePage*GUIDE_ROWS+j,200+j*89);
    if(!guide_count(a)) label(-1,295,INK,"Sem comandos confirmados");
    label(338,583,WHITE,"Cima/baixo pagina   Lado P1/P2   %s sai",buttons[m->cfg.map[game.pauseOwner][1]]);
}
