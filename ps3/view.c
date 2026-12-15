#include "view.h"
#include "fight.h"
#include <zlib.h>
#include "paths.h"
#include <stdio.h>
#include <stdarg.h>
#include <stdlib.h>
#include <string.h>
#include <math.h>

typedef uint32_t Pixel;
typedef struct { int x,y,w,h; Pixel *image; } Sprite;
enum { FW=374,FH=636, INK=0x09162b, PANEL=0x152d4b, WHITE=0xffffff,
       GOLD=0xffd139, AQUA=0x6becff, PINK=0xff6363 };
static Pixel (*screen)[W], background[H][W],face[2][FH][FW];
static unsigned char glyph[95][30][15],mask[H][W],overlay[H][W];
static Sprite art[7];
static gzFile intro,motion,reveal,sequence;
static unsigned remaining;
static int cached=-1, portraits[2]={-1,-1};
static char names[135][64],stages[29][64];

static int read_all(gzFile f,void *dst,size_t n) {
    return f && gzread(f,dst,n)==(int)n;
}
static Pixel blend(Pixel,Pixel,unsigned);
static void label(int,int,Pixel,const char *,...);
static Pixel frameArt[1280*164],lifeBar[4][430*12],powerBar[2][115*8];
static Pixel digits[11][38*40],levels[10][25*23];
typedef struct { unsigned at,len,rgba; } Run;
typedef struct { int off,count,width,x,y,ticks,fade; } Notice;
static Notice notices[2][64];
static unsigned counts[2];
static Run *runs;
static int load_notices(gzFile f) {
    unsigned bytes;
    for(int i=0;i<2;i++) {
        if(!read_all(f,counts+i,4)||counts[i]>64||!counts[i]||
           !read_all(f,notices[i],counts[i]*sizeof(Notice))) return 0;
    }
    if(!read_all(f,&bytes,4)||bytes>20*1024*1024||bytes%sizeof(Run)) return 0;
    runs=malloc(bytes);
    if(!runs||!read_all(f,runs,bytes)) return 0;
    for(int i=0;i<2;i++) for(unsigned j=0;j<counts[i];j++) {
        Notice n=notices[i][j];
        if(n.off<0||n.count<0||n.off>bytes/sizeof(Run)||n.count>bytes/sizeof(Run)-n.off||
           n.width<=0||n.width>W||n.ticks<=0) return 0;
    }
    return 1;
}
static void announce(int id,int tick) {
    for(unsigned i=0;i<counts[id];i++) {
        Notice n=notices[id][i];
        if(tick>=n.ticks) {tick-=n.ticks;continue;}
        int opacity=n.fade?255*(n.ticks-tick)/n.ticks:255;
        if(i+1==counts[id]) return;
        if(id==0 && i==9) n.y-=21*tick/n.ticks;
        for(int j=0;j<n.count;j++) {
            Run r=runs[n.off+j];
            int x=r.at%n.width,y=n.y+r.at/n.width;
            unsigned alpha=(r.rgba&255)*opacity/255;
            if(r.len>W*H) continue;
            for(unsigned k=0;k<r.len;k++) {
                if((unsigned)y<H && (unsigned)(n.x+x)<W) {
                    Pixel *p=&screen[y][n.x+x];
                    *p=blend(*p,r.rgba>>8,alpha);
                }
                if(++x==n.width) {x=0;y++;}
            }
        }
        return;
    }
}
static int load_hud(void) {
    gzFile f=gzopen(ROOT "hud.gz","rb");
    if(!f) return 0;
    int ok=read_all(f,frameArt,sizeof frameArt) && read_all(f,lifeBar,sizeof lifeBar)
        && read_all(f,powerBar,sizeof powerBar) && read_all(f,digits,sizeof digits)
        && read_all(f,levels,sizeof levels) && load_notices(f);
    gzclose(f);
    return ok;
}
// RGBA layers in the 1280x720 coordinate space of fightHD.def.
static void layer(const Pixel *src,int x,int y,int w,int h,int begin,int end) {
    for(int row=0;row<h;row++,src+=w) {
        Pixel *line=screen[y+row]+x;
        for(int i=begin;i<end;i++) {
            unsigned a=src[i]&255;
            if(a) line[i]=blend(line[i],src[i]>>8,a);
        }
    }
}
static void hud(void) {
    layer(frameArt,0,0,1280,164,0,1280);
    for(int i=0;i<2;i++) {
        Actor *p=game.p+i;
        for(int mid=1;mid>=0;mid--) {
            int w=430*(mid?p->trail:p->hp)/game.life;
            layer(lifeBar[i+2*mid],i?722:128,85,430,12,i?0:430-w,i?w:430);
        }
        int w=p->power==9000?115:115*(p->power%1000)/1000;
        layer(powerBar[i],i?1043:122,112,115,8,i?115-w:0,i?115:w);
        layer(levels[p->power/1000],i?965:290,108,25,23,0,25);
        int end=292;
        while(end>1) {
            int a=0;
            for(int j=0;j<14;j++) a|=p->name[j*292+end-1]&255;
            if(a) break;
            end--;
        }
        layer(p->name,i?1252-end:28,142,292,14,0,end);
    }
    int t=(game.time+59)/60;
    if(!t) layer(digits[10],621,86,38,40,0,38);
    else {
        int n=t>=100?3:2;
        for(int j=0;j<n;j++,t/=10) layer(digits[t%10],621+13*(n-1)-26*j,86,38,40,0,38);
    }
    if(game.over) announce(1,game.endTick);
    else if(game.paused) label(-1,345,WHITE,"PAUSA");
    else if(game.delay) announce(0,INTRO_TICKS-game.delay);
}

