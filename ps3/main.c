#include <sys/stat.h>
#include <stdio.h>
#include <malloc.h>
#include <stdlib.h>
#include <string.h>
#include <time.h>
#include <lv2/systime.h>
#include <io/pad.h>
#include <sysutil/sysutil.h>
#include "rsxutil.h"
#include "view.h"
#include "sound.h"
#include "paths.h"
#include "fight.h"

static int running=1;
static void event(u64 status,u64 arg,void *data) {
    if(status==SYSUTIL_EXIT_GAME) running=0;
}
static int poll_pad(int player,const Menu *m,int *raw) {
    static int age[2];
    padData p={0};
    int last=*raw;
    if(ioPadGetData(player,&p)!=0) *raw=0;
    else if(p.len>0) {
        *raw=p.BTN_UP | p.BTN_DOWN<<1 | p.BTN_LEFT<<2 | p.BTN_RIGHT<<3 |
             p.BTN_CROSS<<4 | p.BTN_CIRCLE<<5 | p.BTN_SQUARE<<6 | p.BTN_TRIANGLE<<7 |
             p.BTN_L1<<8 | p.BTN_R1<<9 | p.BTN_L2<<10 | p.BTN_R2<<11 |
             p.BTN_START<<12 | p.BTN_SELECT<<13 | p.BTN_L3<<14 | p.BTN_R3<<15;
        if(m->cfg.value[ANALOG] && p.len>=8) {
            if(p.ANA_L_H<50) *raw|=LEFT;
            if(p.ANA_L_H>205) *raw|=RIGHT;
            if(p.ANA_L_V<50) *raw|=UP;
            if(p.ANA_L_V>205) *raw|=DOWN;
        }
    }
    int edge=*raw & ~last;
    if(last!=*raw || !(*raw&15)) age[player]=0;
    else if(m->screen!=FIGHT && ++age[player]>=21 && !(age[player]%(10-3*m->cfg.value[REPEAT]))) edge|=*raw&15;
    int key=edge&0xf00f;
    for(int i=0;i<8;i++) if(edge&(OK<<m->cfg.map[player][i])) key|=OK<<i;
    return key;
}
static void startup(const char *step,unsigned w,unsigned h) {
    FILE *log=fopen(ROOT "startup.txt","w");
    if(log) {
        fprintf(log,"Battle Climax 0.39.23 | %s | %ux%u\n",step,w,h);
        fclose(log);
    }
}

// Keep simulation, UI and camera in 720p coordinates. Scale only the final blit.
static void present(gcmContextData *ctx,rsxBuffer *out,u32 source) {
    if(out->width==W && out->height==H) {
        rsxSetTransferImage(ctx,GCM_TRANSFER_MAIN_TO_LOCAL,out->offset,W*4,0,0,
                            source,W*4,0,0,W,H,4);
        return;
    }
    gcmTransferScale scale={0};
    gcmTransferSurface surface={0};
    scale.conversion=GCM_TRANSFER_CONVERSION_TRUNCATE;
    scale.operation=GCM_TRANSFER_OPERATION_SRCCOPY;
    scale.format=GCM_TRANSFER_SCALE_FORMAT_X8R8G8B8;
    scale.clipW=scale.outW=out->width;
    scale.clipH=scale.outH=out->height;
    scale.ratioX=rsxGetFixedSint32((float)W/out->width);
    scale.ratioY=rsxGetFixedSint32((float)H/out->height);
    scale.inW=W;scale.inH=H;scale.pitch=W*4;
    scale.origin=GCM_TRANSFER_ORIGIN_CORNER;
    scale.interp=GCM_TRANSFER_INTERPOLATOR_LINEAR;
    scale.offset=source;
    surface.format=GCM_TRANSFER_SURFACE_FORMAT_A8R8G8B8;
    surface.pitch=out->width*4;
    surface.offset=out->offset;
    rsxSetTransferScaleMode(ctx,GCM_TRANSFER_MAIN_TO_LOCAL,GCM_TRANSFER_SURFACE);
    rsxSetTransferScaleSurface(ctx,&scale,&surface);
}

