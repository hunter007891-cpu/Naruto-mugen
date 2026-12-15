#include <stdio.h>
#include <stdlib.h>
#include <malloc.h>
#include <string.h>
#include <unistd.h>
#include <io/pad.h>
#include <sysutil/sysutil.h>
#include "rsxutil.h"

#define ROOT "/dev_hdd0/game/NMBC00001/USRDIR/"
enum { W=1280, H=720, FW=374, FH=636 };
static u32 page[H][W], face[FH][FW];
static int running=1;
static void event(u64 status,u64 arg,void *data) {
    if(status==SYSUTIL_EXIT_GAME) running=0;
}
static int load(FILE *f,int index,void *dst,size_t size) {
    return !fseek(f,index*size,SEEK_SET) && fread(dst,size,1,f)==1;
}
static void portrait(int player,int slot,FILE *f) {
    if(slot==134 || !load(f,2*slot+player,face,sizeof face)) return;
    for(int y=0;y<FH;y++)
        memcpy(&page[54+y][player?906:0],face[y],sizeof face[y]);

}
static void cursor(int slot,u32 color) {
    int left=391+57*(slot%9), top=72+35*(slot/9);
    for(int y=-4;y<25;y++) for(int x=-4;x<47;x++)
        if(y<0 || y>=21 || x<0 || x>=43) page[top+y][left+x]=color;
}
int main(void) {
    FILE *pages=fopen(ROOT "pages.bin","rb"), *faces=fopen(ROOT "faces.bin","rb");
    FILE *intro=fopen(ROOT "intro.bin","rb");
    if(!pages || !faces || !intro) return 1;
    void *host=memalign(1024*1024,HOST_SIZE);
    if(!host) return 2;
    gcmContextData *ctx=initScreen(host,HOST_SIZE);
    rsxBuffer buffers[2];
    u16 w,h;
    if(!ctx || !getResolution(&w,&h) || w!=W || h!=H) return 3;
    for(int i=0;i<2;i++) if(!makeBuffer(&buffers[i],W,H,i)) return 4;
    ioPadInit(1);
    sysUtilRegisterCallback(0,event,NULL);
    int menu=0, state=0, slot[2]={0,8}, prev=0, id=0, dirty=1, flipped=0;
    unsigned ticks=0,frame=0,refresh=0;
    while(running) {
        sysUtilCheckCallback();
        padData p={0};
        int key=0;
        if(ioPadGetData(0,&p)==0 && p.len>0) {
            int held=p.BTN_UP | p.BTN_DOWN<<1 | p.BTN_LEFT<<2 | p.BTN_RIGHT<<3 |
                     (p.BTN_CROSS || p.BTN_START)<<4 | p.BTN_CIRCLE<<5;
            key=held & ~prev;
            prev=held;
        }
        if(key) {
            frame=13; ticks=0; dirty=1;
            int dx=!!(key&8)-!!(key&4), dy=!!(key&2)-!!(key&1);
            if(key&32) {
                if(state) state--;
                else running=0;
            } else if(!state) {
                menu=(menu+11+dy+dx)%11;
                if(key&16) {
                    if(menu==10) running=0;
                    else state=1;
                }
            } else if(state<=2) {
                int *s=&slot[state-1];
                *s=((*s/9+dy+15)%15)*9+(*s%9+dx+9)%9;
                if(key&16) {
                    if(*s==134) *s=rand()%134;
                    state++;
                }
            }
        }
        if(!ticks && frame<13) {
            if(fread(&ticks,4,1,intro)!=1 || !ticks || fread(page,sizeof page,1,intro)!=1) break;
            frame++; dirty=0; refresh=2;
        }
        if(dirty) {
            if(!load(pages,state?11:menu,page,sizeof page)) break;
            for(int i=0;i<2 && i<state;i++) {
                portrait(i,slot[i],faces);
                cursor(slot[i],i?0xff24dfff:0xffff3030);
            }
            dirty=0; refresh=2;
        }
        if(ticks && !--ticks && frame==13) dirty=1;
        if(refresh) {
            memcpy(buffers[id].ptr,page,sizeof page);
            refresh--;
        }
        if(flipped) waitFlip();
        if(!flip(ctx,id)) break;
        flipped=1; id^=1;
    }
    if(flipped) waitFlip();
    ioPadEnd();
    sysUtilUnregisterCallback(0);
    fclose(pages); fclose(faces); fclose(intro);
    return running?5:0;
}