int init_view(void) {
    if(!load_hud()) return 0;
    intro=gzopen(ROOT "intro.bin","rb");
    reveal=gzopen(ROOT "reveal.bin","rb");
    sequence=intro;
    motion=gzopen(ROOT "motion.bin","rb");
    if(!reveal || !read_all(sequence,&remaining,4) || remaining>100 ||
       !read_all(motion,mask,sizeof mask)) return 0;
    gzFile f=gzopen(ROOT "letters.bin","rb");
    if(!read_all(f,glyph,sizeof glyph)) return 0;
    gzclose(f);
    f=gzopen(ROOT "names.bin","rb");
    if(!read_all(f,names,sizeof names) || !read_all(f,stages,sizeof stages)) return 0;
    gzclose(f);
    gzseek(motion,sizeof mask*12,SEEK_SET);
    for(int i=0;i<7;i++) {
        Sprite *s=art+i;
        if(!read_all(motion,s,16) || s->w<=0 || s->w>W || s->h<=0 || s->h>H) return 0;
        size_t n=4*s->w*s->h;
        s->image=malloc(n);
        if(!s->image || !read_all(motion,s->image,n)) return 0;
    }
    return 1;
}
void close_view(void) {
    free(runs);
    for(int i=0;i<7;i++) free(art[i].image);
    gzclose(reveal);gzclose(intro);gzclose(motion);
}
int start_reveal(void) {
    sequence=reveal;
    gzrewind(sequence);
    cached=-1;
    memset(background,0,sizeof background);
    return read_all(sequence,&remaining,4) && remaining<=100;
}
int animate_intro(Pixel *dst) {
    if(!remaining) return 0;
    unsigned n;
    if(!read_all(sequence,&n,4) || n>W*H) return 0;
    for(unsigned i=0;i<n;i++) {
        unsigned off,len;
        if(!read_all(sequence,&off,4)||!read_all(sequence,&len,4)||off>=W*H||len>W*H-off) return 0;
        if(!read_all(sequence,((Pixel *)background)+off,len*4)) return 0;
    }
    memcpy(dst,background,sizeof background);
    remaining--;
    return 1;
}
static Pixel blend(Pixel a,Pixel b,unsigned alpha) {
    if(!alpha) return a;
    if(alpha>=255) return b;
    unsigned inv=256-alpha;
    return ((((a&0xff00ff)*inv+(b&0xff00ff)*alpha)>>8)&0xff00ff) |
           ((((a&0xff00)*inv+(b&0xff00)*alpha)>>8)&0xff00);
}
static void box(int x,int y,int w,int h,Pixel c) {
    for(int i=y;i<y+h && i<H;i++) for(int j=x;j<x+w && j<W;j++)
        if(i>=0 && j>=0) screen[i][j]=c;
}
static void label(int x,int y,Pixel c,const char *fmt,...) {
    char buf[128];
    va_list args; va_start(args,fmt);
    vsnprintf(buf,sizeof buf,fmt,args);va_end(args);
    if(x<0) x=(W-15*(int)strlen(buf))/2;
    for(const char *p=buf;*p;p++,x+=15) {
        int k=*p-32;
        if(k<0 || k>=95) continue;
        for(int r=0;r<30;r++) for(int j=0;j<15;j++) {
            if((unsigned)(y+r)>=H || (unsigned)(x+j)>=W) continue;
            Pixel *pixel=&screen[y+r][x+j];
            *pixel=blend(*pixel,c,glyph[k][r][j]);
        }
    }
}
static void footer(const char *hint) {
    box(0,676,W,44,INK);label(-1,684,WHITE,"%s",hint);
}
static void banner(const char *title) {
    box(0,0,W,54,INK);box(0,51,W,3,GOLD);label(-1,10,GOLD,"%s",title);
}
static void scroll(int index,int offset,int dy) {
    Sprite *s=art+index;
    int span=index==4?s->w:W;
    int x0=((s->x+offset)%span+span)%span;
    for(int y=0;y<s->h;y++) {
        int row=y+s->y+dy;
        if((unsigned)row>=H) continue;
        for(int j=0;j<s->w;j++) {
            Pixel p=s->image[y*s->w+j];
            if(!(p>>24)) continue;
            for(int x=(x0+j)%span;x<W;x+=span) {
                if(overlay[row][x] || (index!=4 && mask[row][x])) continue;
                screen[row][x]=blend(screen[row][x],p,p>>24);
            }
        }
    }
}
static void gear(int index,int cx,int angle,int period,int scale) {
    Sprite *s=art+index;
    double theta=angle*6.283185307/period;
    int co=cos(theta)*1024*scale,si=sin(theta)*1024*scale;
    int radius=190/scale;
    for(int y=-radius;y<=radius;y++) for(int x=-radius;x<=radius;x++) {
        if((unsigned)(cx+x)>=W) continue;
        int u=((co*x-si*y)>>10)+s->w/2,v=((si*x+co*y)>>10)+s->h/2;
        if((unsigned)u>=(unsigned)s->w || (unsigned)v>=(unsigned)s->h) continue;
        Pixel p=s->image[v*s->w+u];
        Pixel *dst=&screen[210+y][cx+x];
        *dst=blend(*dst,p,p>>24);
    }
}
static void hints(const Menu *m, int player) {
    const uint8_t *b=m->cfg.map[player];
    char text[120];
    snprintf(text,sizeof text,"%s  Confirmar     %s  Voltar     %s  Sortear     %s  Ajuda",
            buttons[b[0]],buttons[b[1]],buttons[b[2]],buttons[b[3]]);
    footer(text);
}
static void options(const Menu *m,int sound_ok) {
    const uint8_t *v=m->cfg.value;
    static const char *repeat[]={"Lenta","Normal","Rapida"};
    char values[MAP1][20];
    for(int i=0;i<MAP1;i++) snprintf(values[i],20,"%s",v[i]?"Sim":"Nao");
    snprintf(values[DIFF],20,"%d / 8",v[DIFF]+1);
    snprintf(values[LIFE],20,"%d%%",30+10*v[LIFE]);
    snprintf(values[TIME],20,"%d",v[TIME]==11?999:v[TIME]==10?99:10*v[TIME]);
    if(!v[TIME]) strcpy(values[TIME],"Infinito");
    snprintf(values[SPEED],20,"%+d",v[SPEED]-9);
    snprintf(values[VS_LIFE],20,"%d%%",v[VS_LIFE]*10+50);
    for(int i=MASTER;i<=EFFECT;i++) snprintf(values[i],20,"%d%%",5*v[i]);
    strcpy(values[REPEAT],repeat[v[REPEAT]]);
    banner("OPCOES    /    SISTEMA E CONTROLES");
    for(int i=0;i<=RETURN;i++) {
        int x=34+613*(i/10),y=110+47*(i%10);
        int selected=i==m->row;
        box(x,y,597,43,selected?GOLD:PANEL);
        label(x+12,y+6,selected?INK:WHITE,"%s",setting_names[i]);
        if(i<MAP1) label(x+420,y+6,selected?INK:AQUA,"< %s >",values[i]);
        else label(x+547,y+6,selected?INK:AQUA,">");
    }
    box(34,593,1210,55,INK);
    const char *hint=m->row<=LOSE?"Vida, tempo, velocidade e CPU aplicados na luta.":
        "Use Salvar para manter os ajustes ao sair.";
    if(!sound_ok && m->row>=SOUND && m->row<=EFFECT) hint="Saida de audio indisponivel";
    if(m->status) hint=m->status==1?"Padroes restaurados":m->status==2?"Configuracao salva":
        m->status==3?"Configuracao carregada":"Erro ao salvar ou carregar";
    label(-1,604,AQUA,"%s",hint);
    footer("Cima/Baixo  Navegar    Esquerda/Direita  Alterar    L2/R2  Coluna    O  Voltar");
}
static const char *types[]={"Individual","Simultaneo","Revezamento"};
static const char *dummy[]={"Parado","Guarda","CPU","Controle 2"};
static void rules(const Menu *m) {
    banner(modes[m->mode]);box(220,190,840,318,INK);
    if(m->mode==TRAINING || m->mode==WATCH) {
        label(-1,243,AQUA,m->mode==TRAINING?"COMPORTAMENTO DO ADVERSARIO":"CPU  VS  CPU");
        if(m->mode==TRAINING) label(-1,350,GOLD,"<  %s  >",dummy[m->training]);
        else label(-1,350,GOLD,"<  Nivel CPU  %d  >",1+m->watch);
    } else {
        label(-1,222,AQUA,"FORMACAO DAS EQUIPES");
        for(int i=0;i<2;i++) {
            box(251,294+i*72,778,54,m->row==i?GOLD:PANEL);
            label(-1,306+i*72,m->row==i?INK:WHITE,"Equipe %d    < %-12s >     %d lutador(es)",
                  i+1,types[m->team[i]],member_count(m,i));
        }
    }
    footer("Direcional  Alterar    L1/R1  Tamanho da equipe    X  Selecionar    O  Voltar");
}
static void selection(const Menu *m) {
    for(int i=0;i<2;i++) {
        if(m->screen==PICK && i>m->side) break;
        int active=m->screen==PICK && m->side==i;
        int n=m->filled[i],slot=active?m->cursor[i]:m->picks[i][n-1];
        if(slot<134) {
            if(portraits[i]!=slot) {
                char path[128];snprintf(path,sizeof path,ROOT "f%d.jpg",2*slot+i);
                portraits[i]=photo(path,&face[i][0][0],FW,FH)?slot:-1;
            }
            if(portraits[i]==slot) for(int y=0;y<FH;y++)
                memcpy(&screen[54+y][i?906:0],face[i][y],sizeof face[i][y]);
        }
        int x=391+57*(slot%9),y=72+35*(slot/9);
        Pixel c=i?AQUA:GOLD;
        box(x-4,y-4,51,4,c);box(x-4,y+21,51,4,c);
        box(x-4,y,4,21,c);box(x+43,y,4,21,c);
        if(n>1 || member_count(m,i)>1) {
            box(10+899*i,529,361,143,INK);
            for(int j=0;j<n;j++) label(16+899*i,534+j*33,c,"%d %.20s",j+1,names[m->picks[i][j]]);
        }
    }
    char msg[90];
    if(m->screen==PICK) {
        snprintf(msg,sizeof msg,"%s   /   EQUIPE %d   /   %d DE %d    -    %.30s",modes[m->mode],
                 1+m->side,1+m->filled[m->side],member_count(m,m->side),names[m->cursor[m->side]]);
        if(playable(m->cursor[m->side])) hints(m,control_owner(m));
        else footer("Animacao indisponivel. Escolha outro lutador.");
    } else if(m->screen==STAGE) {
        snprintf(msg,sizeof msg,"%s   /   ARENA   %02d DE 29",modes[m->mode],m->stage+1);
        footer("Direcional  Arena    Quadrado  Sortear    X  Confirmar    O  Voltar");
    } else return;
    if(m->status<0 && m->screen==STAGE) footer("Falha ao carregar a luta. O  Voltar");
    banner(msg);
    if(m->screen!=PICK) {
        box(375,602,530,61,INK);label(-1,617,GOLD,"< %.30s >",stages[m->stage]);
    }
}
static void controls(const Menu *m,const int *pads) {
    const char *actions[]={"Confirmar","Cancelar","Sortear","Ajuda","Anterior","Proximo","Salto -","Salto +"};
    box(237,93,806,534,INK);
    if(m->screen==MAPPING) {
        banner("MAPEAMENTO   /   ESQUERDA E DIREITA TROCAM DOIS BOTOES");
        label(-1,114,AQUA,"CONTROLE %d",1+m->player);
        for(int i=0;i<8;i++) {
            box(263,165+i*52,754,48,i==m->row?GOLD:PANEL);
            label(303,174+i*52,m->row==i?INK:WHITE,"%-28s < %-10s >",actions[i],
                  buttons[m->cfg.map[m->player][i]]);
        }
        footer("Cima/Baixo  Acao    Esquerda/Direita  Botao    Start  Voltar");
    } else if(m->screen==TEST_PAD) {
        banner("TESTE DOS DOIS CONTROLES");
        const char *keys[]={"Cima","Baixo","Esq","Dir","X","O","Quadrado","Triangulo",
                            "L1","R1","L2","R2","Start","Select","L3","R3"};
        for(int i=0;i<2;i++) {
            label(305+406*i,121,AQUA,"CONTROLE %d",i+1);
            for(int k=0;k<16;k++) {
                int active=pads[i]&(1<<k);
                int x=256+400*i+180*(k/8),y=176+52*(k%8);
                box(x,y,173,47,active?GOLD:PANEL);
                label(x+10,y+8,active?INK:WHITE,"%s",keys[k]);
            }
        }
        footer("Pressione os botoes    Select  Voltar");
    } else {
        banner("COMANDOS   /   MENU");
        for(int i=0;i<8;i++)
            label(265,127+i*51,WHITE,"%-15s   P1 %-10s    P2 %-10s",actions[i],
                buttons[m->cfg.map[0][i]],buttons[m->cfg.map[1][i]]);
        label(-1,536,GOLD,"Select  Opcoes      Start  Confirmar");
        label(-1,575,AQUA,"L3  Som      R3  Animacoes");
        footer("Qualquer botao para voltar");
    }
}
static void draw_actor(Actor *p) {
    Frame *r=p->frames+p->index;
    int s=p->scale;
    int left=p->x+(p->dir>0?r->x:-r->x-r->w)*s;
    int top=game.floor+p->y+r->y*s;
    const Pixel *pixels=p->pixels+r->offset/4;
    for(int y=0;y<r->h;y++) for(int x=0;x<r->w;x++) {
        Pixel c=pixels[y*r->w+((p->dir<0)^r->flip?r->w-1-x:x)];
        unsigned alpha=c&255;
        if(!alpha) continue;
        c=p->flash>5?WHITE:c>>8;
        for(int i=0;i<s;i++) {
            int dy=top+y*s+i;
            if((unsigned)dy>=H) continue;
            for(int j=0;j<s;j++) {
                int dx=left+x*s+j;
                if((unsigned)dx<W) screen[dy][dx]=blend(screen[dy][dx],c,alpha);
            }
        }
    }
}
static void battle(const Menu *m) {
    if(cached!=20+m->stage) {
        char file[128];
        snprintf(file,sizeof file,ROOT "s%d.jpg",m->stage);
        if(!photo(file,&background[0][0],W,H)) memset(background,0,sizeof background);
        cached=20+m->stage;
    }
    memcpy(screen,background,sizeof background);
    for(int i=0;i<2;i++) {
        for(int j=-7;j<=7;j++) for(int k=-60;k<=60;k++)
            if(k*k+70*j*j<3600) {
                Pixel *pixel=&screen[game.floor+j][game.p[i].x+k];
                *pixel=blend(*pixel,INK,123);
            }
    }
    for(int i=0;i<2;i++) draw_actor(game.p+i);
    hud();
}
void render(Pixel *dst,const Menu *m,unsigned tick,const int *pads,int sound_ok) {
    screen=(Pixel (*)[W])dst;
    if(m->screen==FIGHT) {battle(m);return;}
    int index=m->screen==HOME||m->screen==EXIT_CONFIRM?m->mode:
        (m->screen>=PICK && m->screen<=READY?12:11);
    if(index!=cached) {
        char path[128];snprintf(path,sizeof path,ROOT "t%d.gz",index);
        gzFile titles=gzopen(path,"rb");
        if(!read_all(titles,background,sizeof background)) memset(background,0,sizeof background);
        if(titles) gzclose(titles);
        if(index<11) {
            gzseek(motion,(index+1)*sizeof mask,SEEK_SET);
            read_all(motion,overlay,sizeof overlay);
        }
        cached=index;
    }
    memcpy(screen,background,sizeof background);
    int t=m->cfg.value[MOTION]?tick%128000:0;
    if(index==11 && !m->help && m->screen!=TEST_PAD && m->screen!=MAPPING) {
        gear(5,50,t,700,1);gear(5,1230,-t,700,1);
        gear(6,50,-t,300,2);gear(6,1230,t,300,2);
    }
    if(m->help || m->screen==MAPPING || m->screen==TEST_PAD) {controls(m,pads);return;}
    switch(m->screen) {
    case HOME:
        scroll(0,t*13/10,0);scroll(1,t*8/10,0);scroll(2,t,0);scroll(3,t*11/10,0);
        scroll(0,t*7/10,330);scroll(1,t*95/100,330);scroll(4,-t,0);
        hints(m,0);
        break;
    case EXIT_CONFIRM:
        box(270,247,740,213,INK);label(-1,288,GOLD,"SAIR DO JOGO?");
        label(-1,369,WHITE,"X  Confirmar      O  Cancelar");break;
    case SETTINGS:options(m,sound_ok);break;
    case RULES:rules(m);break;
    default:selection(m);break;
    }
}
