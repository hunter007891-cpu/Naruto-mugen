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
#define STB_VORBIS_NO_PUSHDATA_API
#include "stb_vorbis.c"
static stb_vorbis *stream;
static short effects[3][65536];
static short samples[4096];
static short linear[256];
static unsigned length[3],pos,next,available;
static int load_music(int i) {
    char path[128];
    if(i>=100) mod_path(path,1,i-100,"music.ogg");
    else snprintf(path,sizeof path,ROOT "music%d.ogg",i);
    stream=stb_vorbis_open_filename(path,NULL,NULL);
    return stream!=NULL;
}
void sound_end(void) {
    if(enabled) {
        audioPortStop(number);
        audioPortClose(number);
        audioQuit();
        enabled=0;
    }
    if(stream) stb_vorbis_close(stream);
    stream=NULL;track=-1;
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
    if(audioInit()) return 0;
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
    int bg=m->screen==FIGHT?(game.finished && game.endTick>=96?32:m->stage>=BASE_MAPS?100+m->stage:3+m->stage):m->screen==PICK || m->screen==STAGE || m->screen==READY;
    if(bg!=track) {
        track=bg;
        if(stream) stb_vorbis_close(stream);
        if(!load_music(track) && track>=3 && track<100) load_music(2);
        available=next=0;
    }
    static unsigned cursor[2],clip[2],event[2],offset[2];
    if(m->screen==FIGHT) {
        playing=-1;
        for(int i=0;i<2;i++) {
            if(game.delay==game.introLength && game.delay) {cursor[i]=24000;event[i]=0;}
            if(game.p[i].event) {
                event[i]=game.p[i].event;
                offset[i]=0;
                game.p[i].event=0;
            }
            if(game.p[i].cue) {
                clip[i]=game.p[i].cue-1;
                cursor[i]=0;
            }
        }
    } else {
        for(int i=0;i<2;i++) {
            event[i]=offset[i]=clip[i]=0;
            cursor[i]=24000;
        }
        if(effect>=0) {playing=effect;pos=0;}
    }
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
                available=stream?2*stb_vorbis_get_samples_short_interleaved(stream,1,samples,4096):0;
                if(!available) {if(stream) stb_vorbis_seek_start(stream);samples[0]=0;available=2;}
            }
            float value=samples[next++/2]*v[MUSIC];
            if(playing>=0 && pos<length[playing]) value+=effects[playing][pos++]*v[EFFECT];
            if(m->screen==FIGHT && !game.paused) for(int side=0;side<2;side++) {
                Actor *a=game.p+side;
                if(event[side]) {
                    unsigned k=event[side]-1;
                    if(offset[side]/4<a->eventLength[k])
                        value+=linear[a->samples[k][offset[side]++/4]]*v[EFFECT];
                    else event[side]=0;
                }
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