int main(void) {
    Menu m={0};
    defaults(&m.cfg);
    mkdir(ROOT "chars",0755);mkdir(ROOT "stages",0755);mkdir(ROOT "sound",0755);
    startup("catalogo",0,0);
    scan_catalog();
    settings_file(&m.cfg,ROOT "menu.cfg",0);
    m.seed=(unsigned)time(NULL);
    startup("recursos",0,0);
    if(!init_view()) return 1;
    startup("memoria RSX",0,0);
    // One 1 MiB command buffer. Pixel staging is mapped separately below.
    const u32 hostSize=8*1024*1024;
    void *host=memalign(1024*1024,hostSize);
    if(!host) return 2;
    gcmContextData *ctx=initScreen(host,hostSize);
    rsxBuffer buffers[2];
    u16 w=0,h=0;
    startup("video",0,0);
    if(!ctx || !getResolution(&w,&h) || !w || !h) return 3;
    startup("DMA",w,h);
    // Alternate staging areas so the PPU never modifies a pending DMA source.
    const u32 stride=4*1024*1024;
    u32 *staging=memalign(1024*1024,stride*2),offset;
    if(!staging || gcmMapMainMemory(staging,stride*2,&offset)!=0) return 4;
    startup("buffers",w,h);
    for(int i=0;i<2;i++) if(!makeBuffer(&buffers[i],w,h,i)) return 5;
    startup("controle e audio",w,h);
    ioPadInit(2);
    sysUtilRegisterCallback(0,event,NULL);
    int sound_ok=sound_init();
    int pads[2]={0},id=0,flipped=0,splash=0,loading=0,intro=0,refresh=2;
    unsigned tick=0;
    uint64_t lastTime=0;
    startup("primeiro quadro",w,h);
    while(running && !m.quit) {
        sysUtilCheckCallback();
        int old[2]={pads[0],pads[1]};
        int k1=poll_pad(0,&m,pads),k2=poll_pad(1,&m,pads+1);
        int k=k1?k1:k2;
        if(m.screen==PICK && (k1 || k2)) {
            padInfo info={0};
            if(!ioPadGetInfo(&info) && info.connected>=2)
                k=control_owner(&m)?k2:k1;
        }
        int inBattle=m.screen==FIGHT;
        int effect=-1;
        if(m.screen==TEST_PAD && (old[0]!=pads[0]||old[1]!=pads[1])) refresh=2;
        if(splash<210) {
            if((k&START) && splash<180) splash=180;
        } else if(m.screen==READY) {
            refresh=2;
            if(k&BACK) {
                move_menu(&m,BACK);
                effect=2;
            } else {
                int phase=loading/LOAD_TICKS;
                int actor=phase==LOAD_P1 || phase==LOAD_P2;
                int interval=actor?STEP_TICKS:LOAD_TICKS;
                int step=(loading%LOAD_TICKS)/interval;
                ++loading;
                if(loading%interval==0) {
                    padInfo info={0};
                    int second=phase==LOAD_CAMERA && !ioPadGetInfo(&info) && info.connected>=2;
                    intro=0;
                    lastTime=0;
                    if(!load_fight_step(&m,phase,step,second,prepare_stage)) {
                        static const char *errors[]={"camera","P1","P2","imagem do mapa","inicio"};
                        char message[96];
                        snprintf(message,sizeof message,"erro %s %s",errors[phase],m.loadDetail?m.loadDetail:"");
                        fight_checkpoint(&m,message);
                        m.screen=STAGE;
                        effect=2;
                    }
                }
            }
            if(m.screen!=READY && m.screen!=FIGHT) {
                release_battle();
                memset(&game,0,sizeof game);
            }
        } else if(m.screen==FIGHT) {
            int shoulders=L3|R3|PREV|NEXT|FAST_LEFT|FAST_RIGHT;
            k1&=~shoulders;k2&=~shoulders;
            int held[2]={pads[0]&15,pads[1]&15};
            for(int i=0;i<2;i++) if(pads[i]&(OK<<m.cfg.map[i][1])) held[i]|=BACK;
            for(int i=0;i<2;i++) if(pads[i]&(OK<<m.cfg.map[i][7])) held[i]|=FAST_LEFT;
            // Preserve simultaneous face buttons through the user's remapping.
            for(int i=0;i<2;i++) for(int j=0;j<4;j++)
                if(pads[i]&(OK<<m.cfg.map[i][j])) held[i]|=OK<<j;
            for(int i=0;i<2;i++) {
                if(pads[i]&(OK<<m.cfg.map[i][4])) held[i]|=PREV;
                if(pads[i]&(OK<<m.cfg.map[i][5])) held[i]|=NEXT;
                if(pads[i]&(OK<<m.cfg.map[i][6])) held[i]|=FAST_RIGHT;
                if(pads[i]&R3) held[i]|=R3;
            }
            uint64_t now=sysGetSystemTime();
            effect=timed_fight(&m,k1,k2,held,lastTime?(unsigned)(now-lastTime):16667);
            lastTime=now;refresh=2;
        } else if(k) {
            intro=0;refresh=2;
            int prev_screen=m.screen;
            effect=move_menu(&m,k);
            if(m.screen==READY) {loading=0;effect=-1;}
            if(m.screen==PICK && (prev_screen==HOME || prev_screen==RULES || prev_screen==READY)
                && m.cfg.value[MOTION]) intro=start_reveal();
            if(m.status==SAVE || m.status==LOAD) {
                int save=m.status==SAVE;
                m.status=settings_file(&m.cfg,ROOT "menu.cfg",save)?(save?2:3):-1;
            }
        }
        if(inBattle && m.screen!=FIGHT) {
            release_battle();
            memset(&game,0,sizeof game);
            refresh=2;lastTime=0;
        }
        sound_update(&m,effect);
        u32 *dst=staging+id*(stride/4);
        int changed=intro && animate_intro(dst);
        if(splash<210) {
            opening(dst,&m,splash++,pads,sound_ok);
            changed=1;
        } else if(m.screen==READY) {
            versus(dst,&m,loading);
            changed=1;
        } else if(!changed) {
            intro=0;
            int moving=m.cfg.value[MOTION] && !m.help &&
                       (m.screen==HOME || m.screen==RULES || m.screen==SETTINGS);
            if(refresh || moving) {
                render(dst,&m,tick,pads,sound_ok);
                if(refresh) refresh--;
                changed=1;
            }
        }
        if(flipped) waitFlip();
        if(changed) present(ctx,&buffers[id],offset+id*stride);
        if(!flip(ctx,id)) {startup("falha no flip",w,h);break;}
        if(!inBattle && m.screen==FIGHT) fight_checkpoint(&m,"luta iniciada");
        if(!flipped) startup("executando",w,h);
        flipped=1;id^=1;tick++;
    }
    if(flipped) waitFlip();
    sound_end();close_view();ioPadEnd();sysUtilUnregisterCallback(0);
    gcmUnmapIoAddress(offset);free(staging);
    return running && !m.quit?6:0;
}
