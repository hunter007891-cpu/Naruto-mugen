#pragma once
#include "timing_rules.h"

// Original frame offsets are relative to the selected actor's book.
// Append only the reset frame and the second AIR action. Never replace
// the source book or carry pointers into the decompression workspace.
static int restore_timing(Book *b,int slot) {
    for(unsigned k=0;k<sizeof windups/sizeof *windups;k++) {
        if(slot!=windups[k].slot) continue;
        uLongf len;
        if(!overlay(ROOT "timing3931.bin",slot,&len,windups[k].crc) || len<16) return 0;
        unsigned base=network32(plane),pix=network32(plane+4);
        unsigned count=network32(plane+8),duration=network32(plane+12);
        if(base!=(unsigned)b->size || len-16>TECH_BYTES-base || pix>=len-16 ||
           pix%4 || count!=8 || duration!=58) return 0;
        Technique *m=NULL;
        for(int i=0;i<b->count;i++) if(b->list[i].id==windups[k].state) m=b->list+i;
        if(!m || m->part[0].kind || m->part[0].damage!=160) return 0;
        memcpy(b->bytes+base,plane+16,len-16);
        b->size+=len-16;
        Part *a=m->part;
        a->offset=base+pix;a->count=count;a->duration=m->duration=duration;
        a->path=WINDUP;a->active=37;a->limit=1;a->hitmask=0;
        int age=0;
        for(unsigned j=0;j<count;j++) {
            ArtFrame f;
            if(!tech_frame(b,a,age,&f,NULL) || f.element!=(int)j ||
               f.off<(int)base || f.off+4*f.w*f.h>(int)(base+pix)) return 0;
            age+=f.time;
        }
        if(age!=(int)duration) return 0;
    }
    for(int i=0;i<b->count;i++) {
        Technique *m=b->list+i;
        if(slot==1 && m->id==18000) m->part[0].path=AIR_HOLD;
        for(unsigned k=0;k<sizeof flights/sizeof *flights;k++) {
            if(flights[k].slot!=slot || flights[k].state!=m->id) continue;
            for(int j=0;j<m->count;j++) {
                Part *a=m->part+j;
                if(!a->attack || a->id!=flights[k].helper || (a->kind&3)!=1) continue;
                a->path=flights[k].mode;a->loopTime=flights[k].loop;
                a->duration=flights[k].life;
                a->kind|=16; // one MoveContact per spawned entity
                a->limit=1;
                for(int z=0;z<4;z++) a->velocity[z][0]=-1;
                if(a->path==DELAYED) {
                    a->vx=4000;
                    a->velocity[0][0]=53-a->start;
                    a->velocity[0][1]=60000;
                    a->velocity[0][2]=0;
                }
            }
        }
    }
    return 1;
}
