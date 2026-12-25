#pragma once
// AIR "A" is additive. Never draw the dark backing rectangle as opaque.
static void draw_bound(Actor *p) {
    int move=move_index(p->state);
    int slot=move>=0?REST+1+move:p->pose?p->pose-1:
             p->state==IDLE?REST:p->state==WALK?STEP:p->state==JUMP?LEAP:-1;
    if(slot<0 || slot>REST+13 || (move<0 && slot>REST) || p->charging || p->dash) return;
    const BoundLayer *layer=p->cmd.layer+slot;
    int age=(move>=0 || !p->pose?p->elapsed:p->poseTime)-layer->delay;
    if(age<0 || !layer->count || layer->length<=layer->prefix) return;
    if(age>=layer->length) age=layer->prefix+(age-layer->prefix)%(layer->length-layer->prefix);
    const BoundFrame *a=layer->frames;
    while(age>=a->time) {age-=a->time;a++;}
    int sx=(int64_t)p->motion.sx*zoom*layer->sx/1000000;
    int sy=(int64_t)p->motion.sy*zoom*layer->sy/1000000;
    int left=project(p->x+4*p->dir*layer->x)+(int64_t)(p->dir>0?a->x:-a->x-a->w)*sx/1000;
    int top=ground+((int64_t)(p->y+4*layer->y)*zoom+(int64_t)a->y*sy)/1000;
    int mirror=(p->dir<0)^a->flip;
    for(int y=0;y<a->h;y++) {
        int y0=top+y*sy/1000,y1=top+(y+1)*sy/1000;
        if(y1<=0 || y0>=H) continue;
        for(int x=0;x<a->w;x++) {
            Pixel rgba=p->pixels[a->offset+y*a->w+(mirror?a->w-1-x:x)];
            if(!(rgba&255) || !(rgba>>8)) continue;
            int x0=left+x*sx/1000,x1=left+(x+1)*sx/1000;
            for(int j=y0<0?0:y0;j<y1 && j<H;j++) for(int k=x0<0?0:x0;k<x1 && k<W;k++) {
                Pixel dst=screen[j][k],c=air_add_rgb(dst,rgba>>8);
                screen[j][k]=(rgba&255)==255?c:blend(dst,c,rgba&255);
            }
        }
    }
}
