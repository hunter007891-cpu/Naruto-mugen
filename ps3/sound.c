#include "sound.h"
#include "fight.h"
#include <audio/audio.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "paths.h"

static audioPortConfig port;
static u32 number;
static int enabled,idx,track=-1,playing=-1;
static FILE *streams[3];
static short effects[3][65536];
static unsigned char samples[4096];
static short linear[256];
static unsigned length[3],pos,next,available;
static int load_music(int i) {
    char path[120];
    snprintf(path,sizeof path,ROOT "music%d.pcm",i);
    streams[i]=fopen(path,"rb");
    return streams[i]!=NULL;
}
void sound_end(void) {
    if(enabled) {
        audioPortStop(number);
        audioPortClose(number);
        audioQuit();
        enabled=0;
    }
    for(int i=0;i<3;i++) if(streams[i]) {
        fclose(streams[i]);
        streams[i]=NULL;
    }
}
int sound_init(void) {
    for(int i=0;i<256;i++) {
        int u=i^255;
        int v=(((u&15)*8+132)<<((u>>4)&7))-132;
        linear[i]=(u&128)?-v:v;
    }
    for(int i=0;i<3;i++) {
        char path[120];
        snprintf(path,sizeof path,ROOT "sfx%d.pcm",i);
        FILE *f=fopen(path,"rb");
        if(!f) return 0;
        length[i]=fread(effects[i],sizeof(short),65536,f);
        fclose(f);
    }
    if(!load_music(0)||!load_music(1)||!load_music(2)||audioInit()) return 0;
    audioPortParam param={0};
    param.numChannels=AUDIO_PORT_2CH;
    param.numBlocks=AUDIO_BLOCK_32;
    param.level=1;
    if(audioPortOpen(&param,&number)) {audioQuit();return 0;}
    if(audioGetPortConfig(number,&port)||audioPortStart(number)) {
        audioPortClose(number);audioQuit();return 0;
    }
    enabled=1;
    return 1;
}
void sound_update(const Menu *m,int effect) {
    if(!enabled) return;
    int bg=m->screen==FIGHT?2:m->screen==PICK || m->screen==STAGE || m->screen==READY;
    if(bg!=track) {
        track=bg;
        rewind(streams[track]);
        available=next=0;
    }
    static unsigned cursor[2],clip[2];
    if(m->screen==FIGHT) {
        playing=-1;
        for(int i=0;i<2;i++) {
            if(game.delay==INTRO_TICKS) cursor[i]=24000;
            if(game.p[i].cue) {
                clip[i]=game.p[i].cue-1;
                cursor[i]=0;
            }
        }
    } else if(effect>=0) {playing=effect;pos=0;}
    const uint8_t *v=m->cfg.value;
    float volume=0.398107f*v[SOUND]*v[MASTER]/(400.f*32768.f);
    int read=*(volatile u64 *)(uintptr_t)port.readIndex;
    // Stay eight 256-sample blocks ahead of the audio port, even after a slow load.
    if(((idx-read+32)%32)>12 || idx==read) idx=(read+1)%32;
    while(((idx-read+32)%32)<9) {
        float *dst=(float *)(uintptr_t)port.audioDataStart+idx*512;
        for(int i=0;i<256;i++) {
            if(next>=available) {
                next=0;
                available=2*fread(samples,1,4096,streams[track]);
                if(!available) {rewind(streams[track]);samples[0]=255;available=2;}
            }
            float value=linear[samples[next++/2]]*v[MUSIC];
            if(playing>=0 && pos<length[playing]) value+=effects[playing][pos++]*v[EFFECT];
            if(m->screen==FIGHT && !game.paused) for(int side=0;side<2;side++) {
                Actor *a=game.p+side;
                unsigned j=clip[side];
                if(cursor[side]/3<a->length[j])
                    value+=a->clips[j][cursor[side]++/3]*v[EFFECT];
            }
            value*=volume;
            if(value>1) value=1;
            if(value< -1) value=-1;
            *dst++=value; *dst++=value;
        }
        idx=(idx+1)%32;
    }
}
