#pragma once
// Only templates reached through the mount's entry opt in. Other books can
// contain identical state numbers, including an unrelated projectile 3400.
static struct FreeShot *live_mount(Book *b) {
    for(int i=0;i<LIVE_PARTS;i++) {
        struct FreeShot *f=b->freeShot+i;
        if(f->move && f->mount) return f;
    }
    return NULL;
}

static void advance_mount(Book *b,Technique *m,struct FreeShot *f,Part *s,Actor *p,Actor *q) {
    int id=s->id,age=f->age,next=0;
    int riding=b->current && b->list[b->current-1].key>=RIDE;
    if(id==3437) {
        // The water projectile has its own clock, even when P1 dismounts.
        f->x+=f->dir*f->vx/1000;f->y+=f->vy/1000;
        if(f->count || f->y>=-80 || (wall(f->dir)-f->x)*f->dir<60 || age>=s->duration) {
            fire_cues(b,3438,0,0,0,0,NULL);f->move=0;
        }
        return;
    }
    if(id==3400) {
        if(age>=s->duration) {
            int k=template_index(m,3401);
            if(k>=0) f->life=m->part[k].far;
            helper_action(b,f,k);
        }
        return;
    }
    if(id==3402) {if(age>=s->duration) f->move=0;return;}
    if(f->life>0) f->life--;
    if(f->hurt && --f->hurt) return;
    if(!f->life || !f->hp || p->cmd.vars[2]==1) next=3402;
    else if(id==3480) next=3401;
    else if(id==3401 || id==3420 || id==3421) {
        if((q->x-f->x)*f->dir<-20) f->dir=-f->dir;
        int gap=((q->x-f->x)*f->dir-160-q->motion.front)/4;
        if(!riding) {
            if(id==3401 && gap>150 && tech_roll(b,1000)<50) next=3420;
            else if(gap>=0 && gap<=100 && q->y<-200 && tech_roll(b,1000)<20) next=3430;
            else if(gap>=50 && gap<=150 && tech_roll(b,1000)<20) next=3432;
            else if(gap>=150 && gap<=250 && tech_roll(b,1000)<20) next=3433;
            else if(age>=5 && gap>=0 && gap<=150 && q->y<0 && tech_roll(b,1000)<50) next=3440;
            else if(id==3421 || (id==3420 && gap<150)) next=3401;
        }
        if(id!=3401) {
            int vx=id==3420?p->motion.forward-4000:p->motion.back+4000;
            f->x=bound_position(f->x+f->dir*vx/1000,wall(-1)+160,wall(1)-160);
        }
    } else {
        if(id==3440 || id==3439) {
            if(id==3440 && age==1) f->vy=-36000;
            if(id==3439 && age==20) {f->vx=-16000;f->vy=-24000;}
            f->x=bound_position(f->x+f->dir*f->vx/1000,wall(-1),wall(1));
            f->y+=f->vy/1000;f->vy+=p->motion.gravity;
            if(age>=5 && f->y>=(id==3440?-40:-80)) next=3441;
            else if(id==3440 && f->y<-120 && abs(q->x-f->x)-160-q->motion.front>=400 &&
                    tech_roll(b,1000)<20) next=3439;
            if(age>180) next=3441;
        } else if(age>=s->duration) next=3401;
        if((id==3433 || id==3439) && age==20)
            spawn_from(b,f->move,template_index(m,3437),f->x+f->dir*280,f->y-400,f->dir);
    }
    if(next) {
        if(next!=3439) f->y=0;
        helper_action(b,f,template_index(m,next));
        if(next==3439) {f->vx=-8000;f->vy=-16000;}
    }
}

// CMD "s" is R3. The system pause button is never consumed here.
static int ride_input(Actor *p,int key,int held) {
    Book *b=&p->book;
    Technique *move=tech_current(b);
    int riding=move && move->key>=RIDE;
    int press=(held&R3) && !b->mountButton;
    b->mountButton=!!(held&R3);
    if(!riding && !press) return 0;
    struct FreeShot *f=live_mount(b);
    Technique *m=f?b->list+f->move-1:NULL;
    int id=f?m->part[f->part].id:0;
    if(!riding) {
        if(move || !f || f->y || p->state!=JUMP || p->y>=-20 ||
           id==3400 || id==3402 || id==3440 || id==3441) return 0;
        int gap=(p->x-f->x)*f->dir;
        if(gap<=-80 || gap>=140 || start_tech(p,RIDE,f->dir)<=0) return 0;
    } else if(!f || id==3402 ||
              (move->key==RIDE && b->tick>=5 && ((press && (held&DOWN)) || (key&UP)))) {
        b->current=0;action(p,JUMP);
        p->vy=key&UP?p->motion.jump:0;
        return 1;
    } else if(move->key==RIDE) {
        int button=key&OK?1:key&RANDOM?2:key&HELP?3:0;
        if(++b->tick>=move->duration) b->tick=0;
        if(id==3401 || id==3420 || id==3421) {
            int dir=(!!(held&RIGHT)-!!(held&LEFT))*f->dir;
            int next=dir>0?3420:dir<0?3421:3401;
            if(button && start_tech(p,RIDE+button,f->dir)>0) next=(int[]){0,3430,3432,3433}[button];
            if(next!=id) helper_action(b,f,template_index(m,next));
        }
    } else if(id==3480 || ++b->tick>=move->duration) {
        start_tech(p,RIDE,f->dir);
    } else tech_audio(b);
    p->dir=f->dir;
    int back=m->part[f->part].id==3421;
    p->x=bound_position(f->x+(back?-100:100)*f->dir,wall(-1),wall(1));
    p->y=f->y-(back || m->part[f->part].id==3420?508:528);
    p->subY=p->y*1000;p->subX=p->vx=p->vy=0;
    return 1;
}
