#pragma once
#include "contact_rules.h"

// A zero-damage HitDef may carry MoveHit. The old exporter treated these
// actions as pictures, stripping the Clsn1 that gates the second state.
static int restore_contacts(Book *b,int slot) {
    if(slot==73) {
        for(int i=0;i<b->count;i++) {
            Technique *m=b->list+i;
            if(m->id!=1100 || m->key!=4) continue;
            for(int j=0;j<m->count;j++) {
                Part *s=m->part+j;
                if(s->kind!=1 || (s->id!=1150 && s->id!=1155)) continue;
                // 1150 binds to the root, 1155 inherits its last position.
                s->x=260;s->y=-87;s->path=ROOT_FLAME;
                if(s->id==1150) s->loopTime=14;
            }
            return 1;
        }
        return 0;
    }
    for(unsigned r=0;r<sizeof contact_books/sizeof *contact_books;r++) {
        if(contact_books[r].slot!=slot) continue;
        Technique *m=NULL;
        for(int i=0;i<b->count;i++) if(b->list[i].id==contact_books[r].parent) m=b->list+i;
        uLongf len;
        if(!m || b->size!=contact_books[r].base ||
           !overlay(ROOT "contact3932.bin",slot,&len,contact_books[r].crc) ||
           len!=(unsigned)contact_books[r].size || len>TECH_BYTES-b->size) return 0;
        memcpy(b->bytes+b->size,plane,len);
        b->size+=len;
        int puppets=slot==44 || slot==80;
        if(puppets) {
            // The master recovers at Time=100, independently of the puppets.
            m->duration=m->part[0].duration;
            for(int j=0;j<m->count;j++) {
                Part *s=m->part+j;
                if(s->kind!=9 || (s->id!=4300 && s->id!=1960)) continue;
                s->kind=TEMPLATE;s->path=PUPPET_RUN;s->limit=1;
                s->x=s->id==4300?20:-20;s->vx=40000;
            }
        }
        if(!puppets) {
            // Require the full 3000, but only spend the second PowerAdd on MoveHit.
            if(m->cost!=3000 || m->count>=TECH_PARTS || m->part[1].id!=m->id+1 ||
               m->part[1].limit!=(slot==55?-1250:-3250)) return 0;
            m->part[1].path=LINK_BODY;
            m->part[m->count++]=(Part){.kind=EVENT_TRACK,.near=ENTRY_POWER_OP,
                .id=m->id,.x=2000,.duration=1,.hidden=1,.count=m->part[0].count,
                .offset=m->part[0].offset};
            m->events++;
        }
        for(unsigned i=0;i<sizeof contact_clips/sizeof *contact_clips;i++) {
            if(contact_clips[i].slot!=slot) continue;
            int id=contact_clips[i].state;
            Part *s=NULL;
            if(puppets) {
                if(m->count>=TECH_PARTS) return 0;
                s=m->part+m->count++;
                *s=(Part){.id=id,.kind=TEMPLATE,.path=PUPPET_CHAIN,.limit=1,
                          .duration=contact_clips[i].time,.stun=15,.vx=8000,.push=-8000};
                s->damage=contact_clips[i].damage;s->chip=contact_clips[i].chip;
                s->attack=!!s->damage;
                if(id==4310) {
                    s->period=4;s->limit=0;s->duration=100;s->vx=20000;s->loopTime=12;
                } else if(id==1271) s->vx=0;
                else if(id%10==3) {s->attack|=4;s->push=-24000;s->lift=-20000;}
            } else {
                for(int j=0;j<m->count;j++)
                    if(m->part[j].id==id && m->part[j].kind==1) s=m->part+j;
                if(!s || s->damage || s->start!=30) return 0;
                s->path=LINK_START;s->attack=STATUS_HIT;s->limit=1;
                s->loopTime=id==1250?10:5;
                s->stun=id==1250?15:130;s->push=id==1250?-8000:0;
                if(id==1250) s->duration=m->part[0].duration-s->start;
            }
            s->pause=contact_clips[i].pause;s->targetPause=contact_clips[i].target;
            s->offset=contact_clips[i].offset;s->count=contact_clips[i].count;
            int age=0;
            for(int k=0;k<s->count;k++) {
                ArtFrame f;
                if(!tech_frame(b,s,age,&f,NULL) || f.element!=k ||
                   f.off<contact_books[r].base || f.off+4*f.w*f.h>s->offset) return 0;
                age+=f.time;
            }
            if(age!=contact_clips[i].time) return 0;
        }
        for(int j=0;j<m->count;j++) {
            Part *s=m->part+j;
            if(slot==55 && s->kind==1 && s->id==1811) {
                s->path=REPEAT_DASH;s->period=0;s->limit=0;
            }
            if(slot==93 && s->id==3280) s->loopTime=16;
        }
    }
    return 1;
}
