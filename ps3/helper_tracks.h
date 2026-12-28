#pragma once
#include "helper_gates.h"
#include "helper_landing.h"

// Extend only the selected actor's book. AIR offsets in the compressed
// landing clip are relative to the beginning of its own pixel data.
static int land_helper(Actor *p,Technique *m,int j,int floor) {
    Book *b=&p->book;
    Part *a=m->part+j;
    int size=LAND_PIXELS+40*LAND_COUNT;
    if(m->count>=TECH_PARTS || b->size>TECH_BYTES-size || a->id!=LAND_PART) return 0;
    int age=0,gravity=p->motion.gravity;
    for(;age<=a->duration;age++)
        if(a->y*4+travel(a,age,a->vy,2)+fall_offset(a,age,gravity)>=-4*floor) break;
    if(!age || age>a->duration) return 0;
    uLongf len=size;
    U8 *dst=b->bytes+b->size;
    if(uncompress(dst,&len,landing_data,sizeof landing_data)!=Z_OK || len!=size) return 0;
    for(int k=0;k<LAND_COUNT;k++) {
        U8 *f=dst+LAND_PIXELS+40*k;
        unsigned off=network32(f)+b->size;
        f[0]=off>>24;f[1]=off>>16;f[2]=off>>8;f[3]=off;
    }
    m->airPart=j+1;m->gravity=gravity;
    a->duration=age;
    Part *tail=m->part+m->count++;
    *tail=(Part){.kind=1,.id=LAND_STATE,.offset=b->size+LAND_PIXELS,.count=LAND_COUNT,
                 .start=a->start+age,.duration=LAND_TICKS,.vx=LAND_VX};
    for(int k=0;k<4;k++) tail->velocity[k][0]=-1;
    b->size+=size;
    m->landing=m->count;m->friction=p->motion.friction;
    m->landX=4*a->x+travel(a,age,a->vx,0);
    return tail->start+tail->duration;
}

// Resolve literal repeated ChangeAnim at load time. The AIR cursor restarts
// each tick, but the root's Time and the helper's own clock keep advancing.
static int prepare_helpers(Actor *p,int slot) {
    Book *b=&p->book;
    for(unsigned r=0;r<sizeof helper_gates/sizeof *helper_gates;r++) {
        const struct HelperGate *g=helper_gates+r;
        if(g->slot!=slot || !(g->element || g->shift)) continue;
        for(int i=0;i<b->count;i++) {
            Technique *m=b->list+i;
            Part *body=m->part;
            if(m->id!=g->state || body->kind || body->id!=m->id || body->start || body->attack || m->hold) continue;
            for(int j=1;j<m->count;j++) {
                Part *a=m->part+j;
                if(a->id!=g->part || a->kind!=1 || !a->attack) continue;
                if(g->shift) {m->anchor=j+1;m->shift=g->shift;}
                if(!g->element || g->element>body->count || a->start>=g->pinStart) break;
                ArtFrame f;
                int offset=0;
                for(int k=1;k<g->element;k++) {
                    if(!tech_frame(b,body,offset,&f,NULL)) return 0;
                    offset+=f.time;
                }
                if(offset>=body->duration) return 0;
                int end=a->start+a->duration;
                if(g->follow) {
                    int k=0;
                    for(;k<m->count;k++) {
                        Part *t=m->part+k;
                        if(t->kind==1 && t->id==g->follow && t->start==end) {
                            end+=t->duration;break;
                        }
                    }
                    if(k==m->count) break;
                }
                if(g->floor) {
                    if(slot!=LAND_SLOT || !(end=land_helper(p,m,j,g->floor))) return 0;
                }
                m->pinStart=g->pinStart;m->pinEnd=end;m->pinAge=offset;
                int finish=end+body->duration-offset-1;
                if(finish>m->duration) m->duration=finish;
                break;
            }
        }
    }
    return 1;
}
