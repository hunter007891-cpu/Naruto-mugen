#include "view.h"
#include "air_color.h"
#include "camera.h"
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
static Pixel hunter[687][510];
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
static Pixel cursorArt[3][50*29],timer[99*99],tiles[29][199*53];
static struct {unsigned w; Pixel image[176*62];} combo[12];
static void draw_combo(int side,int n) {
    char digits[12];
    snprintf(digits,sizeof digits,"%d",n);
    int glyph[14]={11},count=1,total=0;
    for(int j=0;digits[j];j++) glyph[count++]=digits[j]-'0';
    glyph[count++]=10;
    for(int j=0;j<count;j++) total+=combo[glyph[j]].w-3;
    int x=side?1210-total:50;
    for(int j=0;j<count;j++) {
        int k=glyph[j],w=combo[k].w;
        layer(combo[k].image,x,208,w,62,0,w);
        x+=w-3;
    }
}
static void hud(void) {
    layer(game.p[0].portrait,0,0,240,138,0,240);
    layer(game.p[1].portrait,1040,0,240,138,0,240);
    int tick=game.ticks%420;
    int width=tick<300?99:abs(tick-360)*99/60;
    for(int y=0;y<99;y++) for(int x=0;x<width;x++) {
        Pixel c=timer[y*99+x*99/width];
        Pixel *p=&screen[40+y][640-width/2+x];
        *p=blend(*p,c>>8,c&255);
    }
    layer(frameArt,0,0,1280,164,0,1280);
    for(int i=0;i<2;i++) {
        Actor *p=game.p+i;
        if(p->combo>=2 && p->comboTicks) draw_combo(i,p->combo);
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
    int t=(game.time+TIMER_TICKS-1)/TIMER_TICKS;
    if(!t) layer(digits[10],621,74,38,40,0,38);
    else {
        int n=t>=100?3:2;
        for(int j=0;j<n;j++,t/=10) layer(digits[t%10],621+19*(n-1)-38*j,74,38,40,0,38);
    }
    if(game.over) {
        if(game.result==ROUND_KO) announce(1,game.endTick);
        else label(-1,318,WHITE,"%s",game.result==ROUND_DOUBLE?"DOUBLE KO":"TIME OVER");
        if(game.endTick>42) {
            if(game.p[0].hp==game.p[1].hp) label(-1,377,WHITE,"DRAW");
            else label(-1,377,WHITE,"P%d WINS",game.p[0].hp>game.p[1].hp?1:2);
        }
        if(game.endTick) label(-1,420,WHITE,"%d  -  %d",game.wins[0],game.wins[1]);
    }
    else if(game.paused) return;
    else if(game.delay && game.delay<=76) announce(0,76-game.delay);
}

typedef struct { int off,w,h,x,y,time,add; } SparkFrame;
typedef struct { int target,x,y,dir,n; SparkFrame frames[16]; } Spark;
static Spark sparks[134][26];
// sparks.gz expands to 15,828,244 bytes in this release.
static Pixel sparkPixels[4000000];
static int load_sparks(void) {
    gzFile f=gzopen(ROOT "sparks.gz","rb");
    unsigned size,count;
    if(!f) return 0;
    int ok=read_all(f,&size,4) && size<=sizeof sparkPixels && read_all(f,&count,4) && count<=3484;
    for(unsigned i=0;ok && i<count;i++) {
        unsigned id,k;
        if(!read_all(f,&id,4)||id>=134||!read_all(f,&k,4)||k>=26) {ok=0;break;}
        Spark *s=&sparks[id][k];
        ok=read_all(f,s,20) && s->n>0 && s->n<=16 && read_all(f,s->frames,s->n*sizeof(SparkFrame));
        for(int j=0;ok && j<s->n;j++) {
            SparkFrame *r=s->frames+j;
            ok=r->off>=0 && r->w>0 && r->w<=384 && r->h>0 && r->h<=384 &&
                (unsigned)r->off<=size/4 && r->w*r->h<=size/4-r->off && r->time>0;
        }
    }
    ok=ok && read_all(f,sparkPixels,size);
    gzclose(f);
    return ok;
}
static struct { unsigned count; SparkFrame frames[16]; } cloak[ACTIONS];
static Pixel rings[5][160*24];
static Pixel cloakPixels[500000];
static int load_cloak(void) {
    gzFile f=gzopen(ROOT "cloak.gz","rb");
    if(!f) return 0;
    unsigned end=0,size=0;
    int ok=1;
    for(int i=0;i<ACTIONS && ok;i++) {
        ok=read_all(f,&cloak[i].count,4) && cloak[i].count<=16;
        for(unsigned j=0;ok && j<cloak[i].count;j++) {
            SparkFrame *r=&cloak[i].frames[j];
            ok=read_all(f,r,sizeof *r) && r->off>=0 && r->off<500000 &&
                r->w>0 && r->w<=512 && r->h>0 && r->h<=512 && r->time>0 && r->time<=10000;
            if(ok && (unsigned)(r->off+r->w*r->h)>end) end=r->off+r->w*r->h;
        }
    }
    ok=ok && read_all(f,&size,4) && size==end*4 && size<=sizeof cloakPixels &&
        read_all(f,cloakPixels,size);
    gzclose(f);
    return ok;
}
static struct {
    Pixel paper[1060*548],scroll[562*77],edge[4][272*132];
    Pixel font[2][36][24*32],pad[8][34*32],arrow[4][33*29];
} skin;
int init_view(void) {
    gzFile pack=gzopen(ROOT "menu.gz","rb");
    if(!pack) return 0;
    int packed=read_all(pack,&skin,sizeof skin);gzclose(pack);
    if(!packed) return 0;
    gzFile portrait=gzopen(ROOT "hunter.gz","rb");
    if(!portrait) return 0;
    int loaded=read_all(portrait,hunter,sizeof hunter);gzclose(portrait);
    if(!loaded) return 0;
    if(!load_cloak()) return 0;
    gzFile ring=gzopen(ROOT "ring.gz","rb");
    if(!ring) return 0;
    int ringOK=read_all(ring,rings,sizeof rings);
    gzclose(ring);
    if(!ringOK) return 0;
    if(!load_sparks()) return 0;
    if(!load_hud()) return 0;
    gzFile ui=gzopen(ROOT "ui.gz","rb");
    if(!read_all(ui,cursorArt,sizeof cursorArt)||!read_all(ui,timer,sizeof timer)) return 0;
    gzclose(ui);
    ui=gzopen(ROOT "tiles.gz","rb");
    if(!read_all(ui,tiles,sizeof tiles)) return 0;
    gzclose(ui);
    ui=gzopen(ROOT "combo.gz","rb");
    for(int i=0;i<12;i++) {
        if(!read_all(ui,&combo[i].w,4)||!combo[i].w||combo[i].w>176||
           !read_all(ui,combo[i].image,combo[i].w*62*4)) return 0;
    }
    gzclose(ui);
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
static void banner(const char *title) {
    label(-1,109,WHITE,"%s",title);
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
static void lettering(int x,int y,int active,int step,const char *str) {
    if(x<0) x=(1280-(int)strlen(str)*step)/2;
    for(;*str;str++,x+=step) {
        int c=*str;
        if(c>='a' && c<='z') c-=32;
        int n=c>='0' && c<='9'?26+c-'0':c-'A';
        if((unsigned)n>=36 || c==' ') continue;
        const Pixel *p=skin.font[!!active][n];
        for(int i=0;i<32;i++) for(int j=0;j<step;j++) {
            Pixel v=p[i*24+j*24/step];
            if((v&255) && (unsigned)(x+j)<W && (unsigned)(y+i)<H)
                screen[y+i][x+j]=blend(screen[y+i][x+j],v>>8,v&255);
        }
    }
}
static void button(int x,int y,int n) {
    layer(skin.pad[n],x,y,34,32,0,34);
}
static void arrow(int x,int y,int n) {
    layer(skin.arrow[n],x,y,33,29,0,33);
}
static void paper(const char *title) {
    for(int y=0;y<H;y++) for(int x=0;x<W;x++)
        screen[y][x]=blend(screen[y][x],INK,162);
    for(int i=0;i<4;i++) layer(skin.edge[i],i%2?984:24,i>=2?564:24,272,132,0,272);
    layer(skin.paper,70,94,1060,548,0,1060);
    layer(skin.scroll,359,68,562,77,0,562);
    lettering(-1,90,0,23,title);
}
static void footer(const Menu *m,int player) {
    button(372,636,m->cfg.map[player][0]);label(415,637,WHITE,"Confirmar");
    button(599,636,m->cfg.map[player][1]);label(642,637,WHITE,"Voltar");
}
static void choice(const char *text,int y,int active) {
    if(active) {
        arrow(379,y+2,0);arrow(868,y+2,2);
    }
    lettering(-1,y,active,23,text);
}
static void options(const Menu *m,int sound_ok) {
    const uint8_t *v=m->cfg.value;
    static const char *repeat[]={"Lenta","Normal","Rapida"};
    char values[MAP1][20];
    for(int i=0;i<MAP1;i++) snprintf(values[i],20,"%s",v[i]?"Sim":"Nao");
    snprintf(values[ROUNDS],20,"%d",2*v[ROUNDS]+1);
    snprintf(values[DIFF],20,"%d / 8",v[DIFF]+1);
    snprintf(values[LIFE],20,"%d%%",30+10*v[LIFE]);
    snprintf(values[TIME],20,"%d",v[TIME]==11?999:v[TIME]==10?99:10*v[TIME]);
    if(!v[TIME]) strcpy(values[TIME],"Infinito");
    snprintf(values[SPEED],20,"%+d",v[SPEED]-9);
    snprintf(values[VS_LIFE],20,"%d%%",v[VS_LIFE]*10+50);
    for(int i=MASTER;i<=EFFECT;i++) snprintf(values[i],20,"%d%%",5*v[i]);
    strcpy(values[REPEAT],repeat[v[REPEAT]]);
    // Keep the authored OptionBG header and bottom caption visible.
    int first=m->row<14?0:m->row-13;
    for(int y=60;y<574;y++) for(int x=411;x<869;x++)
        screen[y][x]=blend(screen[y][x],0,213);
    for(int j=0;j<14;j++) {
        int i=first+j,y=61+j*36;
        if(i==m->row) box(411,y,458,34,0x451321);
        lettering(419,y,i==m->row,15,setting_names[i]);
        if(i<MAP1) label(859-15*strlen(values[i]),y+2,i==m->row?GOLD:WHITE,"%s",values[i]);
    }
    if(m->status) label(-1,603,WHITE,"%s",m->status==1?"Padroes restaurados":m->status==2?"Configuracao salva":
        m->status==3?"Configuracao carregada":"Erro ao salvar ou carregar");
    else if(!sound_ok) label(-1,603,WHITE,"Saida de audio indisponivel");
}
static const char *types[]={"Solo","Duo","Team"};
static const char *dummy[]={"Parado","Guarda","CPU","Controle 2"};
static void rules(const Menu *m) {
    paper(m->mode==TRAINING?"TREINO":m->mode==WATCH?"ESPECTADOR":"EQUIPES");
    if(m->mode==TRAINING) {
        const char *names[]={"Adversario","Super infinito","Recuperar vida"};
        const char *values[]={dummy[m->training],m->infinitePower?"Sim":"Nao",m->regen?"Sim":"Nao"};
        for(int i=0;i<3;i++) {
            int y=225+94*i;
            lettering(332,y,i==m->row,20,names[i]);
            lettering(732,y,i==m->row,18,values[i]);
            if(i==m->row) {arrow(682,y,2);arrow(938,y,0);}
        }
    } else if(m->mode==WATCH) {
        char text[32]; snprintf(text,sizeof text,"NIVEL CPU %d",m->watch+1);
        choice(text,324,1);
    } else {
        for(int i=0;i<2;i++) {
            char text[40];snprintf(text,sizeof text,"P%d  %s  X%d",i+1,types[m->team[i]],member_count(m,i));
            choice(text,265+i*103,m->row==i);
        }
    }
    footer(m,0);
}
static void face_file(char path[128],int id,int side) {
    if(id>=FIRST_MOD) mod_path(path,0,id,side?"right.jpg":"left.jpg");
    else snprintf(path,128,ROOT "f%d.jpg",id*2+side);
}
static Pixel gridCache[134][21][43];
static int gridPage=-1;
static void selection(const Menu *m) {
    int page=m->page[m->side];
    if(page) {
        if(gridPage!=page) {
            memset(gridCache,0,sizeof gridCache);
            for(int j=0;j<134;j++) {
                int index=fighter_at(page,j);
                if(index<0) break;
                char path[128];
                if(source_def(0,index)) raw_face(index,0,&gridCache[j][0][0],43,21);
                else photo(mod_path(path,0,index,"icon.jpg"),&gridCache[j][0][0],43,21);
            }
            gridPage=page;
        }
        for(int j=0;j<134;j++) for(int y=0;y<21;y++)
            memcpy(&screen[72+j/9*35+y][391+j%9*57],gridCache[j][y],43*sizeof(Pixel));
    }
    if(pages()>1 && m->screen==PICK) {
        int cell=m->cursor[m->side],id=fighter_at(page,cell);
        box(388,630,504,71,0x251323);
        box(388,630,504,2,GOLD);
        label(-1,635,GOLD,"L1    PAGINA %d / %d    R1",page+1,pages());
        if(id==BASE_ROSTER) label(-1,666,WHITE,"P%d   SORTEIO",1+m->side);
        else if(id>=0) label(-1,666,WHITE,"P%d   %d/%d   %.16s",1+m->side,
            page*BASE_ROSTER+cell+1,BASE_ROSTER+catalog.fighters,
            page?catalog.chars[id-FIRST_MOD].name:names[id]);
    }
    if(m->status>=0 || m->screen!=STAGE) {
        if(catalog.overflow) label(-1,606,WHITE,"Limite de 48 mapas. Excedentes: %d",catalog.overflow);
        else if(catalog.rejected) label(-1,606,WHITE,"Pastas indisponiveis: %d",catalog.rejected);
    }
    layer(cursorArt[2],387+57*8,68+35*14,50,29,0,50);
    for(int i=0;i<2;i++) {
        if(m->screen==PICK && i>m->side) break;
        int active=m->screen==PICK && m->side==i;
        int n=m->filled[i];
        if(!active && !n) continue;
        int slot=active?fighter_at(page,m->cursor[i]):m->picks[i][n-1];
        if(slot<0) {label(-1,610,WHITE,"Indisponivel");continue;}
        if(slot!=BASE_ROSTER) {
            if(portraits[i]!=slot) {
                char path[128];face_file(path,slot,i);
                portraits[i]=(source_def(0,slot)?raw_face(slot,i,&face[i][0][0],FW,FH):photo(path,&face[i][0][0],FW,FH))?slot:-1;
            }
            if(portraits[i]==slot && source_def(0,slot))
                layer(&face[i][0][0],i?906:0,54,FW,FH,0,FW);
            else if(portraits[i]==slot) for(int y=0;y<FH;y++)
                memcpy(&screen[54+y][i?906:0],face[i][y],sizeof face[i][y]);
        }
        if(!active && (slot<FIRST_MOD?0:1+(slot-FIRST_MOD)/134)!=page) continue;
        if(slot>=FIRST_MOD) slot=(slot-FIRST_MOD)%134;
        int x=391+57*(slot%9),y=72+35*(slot/9);
        layer(cursorArt[i],x-4,y-4,50,29,0,50);
    }
    if(m->screen==STAGE && m->stage>=BASE_MAPS) {
        box(462,645,356,62,INK);
        label(-1,648,GOLD,"MAPA %d",m->stage);
        label(-1,676,WHITE,"%.23s",catalog.stages[m->stage-BASE_MAPS].name);
    }
    else if(m->screen==STAGE) layer(tiles[m->stage],545,647,199,53,0,199);
    if(m->screen==PICK && !playable(m->cursor[m->side]))
        label(-1,653,WHITE,"Indisponivel");
    if(m->status<0 && m->screen==STAGE) {
        const char *what=m->status==-2?"camera":m->status==-3?"lutador P1":m->status==-4?"lutador P2":"imagem do mapa";
        box(310,542,660,98,INK);
        label(-1,546,GOLD,"Falha em %s%s%.20s",what,m->loadDetail?" / ":"",m->loadDetail?m->loadDetail:"");
        label(-1,576,WHITE,"P1 %d   P2 %d   Mapa %d",m->picks[0][0],m->picks[1][0],m->stage);
        label(-1,606,WHITE,"%s",m->status==-3 || m->status==-4 ?
              "Volte para trocar o lutador." :
              "Escolha outro mapa ou tente novamente.");
    }
}
static void controls(const Menu *m,const int *pads) {
    const char *actions[]={"Confirmar","Cancelar","Sortear","Ajuda","Anterior","Proximo","Salto -","Salto + / Chakra"};
    box(237,93,806,534,0x13050b);
    if(m->screen==MAPPING) {

        label(-1,114,AQUA,"CONTROLE %d",1+m->player);
        for(int i=0;i<8;i++) {
            int y=174+i*52;
            lettering(292,y,m->row==i,19,actions[i]);
            button(871,y,m->cfg.map[m->player][i]);
            if(i==m->row) {label(818,y,GOLD,"<       >");}
        }
    } else if(m->screen==TEST_PAD) {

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
    } else {
        banner("COMANDOS   /   MENU");
        for(int i=0;i<8;i++)
            label(265,153+i*48,WHITE,"%-15s   P1 %-10s    P2 %-10s",actions[i],
                buttons[m->cfg.map[0][i]],buttons[m->cfg.map[1][i]]);
        label(-1,536,GOLD,"Select  Opcoes      Start  Confirmar");
        label(-1,575,AQUA,"L3  Som      R3  Animacoes");
    }
}
enum { AW=1920, AH=1080 };
static Pixel panorama[AH][AW];
static signed char bgLight[5][270][480];
static int movingBg;
static Pixel light(Pixel c,int change) {
    if(!change) return c;
    int r=((c>>16)&255)+change,g=((c>>8)&255)+change,b=(c&255)+change;
    return (r<0?0:r>255?255:r)*65536+(g<0?0:g>255?255:g)*256+(b<0?0:b>255?255:b);
}
static int zoom,center,ground;
static int clamp(int a,int low,int high) {return a<low?low:a>high?high:a;}
static int project(int x) {return 640+(x-center)*zoom/1000;}
#include "foreground.h"
static void camera(int reset,int stage,int shake) {
    static int valid,lastPhase;
    int phase=movingBg?(game.ticks/6)%5:0;
    if(phase!=lastPhase) valid=0;
    lastPhase=phase;
    int lastZ=zoom,lastX=center,lastY=ground;
    if(reset || !game.paused) follow_fighters(&game,reset,&zoom,&center,&ground);
    int stable=!reset && lastZ==zoom && lastX==center && lastY==ground;
    if(!stable) valid=0;
    if(stable && valid) {
        if(!shake) memcpy(screen,background,sizeof background);
        else for(int y=0;y<H;y++)
            memcpy(screen[y],background[clamp(y-shake,0,H-1)],sizeof background[0]);
        return;
    }
    // Write moving panoramas straight to the DMA staging buffer.
    // Cache only once the camera settles, before drawing actors or HUD.
    Backdrop bg=backdrop(&game,stage,zoom,center,ground);
    int column[W];
    for(int x=0;x<W;x++) {
        int u=(bg.x-640-game.stage.left)*1000+(x-640)*1000000/bg.zoom;
        column[x]=clamp((int)((int64_t)u*AW/(game.stage.width*1000)),0,AW-1);
    }
    const Pixel *previous=NULL;
    for(int y=0;y<H;y++) {
        const Pixel *row=panorama[clamp(backdrop_row(&game,bg,ground,clamp(y-shake,0,H-1)),bg.lo,bg.hi-1)];
        if(row==previous) memcpy(screen[y],screen[y-1],sizeof screen[y]);
        else if(phase) {
            const signed char *delta=bgLight[phase][(row-&panorama[0][0])/(4*AW)];
            for(int x=0;x<W;x++) screen[y][x]=light(row[column[x]],delta[column[x]/4]);
        } else for(int x=0;x<W;x++) screen[y][x]=row[column[x]];
        previous=row;
    }
    if(stable && !shake) {memcpy(background,screen,sizeof background);valid=1;}
}
static void draw_frame(Actor *p,int xPos,int yPos,int dir,Frame *r,const Pixel *atlas) {
    int sx=p->motion.sx*zoom/1000,sy=p->motion.sy*zoom/1000;
    int left=project(xPos)+(dir>0?r->x:-r->x-r->w)*sx/1000;
    int top=ground+(yPos*zoom+r->y*sy)/1000;
    if(left>=W || top>=H || left+r->w*sx/1000<=0 || top+r->h*sy/1000<=0) return;
    const Pixel *pixels=atlas+r->offset/4;
    int mirror=(dir<0)^r->flip;
    for(int y=0;y<r->h;y++) {
        int y0=top+y*sy/1000,y1=top+(y+1)*sy/1000;
        if(y1<=0 || y0>=H || y0==y1) continue;
        if(y0<0) y0=0;
        if(y1>H) y1=H;
        for(int x=0;x<r->w;x++) {
            Pixel c=pixels[y*r->w+(mirror?r->w-1-x:x)];
            unsigned alpha=c&255;
            if(!alpha) continue;
            c=tint_rgb(&p->tint,c>>8);
            int x0=left+x*sx/1000,x1=left+(x+1)*sx/1000;
            if(x0<0) x0=0;
            if(x1>W) x1=W;
            if(x0>=x1) continue;
            if(alpha==255) {
                for(int dy=y0;dy<y1;dy++)
                    for(int dx=x0;dx<x1;dx++) screen[dy][dx]=c;
            } else {
                for(int dy=y0;dy<y1;dy++)
                    for(int dx=x0;dx<x1;dx++) screen[dy][dx]=blend(screen[dy][dx],c,alpha);
            }
        }
    }
}
static void paint_effect(const SparkFrame *r,const Pixel *pixels,int dir,int x0,int y0,int scale) {
    for(int y=0;y<r->h;y++) {
        int lo=clamp(y0+y*scale/1000,0,H),hi=clamp(y0+(y+1)*scale/1000,0,H);
        if(lo==hi) continue;
        for(int x=0;x<r->w;x++) {
            Pixel c=pixels[r->off+y*r->w+(dir<0?r->w-1-x:x)];
            unsigned alpha=c&255;
            if(!alpha) continue;
            c>>=8;
            if(r->add>0) c=blend(0,c,alpha*r->add/256);
            int start=clamp(x0+x*scale/1000,0,W),end=clamp(x0+(x+1)*scale/1000,0,W);
            for(int dy=lo;dy<hi;dy++) for(int dx=start;dx<end;dx++) {
                Pixel *dest=&screen[dy][dx];
                if(r->add<0) {
                    unsigned color=0;
                    for(int shift=0;shift<24;shift+=8) {
                        int d=(*dest>>shift)&255;
                        int amount=((c>>shift)&255)*alpha/255;
                        if(d>amount) color|=(unsigned)(d-amount)<<shift;
                    }
                    *dest=color;
                } else if(!r->add) *dest=blend(*dest,c,alpha);
                else {
                    unsigned sum=*dest+c;
                    unsigned carry=(sum^*dest^c)&0x1010100;
                    *dest=(sum-carry)|(carry-(carry>>8));
                }
            }
        }
    }
}
// Cue frames have already been range-checked. PPU and the cue stream are BE.
static void draw_bursts(const CueBank *c) {
    for(int i=0;i<BURSTS;i++) {
        const Burst *s=c->burst+i;
        if(!s->cue) continue;
        int age=s->age;
        const uint32_t *src=c->data+s->cue->offset/4;
        for(int k=0;k<s->cue->length;k++,src+=7) {
            if(age>=(int)src[5]) {age-=src[5];continue;}
            SparkFrame r={src[0]/4,src[1],src[2],(int)src[3],(int)src[4],src[5],src[6]};
            int ratio=s->cue->flags/4;
            int x=project(s->x+(s->dir<0?-r.x-4*r.w:r.x)*ratio/1000);
            int y=ground+(s->y+r.y*ratio/1000)*zoom/1000;
            paint_effect(&r,c->data,s->dir,x,y,4*zoom*ratio/1000);
            break;
        }
    }
}
// HitDef sparks stay at the world point of contact. A bound Explod
// keeps following the victim after the attacker's animation finishes.
static void draw_impacts(const Actor *a) {
    const ImpactSet *set=&a->book.impacts;
    const Actor *victim=game.p+(a==game.p);
    for(int k=0;k<IMPACT_LIVE;k++) {
        const ImpactSprite *s=set->live+k;
        if(!s->ref) continue;
        const ImpactFrame *f=set->art+(s->ref&1023)-1;
        int count=s->ref>>10,age=s->age,j=0;
        while(age>=f[j].time) {
            age-=f[j].time;
            if(++j==count) j=0;
        }
        f+=j;
        int x=s->x+(s->id?victim->x:0),y=s->y+(s->id?victim->y:0);
        int left=project(x+s->dir*f->x),top=ground+(y+f->y)*zoom/1000;
        int scale=4*zoom*f->ratio/1000;
        if(s->dir<0) left-=f->w*scale/1000;
        for(int row=0;row<f->h;row++) {
            int y0=clamp(top+row*scale/1000,0,H),y1=clamp(top+(row+1)*scale/1000,0,H);
            if(y0==y1) continue;
            const unsigned char *src=(const unsigned char *)a->book.impactPixels+f->off+row*f->w*4;
            for(int col=0;col<f->w;col++) {
                const unsigned char *c=src+4*(s->dir<0?f->w-1-col:col);
                if(!c[3]) continue;
                int x0=clamp(left+col*scale/1000,0,W),x1=clamp(left+(col+1)*scale/1000,0,W);
                for(int v=y0;v<y1;v++) for(int u=x0;u<x1;u++) {
                    Pixel *dst=&screen[v][u];
                    *dst=f->mode?air_color(*dst,c,f->mode):blend(*dst,(c[0]<<16)|(c[1]<<8)|c[2],c[3]);
                }
            }
        }
    }
}
static void draw_spark(const Actor *a) {
    draw_impacts(a);
    draw_bursts(&a->book.cues);
    if(!a->fxAge || a->fighter>=FIRST_MOD) return;
    Spark *s=&sparks[a->fighter==134?90:a->fighter][a->fxMove];
    int age=a->fxAge-1,j=0;
    while(j<s->n && age>=s->frames[j].time) age-=s->frames[j++].time;
    if(j>=s->n) return;
    SparkFrame *r=s->frames+j;
    int dir=s->dir*a->fxDir;
    int x0=project((s->target?a->fxTargetX:a->fxX)+s->x*a->fxDir+(dir<0?-r->x-4*r->w:r->x));
    int y0=ground+((s->target?a->fxTargetY:a->fxY)+s->y+r->y)*zoom/1000;
    int scale=4*zoom;
    paint_effect(r,sparkPixels,dir,x0,y0,scale);
}
static void track(const Actor *p,int id,int age,int x,int y,int dir,int loop) {
    const Track *s=p->cast.tracks+id;
    age-=s->start;
    if(age<0 || !s->count) return;
    int duration=0;
    for(int i=0;i<s->count;i++) duration+=s->frame[i].time;
    if(loop) age%=duration;
    else if(id==13 && age>=duration) age=duration-1;
    for(int i=0;i<s->count;i++) {
        const EffectFrame *f=s->frame+i;
        if(age>=f->time) {age-=f->time;continue;}
        SparkFrame r={f->off,f->w,f->h,f->x,f->y,f->time,f->add?256:0};
        int px=project(x+(dir>0?f->x:-f->x-4*f->w));
        paint_effect(&r,p->atlas,f->flip?-dir:dir,px,ground+(y+f->y)*zoom/1000,4*zoom);
        return;
    }
}
static void draw_actor(Actor *p,int x,int y,int dir,int index) {
    draw_frame(p,x,y,dir,p->frames+index,p->pixels);
}
static int play_art(Actor *p,int k,int age,int x,int y,int dir) {
    int idx=art_index(p,k,age);
    if(idx<0) return 0;
    Frame *f=p->art+idx;
    if(f->flip&2) {
        int smoke=k==1 || p->fighter==133;
        int scale=smoke?zoom*3/2:p->motion.sx*zoom/1000;
        SparkFrame r={f->offset/4,f->w,f->h,0,0,f->time,smoke?136:224};
        int px=project(x)+(dir>0?f->x:-f->x-f->w)*scale/1000;
        paint_effect(&r,p->artPixels,(f->flip&1)?-dir:dir,px,ground+(y*zoom+f->y*scale)/1000,scale);
    } else draw_frame(p,x,y,dir,f,p->artPixels);
    return 1;
}
static int staging(Actor *p) {
    int t=game.introLength-game.delay;
    if(game.delay && game.delay>76) {
        t=t*56/(game.introLength-76);
        if(p->fighter==133) {
            if(t>=26) draw_actor(p,p->x,0,p->dir,p->first[IDLE]);
            if(t>=20 && t<44) play_art(p,0,(t-20)/4,p->x+240*p->dir,120,-p->dir);
            return 1;
        }
        if(p->artCount[0]) {
            int duration=0;
            for(int i=0;i<p->artCount[0];i++) duration+=p->art[i].time;
            int y=0;
            if(p->fighter==33 && t<24) y=-t*(24-t);
            if(p->fighter==79 && t<20) y=(t-20)*10;
            int age=game.introLength-game.delay;
            return play_art(p,0,age<duration?age:duration-1,p->x,y,p->dir);
        }
        if(p->motion.attack[0]==3430) {
            int n=p->count[JUMP];
            int y=p->fighter==128?(t-56)*4:-(56-t)*(56+t)/6;
            draw_actor(p,p->x,y,p->dir,p->first[JUMP]+t*n/56);
            return 1;
        }
    }
    if(p->summon>0 && p->summon<35)
        return play_art(p,7,p->summon-1,p->x,0,p->dir);
    if(!p->barrage) return 0;
    t=p->barrage-61;
    if(t<0) return play_art(p,2,p->barrage-1,p->x,p->y,p->dir);
    Actor *q=game.p+(p==game.p);
    // Each helper approaches on a different arc. Map its real strike
    // element to the damage tick even when preparation frames differ.
    for(int i=0;i<3;i++) {
        int delta=t-barrage_hit[i],age=t-5*i;
        if(age<0 || delta>=21) continue;
        int dir=i==1?p->dir:-p->dir;
        int away=clamp(-delta,0,16);
        int reach=76+(i==2?24:15)*away;
        int y=q->y+46+away*(i==2?12:i==1?9:2);
        int x=q->x-dir*reach;
        if(delta>3) {x-=dir*(delta-3)*14;y-=(delta-3)*7;}
        if(delta<11) {
            int start=0;
            for(int j=0;j<p->artCount[4+i];j++) {
                Frame *f=p->art+p->artFirst[4+i]+j;
                if(f->na) break;
                start+=f->time;
            }
            play_art(p,4+i,clamp(start+delta,0,start+9),x,y,dir);
        }
        if(age<12 || delta>=8)
            play_art(p,1,delta>=8?delta-8:age,x,y-40,dir);
    }
    if(t<80) {
        int gap=clamp(t*10,0,170);
        draw_actor(p,p->x-p->dir*gap,p->y,p->dir,p->first[JUMP]);
        return 1;
    }
    int gap=clamp((96-t)*11,0,170);
    return play_art(p,3,clamp(t-88,0,30),p->x-p->dir*gap,p->y,p->dir);
}
static void draw_helper(Actor *p) {
    if(p->fighter==63 && p->state==HEAVY && p->elapsed>=5)
        play_art(p,7,p->elapsed-5,p->x+240*p->dir,0,p->dir);
    if(p->fighter!=119 || p->state!=EXTRA2 || p->elapsed<6) return;
    int index=art_index(p,7,p->elapsed-6);
    if(index<0) return;
    const Frame *f=p->art+index;
    int scale=zoom*24/10;
    int x=project(p->helperX)+(p->dir>0?-f->x-f->w:f->x)*scale/1000;
    int y=ground+(20*zoom+f->y*scale)/1000;
    SparkFrame r={f->offset/4,f->w,f->h,0,0,f->time,-1};
    paint_effect(&r,p->artPixels,-p->dir,x,y,scale);
}
// AIR A. Expand each source scanline once. For fully covered groups of
// four pixels use the Cell PPU's saturating vector addition. Edge pixels
// retain the original alpha calculation, including after texture resizing.
static void additive_rows(const unsigned char *pixels,int pitch,int height,int top,int h,
                          int x0,int x1,const int *map) {
    unsigned rgb[W] __attribute__((aligned(16)));
    int prev=-1;
    for(int y=top<0?0:top;y<H && y<top+h;y++) {
        int v=(y-top)*height/h;
        if(v!=prev) {
            const unsigned char *row=pixels+v*pitch*4;
            for(int x=x0;x<x1;x++) {
                const unsigned char *c=row+4*map[x];
                rgb[x]=!c[3]?0:((255u-c[3])<<24)|(c[0]<<16)|(c[1]<<8)|c[2];
            }
            prev=v;
        }
        Pixel *dst=screen[y];
        for(int x=x0;x<x1;) {
#ifdef __ALTIVEC__
            if(!(x&3) && x+4<=x1 && !((rgb[x]|rgb[x+1]|rgb[x+2]|rgb[x+3])>>24)) {
                typedef unsigned char Bytes __attribute__((vector_size(16),may_alias));
                Bytes a,b;
                memcpy(&a,dst+x,16);memcpy(&b,rgb+x,16);
                a=__builtin_altivec_vaddubs(a,b);
                memcpy(dst+x,&a,16);
                x+=4;
                continue;
            }
#endif
            unsigned src=rgb[x];
            if(src>>24) {
                dst[x]=air_add_coverage(dst[x],src&0xffffff,255-(src>>24));
            } else if(src) dst[x]=air_add_rgb(dst[x],src);
            x++;
        }
    }
}
// Helper 991 grows from its original world position. Its Explod then
// switches to the 320x180 screen coordinate system, above both actors.
static void draw_mist(const Book *b) {
    const Mist *v=&b->mist;
    if(!v->owner || (unsigned)(v->owner-1)>=(unsigned)b->count) return;
    const Technique *m=&b->list[v->owner-1];
    if((unsigned)v->part>=(unsigned)m->count) return;
    const Part *fog=m->part+v->part;
    int steady=v->age>=v->expand;
    ArtFrame f;
    if(!tech_frame(b,fog,(v->age-(steady?v->expand:0))%fog->duration,&f,NULL)) return;
    int scale=steady?10000:(int)((int64_t)zoom*4*175*(1000+675*(v->age>1?v->age-1:0))/10000000);
    int dir=steady?1:v->dir;
    int w=(int)((int64_t)f.w*f.ratio*scale/1000000);
    int h=(int)((int64_t)f.h*f.ratio*scale/1000000);
    if(w<=0 || h<=0 || w>16384 || h>16384) return;
    int left=(steady?240:project(v->x))+dir*f.x*scale/1000-(dir<0?w:0);
    int top=(steady?372:ground+v->y*zoom/1000)+f.y*scale/1000;
    int lo=clamp(left,0,W),hi=clamp(left+w,0,W),map[W];
    if(lo>=hi || top>=H || top+h<=0) return;
    for(int x=lo;x<hi;x++) {
        int u=(x-left)*f.w/w;
        map[x]=dir<0?f.w-1-u:u;
    }
    additive_rows(b->bytes+f.off,f.w,f.h,top,h,lo,hi,map);
}
// pass 1 draws the scene behind P2, pass 2 draws its authored overlays.
static void technique_pass(Actor *p,int detached,int pass) {
    const Book *b=&p->book;
    const Technique *m=detached?NULL:b->list+b->current-1;
    int age=0,body=detached?0:body_age(m,b->tick,&age);
    for(int j=0;j<(detached?LIVE_PARTS:m->count);j++) {
        const struct FreeShot *free=detached?b->freeShot+j:NULL;
        if(free && !free->move) continue;
        if(free && free->mount && b->current) {
            int k=b->list[b->current-1].key;
            if(k==RIDE_FLAME || k==RIDE_RAIN) continue;
        }
        const Part *a=free?&b->list[free->move-1].part[free->part]:m->part+j;
        if(free && b->list[free->move-1].key==RIDE_RAIN &&
           (a->id==431 || a->id==432) && free->age>=80) continue;
        int layer=a->kind&~8;
        if(pass==1 && layer!=SCENE_BACKDROP) continue;
        if(pass==2 && layer!=SCENE_SCREEN && layer!=SCENE_TARGET && a->kind!=5) continue;
        if(!free && (b->released[j] || a->kind>=TEMPLATE || (!a->kind && wave_hidden(m,b->tick)))) continue;
        int t=free?helper_age(a,free->age):part_age(b,a,j);
        if(!free && !a->kind) t=age;
        if(((a->kind&16) && (free?free->count:b->counts[j])) || a->hidden || t<0 || (a->kind?t>=a->duration:j!=body)) continue;
        ArtFrame f;
        if(!tech_frame(b,a,art_tick(a,t),&f,NULL)) continue;
        int sx=p->motion.sx*zoom/1000,sy=p->motion.sy*zoom/1000;
        if(pass) sx=sy=4000;
        if(!free && a->kind==EFFECT_SLOT && b->jitter[j][0]) {sx/=2;sy/=2;}
        if(a->kind>=SHURIKEN) sy=sy*a->near/1000;
        // Explod scale X,Y and the final helper AngleDraw affect art only.
        if((a->kind&3)==2 && a->kind<TEMPLATE && a->far<0 && a->far>=-4000)
            sy=sy*(-a->far)/1000;
        if(!free && m->events && a->kind==1) {
            for(int k=0;k<m->count;k++) {
                const Part *e=m->part+k;
                if(e->kind!=EVENT_TRACK || e->near!=SHRINK_OP ||
                   e->id!=a->id || e->start!=a->start || t<e->x) continue;
                sy=t>=e->x+e->y?0:sy*(e->x+e->y-t)/e->y;
                break;
            }
        }
        int w=(int)((int64_t)f.w*sx*f.ratio/1000000);
        int h=(int)((int64_t)f.h*sy*f.ratio/1000000);
        if(w<1 || h<1 || w>8192 || h>8192) continue;
        int dx=free?0:tech_x(b,a,j,t);
        int origin=p->x,base=p->y;
        if(!free && b->ready[j]==2) {origin=b->spawn[j][0];base=b->spawn[j][1];}
        if(a->kind&4) {origin=b->origin[j][0];dx-=origin;base=0;}
        int dir=free?free->dir:p->dir;
        if(free) {origin=free_x(free,a);base=free_y(free,a);}
        if(a->kind&8) dir=-dir;
        int left=project(origin+p->dir*dx)+dir*f.x*sx/1000-(dir<0?w:0);
        int top=ground+((base+(free?0:tech_y(b,a,j,t)))*zoom+f.y*sy)/1000;
        if(pass) {
            // Cover the output without stretching the source image axes.
            if(layer==SCENE_BACKDROP) {
                int fit=(W*1000+w-1)/w,fitY=(H*1000+h-1)/h;
                if(fitY>fit) fit=fitY;
                w=w*fit/1000;h=h*fit/1000;
                left=(W-w)/2;top=(H-h)/2;
            } else {
                int screenLayer=layer==SCENE_SCREEN;
                int x=screenLayer?(p->dir>0?0:W):W/2;
                int y=screenLayer?0:ground;
                dx=(a->x+b->jitter[j][0])*4+t*a->vx/1000;
                int dy=(a->y+b->jitter[j][1])*4+t*a->vy/1000;
                left=x+p->dir*dx+dir*f.x*4-(dir<0?w:0);
                top=y+dy+f.y*4;
            }
        }
        if(left>=W || left+w<=0 || top+h<=0 || top>=H) continue;
        int opacity=a->kind==RICOCHET && t>=10?256-20*t:255;
        if(free && a->id==3160 && b->list[free->move-1].key==RIDE_FLAME && free->age>=200)
            opacity=255-(free->age-200)*25;
        if(opacity<=0) continue;
        int map[W],x0=left<0?0:left,x1=left+w>W?W:left+w;
        for(int x=x0;x<x1;x++) {
            int i=(x-left)*f.w/w;
            map[x]=((dir<0)^(f.flip&1))?f.w-1-i:i;
        }
        if((f.flip&6)==2 && opacity==255) {
            additive_rows(b->bytes+f.off,f.w,f.h,top,h,x0,x1,map);
            continue;
        }
        for(int y=top<0?0:top;y<H && y<top+h;y++) {
            const unsigned char *row=b->bytes+f.off+((y-top)*f.h/h)*f.w*4;
            for(int x=x0;x<x1;x++) {
                const unsigned char *c=row+4*map[x];
                if(c[3] && !a->kind && p->tint.fx.time) {
                    unsigned rgb=tint_rgb(&p->tint,(c[0]<<16)|(c[1]<<8)|c[2]);
                    screen[y][x]=blend(screen[y][x],rgb,c[3]);
                } else if(c[3] && opacity<255) {
                    unsigned char faded[4]={c[0],c[1],c[2],c[3]*opacity/255};
                    screen[y][x]=air_color(screen[y][x],faded,2);
                } else if(c[3]) screen[y][x]=(f.flip&6)?air_color(screen[y][x],c,f.flip&6):
                    blend(screen[y][x],c[0]*65536+c[1]*256+c[2],c[3]);
            }
        }
    }
}
// AIR 7015 has an additive blend and scale .3,1. The effect stays
// where the dash started, including when an attack cancels the dash.
static void dash_effect(Actor *p,int back) {
    const struct Retreat *b=&p->back;
    int k=back?back-1:0;
    int t=(back?b->fxAge[k]:p->dashFX)-1;
    if(t<0) return;
    int slot=back?BACK_FX+k:DASH_FX;
    int dir=back?b->fxDir[k]:p->dashDir;
    int x0=back?b->fxX[k]:p->dashX,y0=back?b->fxY[k]:p->dashY;
    if(back && b->bind<0 && b->tick) {
        x0=p->x+b->dir*(b->air?b->fx[k].airX:b->fx[k].x)*4;
        y0=p->y+b->fx[k].y*4;
    }
    Frame *r=p->poses.frames+p->poses.first[slot];
    for(int j=0;j<p->poses.count[slot];j++,r++) {
        if((t-=r->time)>=0) continue;
        int sx=p->motion.sx*zoom/1000*(back?10:3)/10,sy=p->motion.sy*zoom/1000;
        int w=r->w*sx/1000,h=r->h*sy/1000;
        int left=project(x0)+(dir>0?r->x:-r->x-r->w)*sx/1000;
        int top=ground+(y0*zoom+r->y*sy)/1000;
        const unsigned char *base=(const unsigned char *)p->poses.pixels+r->offset;
        for(int y=top<0?-top:0;y<h && y+top<H;y++) {
            const unsigned char *row=base+4*r->w*(y*r->h/h);
            for(int x=left<0?-left:0;x<w && left+x<W;x++) {
                int u=x*r->w/w;
                const unsigned char *c=row+4*((dir<0)^(r->flip&1)?r->w-1-u:u);
                if(c[3]) {
                    int mode=back?(r->flip&6):2;
                    Pixel dst=screen[top+y][left+x];
                    screen[top+y][left+x]=mode?air_color(dst,c,mode):blend(dst,c[0]*65536+c[1]*256+c[2],c[3]);
                }
            }
        }
        break;
    }
}
#include "bound_layer.h"
static void fighter_layer(Actor *p,int aura) {
    dash_effect(p,0);dash_effect(p,1);dash_effect(p,2);
    technique_pass(p,1,0);
    if(p->book.current) {technique_pass(p,0,0);return;}
    if(staging(p)) return;
    if(p->charging && p->state==IDLE && p->artCount[9]) {
        SparkFrame ring={0,160,24,0,0,2,220};
        for(int j=0;j<2;j++) {
            int scale=zoom*(j?20:12)/10;
            paint_effect(&ring,rings[(game.ticks/2+j*2)%5],1,
                         project(p->x)-80*scale/1000,ground-12*scale/1000,scale);
        }
    }
    Frame bound;
    if(captured_pose(p,&bound)) {
        draw_frame(p,p->x,p->y,p->dir,&bound,p->book.impactPixels);
        return;
    }
    Frame *pose=stance(p);
    if(pose && !(aura && p->fighter==1 && p->pose==STEP+1)) {
        draw_frame(p,p->x,p->y,p->dir,pose,p->poses.pixels);
        if(aura) draw_bound(p);
        return;
    }
    if((p->charging && p->state==IDLE) || (p->dash && p->state==WALK)) {
        int k=p->charging?9:8,duration=0;
        for(int j=0;j<p->artCount[k];j++) duration+=p->art[p->artFirst[k]+j].time;
        if(duration && play_art(p,k,p->poseTime%duration,p->x,p->y,p->dir)) return;
    }
    if(p->shot.casting) track(p,13,p->shot.casting-1,p->x,p->y,p->dir,0);
    else {
        if(aura && p->fighter==1) {
            const SparkFrame *seq=cloak[p->state].frames;
            unsigned n=cloak[p->state].count;
            int length=0;
            for(unsigned i=0;i<n;i++) length+=seq[i].time;
            if(length) {
                int age=p->elapsed%length;
                while(age>=seq->time) {age-=seq->time;seq++;}
                int scale=p->motion.sx*zoom/1000;
                int x=project(p->x)+(p->dir>0?seq->x:-seq->x-seq->w)*scale/1000;
                paint_effect(seq,cloakPixels,p->dir,x,ground+(p->y*zoom+seq->y*scale)/1000,scale);
            }
        }
        if(p->summon>=35) for(int i=0;i<3;i++) if(!p->clone[i].done)
            draw_actor(p,p->clone[i].x,p->clone[i].y,p->clone[i].dir,p->clone[i].index);
        if(p->summon>=35) for(int i=0;i<3;i++) {
            int age=p->clone[i].done?p->clone[i].done-1:p->summon-35;
            if(age<15) play_art(p,1,age,p->clone[i].x,p->clone[i].y,p->clone[i].dir);
        }
        draw_actor(p,p->x,p->y,p->dir,p->index);
        if(aura) draw_bound(p);
    }
}
static void cast_layer(Actor *p) {
    Flight *s=&p->shot;
    int k=move_index(p->state);
    if(k>=0) {
        int t=p->elapsed;
        if(k==4 && p->fighter>=11 && p->fighter<=21 && p->motion.attack[k]==1000 && t>=70) {
            if(!p->frames[p->index].na) return;
            t=70+(t-70)%20;
        }
        track(p,k,t,p->x,p->y,p->dir,0);
    }
    if(s->casting) track(p,16,s->casting-1,p->x,p->y,p->dir,0);
    if(s->active) track(p,14,s->age,s->x/1000,s->y/1000,s->dir,1);
    if(s->burst) track(p,15,s->burst-1,s->bx,s->by,s->dir,0);
}
#include "guide_render.h"
static void pause_panel(const Menu *m) {
    if(game.guide) {show_guide(m);return;}
    paper("PAUSA");
    choice("Continuar",235,!game.pauseRow);
    choice("Lista de Golpes",325,game.pauseRow==1);
    choice("Sair",415,game.pauseRow==2);
}
void release_battle(void) {
    gridPage=cached=-1;
    memset(&frontBg,0,sizeof frontBg);
    zoom=center=ground=movingBg=0;
    portraits[0]=portraits[1]=-1;
    memset(panorama,0,sizeof panorama);
    memset(bgLight,0,sizeof bgLight);
    memset(background,0,sizeof background);
}
static void fade(Pixel *dst,int t,int duration);
static void victory(const Menu *m) {
    int side=game.wins[1]>game.wins[0];
    Actor *a=game.p+side;
    int id=a->fighter==134?90:a->fighter;
    if(cached!=-1000-id) {
        char words[4][3][74]={0};
        if(!photo(ROOT "winner.jpg",&background[0][0],W,H)) memset(background,0,sizeof background);
        Pixel (*out)[W]=screen;
        screen=background;
        if(id<FIRST_MOD && winner_strip(ROOT "winner.bin",id,&panorama[0][0],words)) {
            Pixel *strip=&panorama[0][0];
            for(int y=0;y<251;y++) for(int x=0;x<W;x++)
                background[131+y][x]=strip[(y*163/251)*832+x*832/W];
        }
        label(60,54,INK,"P%d    %d - %d",side+1,game.wins[0],game.wins[1]);
        label(60,94,INK,"%s",id>=FIRST_MOD?catalog.chars[id-FIRST_MOD].name:names[id]);
        int q=(m->seed+game.ticks)%4;
        for(int j=0;j<3;j++) label(74,462+j*31,WHITE,"%.73s",words[q][j]);
        for(int j=0;j<m->filled[side];j++) {
            int member=m->picks[side][j];
            if(j==a->slot && id<FIRST_MOD && id!=38 && id!=105) continue;
            char path[128];face_file(path,member,0);
            portraits[0]=-1;
            if(!(source_def(0,member)?raw_face(member,0,&face[0][0][0],FW,FH):photo(path,&face[0][0][0],FW,FH))) continue;
            for(int y=0;y<137;y++) for(int x=0;x<137;x++)
                background[217+y][630+151*j+x]=face[0][70+y*2][36+x*2]>>(source_def(0,member)?8:0);
        }
        screen=out;
        cached=-1000-id;
    }
    memcpy(screen,background,sizeof background);
    fade(&screen[0][0],game.endTick-96,8);
}
int prepare_stage(const Menu *m) {
    if(!m || m->stage<0 || m->stage>=map_count()) return 0;
    char file[128];
    const char *src=source_def(1,m->stage);
    if(src) {
        movingBg=0;
        if(!raw_scene(src,&panorama[0][0],&frontBg)) {
            release_battle();return 0;
        }
    } else {
        if(m->stage>=BASE_MAPS) mod_path(file,1,m->stage,"stage.jpg");
        else snprintf(file,sizeof file,ROOT "s%d.jpg",m->stage);
        size_t capacity;
        unsigned char *scratch=stage_workspace(&capacity);
        if(!stage_photo(file,&panorama[0][0],AW,AH,scratch,capacity)) {
            release_battle();return 0;
        }
        if(m->stage>=BASE_MAPS) mod_path(file,1,m->stage,"motion.gz");
        else snprintf(file,sizeof file,ROOT "bg%d.gz",m->stage);
        gzFile bgFile=gzopen(file,"rb");
        movingBg=read_all(bgFile,bgLight[1],4*sizeof bgLight[0]);
        read_front(bgFile);
        if(bgFile) gzclose(bgFile);
        if(movingBg) movingBg=memcmp(bgLight[0],bgLight[1],sizeof bgLight[0]) ||
            memcmp(bgLight[0],bgLight[2],sizeof bgLight[0]) || memcmp(bgLight[0],bgLight[3],sizeof bgLight[0]) ||
            memcmp(bgLight[0],bgLight[4],sizeof bgLight[0]);
    }
    cached=20+m->stage;
    return 1;
}
static void battle(const Menu *m) {
    if(game.finished && game.endTick>=96) {victory(m);return;}
    for(int i=0;i<2;i++) if(capture_scene(&game.p[i].book)) {
        Actor *caster=game.p+i,*victim=game.p+1-i;
        int priorZoom=zoom,priorCenter=center,priorGround=ground;
        center=victim->x;ground=H*3/4+(game.shake?(game.shake%2?3:-3):0);zoom=1000;
        memset(screen,0,W*H*sizeof(Pixel));
        technique_pass(caster,0,1);
        fighter_layer(victim,m->cfg.value[KID_AURA]);
        technique_pass(caster,0,2);
        zoom=priorZoom;center=priorCenter;ground=priorGround;
        if(game.paused) pause_panel(m);
        return;
    }
    int changed=cached!=20+m->stage;
    if(changed && !prepare_stage(m)) return;
    int shake=game.shake?(game.shake%2?3:-3):0;
    camera(changed || !game.ticks,m->stage,shake);
    ground+=shake;
    for(int i=0;i<2;i++) {
        if(game.p[0].book.mist.owner || game.p[1].book.mist.owner) break;
        int x=project(game.p[i].x);
        for(int j=-7;j<=7;j++) for(int k=-60;k<=60;k++)
            if(k*k+70*j*j<3600 && (unsigned)(ground+j)<H && (unsigned)(x+k)<W) {
                Pixel *pixel=&screen[ground+j][x+k];
                *pixel=blend(*pixel,INK,123);
            }
    }
    // Darken the stage during the opening frames of a paid super.
    int shade=0,dim=0;
    for(int side=0;side<2;side++) {
        Actor *a=game.p+side;
        Technique *tech=tech_current(&a->book);
        if(tech && tech->darken && a->book.pauseLeft) shade=128;
        if(tech && tech->dim && a->book.tick) {
            int age=a->book.tick-tech->fadeStart+1;
            int amount=tech->dim-(age>0?age*tech->fadeStep:0);
            if(amount>dim) dim=amount;
        }
        if(a->state==SUPER && a->motion.cost[1] && a->elapsed<22) {
            int amount=110-abs(11-a->elapsed)*10;
            if(amount>shade) shade=amount;
        }
    }
    if(shade) for(int y=0;y<H;y++) for(int x=0;x<W;x++)
        screen[y][x]=blend(screen[y][x],0,shade);
    if(dim) {
        // BGPalFX add is a per-channel offset, not opacity.
#ifdef __ALTIVEC__
        typedef unsigned char Bytes __attribute__((vector_size(16),may_alias));
        Bytes sub;
        memset(&sub,dim,16);
        for(int y=0;y<H;y++) for(int x=0;x<W;x+=4) {
            Bytes rgb;
            memcpy(&rgb,&screen[y][x],16);
            rgb=__builtin_altivec_vsububs(rgb,sub);
            memcpy(&screen[y][x],&rgb,16);
        }
#else
        unsigned table[256];
        for(int i=0;i<256;i++) table[i]=i<dim?0:i-dim;
        for(int y=0;y<H;y++) for(int x=0;x<W;x++) {
            Pixel c=screen[y][x];
            screen[y][x]=(table[(c>>16)&255]<<16)|(table[(c>>8)&255]<<8)|table[c&255];
        }
#endif
    }
    int priority[2]={0};
    for(int i=0;i<2;i++) {
        Actor *p=game.p+i;
        int move=move_index(p->state);
        if(move>=0) priority[i]=p->motion.impact[move].priority;
    }
    int front=priority[0]>priority[1]?0:1;
    fighter_layer(game.p+(1-front),m->cfg.value[KID_AURA]);
    fighter_layer(game.p+front,m->cfg.value[KID_AURA]);
    draw_helper(game.p);draw_helper(game.p+1);
    cast_layer(game.p);cast_layer(game.p+1);
    draw_spark(game.p);draw_spark(game.p+1);
    draw_mist(&game.p[0].book);draw_mist(&game.p[1].book);
    draw_front(game.ticks,zoom,center,ground,game.floor);
    ground-=shake;
    hud();
    if(game.paused) pause_panel(m);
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

        break;
    case EXIT_CONFIRM:
        paper("SAIR DO JOGO");
        lettering(-1,317,0,22,"DESEJA SAIR");footer(m,0);break;
    case SETTINGS:options(m,sound_ok);break;
    case RULES:rules(m);break;
    default:selection(m);break;
    }
}

static void fade(Pixel *dst,int t,int duration) {
    if(t>=duration) return;
    unsigned alpha=t*255/duration;
    for(int i=0;i<W*H;i++) dst[i]=blend(0,dst[i],alpha);
}
void opening(Pixel *dst,const Menu *m,int t,const int *pads,int sound) {
    if(t>=180) {
        render(dst,m,t-180,pads,sound);
        fade(dst,t-180,29);
        return;
    }
    screen=(Pixel (*)[W])dst;
    memset(dst,0,W*H*sizeof(Pixel));
    int opacity=t<55?t*255/55:255;
    for(int y=0;y<687;y++) for(int x=0;x<510;x++) {
        Pixel c=hunter[y][x];
        screen[y+16][x+730]=blend(0,c>>8,(c&255)*opacity/255);
    }
    if(t>=55) label(190,345,blend(0,WHITE,(t-55)*255/45),"criador do port: Hunter");
    fade(dst,180-t,35);
}
void versus(Pixel *dst,const Menu *m,int t) {
    screen=(Pixel (*)[W])dst;
    if(!t) {
        if(!photo(ROOT "versus.jpg",&background[0][0],W,H)) memset(background,0,sizeof background);
        cached=-2;
        for(int i=0;i<2;i++) {
            int id=m->picks[i][0];
            char path[128];face_file(path,id,i);
            if(portraits[i]!=id) portraits[i]=(source_def(0,id)?raw_face(id,i,&face[i][0][0],FW,FH):photo(path,&face[i][0][0],FW,FH))?id:-1;
            if(portraits[i]<0) continue;
            for(int x=0;x<331;x++) for(int y=x/10;y<326-x/10;y++)
                background[201+y][i?1168-x:111+x]=face[i][y+70][i?352-x:x+21]>>(source_def(0,id)?8:0);
        }
    }
    memcpy(dst,background,sizeof background);
    // Do not reload portraits after prepare_stage sets the battle cache.
    static const char *steps[LOAD_COUNT]={"Camera","Jogador 1","Jogador 2","Cenario","Audio e inicio"};
    int phase=clamp(t/LOAD_TICKS,0,LOAD_COUNT-1);
    const char *map=m->stage<BASE_MAPS?stages[m->stage]:catalog.stages[m->stage-BASE_MAPS].name;
    box(310,598,660,84,INK);
    label(-1,606,WHITE,"P1 %d  P2 %d  M%d  %.18s",m->picks[0][0],m->picks[1][0],m->stage,map);
    static const char *parts[ACTOR_STEPS]={"Perfil","Golpes","Poses","Sons e efeitos","Comandos","Sprites","Jutsus","Retrato"};
    if(phase==LOAD_P1 || phase==LOAD_P2)
        label(-1,640,GOLD,"P%d  %s  |  %s volta",phase,parts[t%LOAD_TICKS/STEP_TICKS],buttons[m->cfg.map[0][1]]);
    else label(-1,640,GOLD,"%d/%d  %s   |   %s volta",phase+1,LOAD_COUNT,steps[phase],buttons[m->cfg.map[0][1]]);
    for(int i=0;i<LOAD_COUNT;i++) box(310+133*i,678,128,4,i<=phase?GOLD:PANEL);
    fade(dst,t,15);
}
