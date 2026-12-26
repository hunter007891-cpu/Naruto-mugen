"""Index playable command paths, preserving source state IDs and AIR timing."""
import re, struct, zlib, sys
from pathlib import Path
import branch_tracks as bt
import bound_helpers as bh
import capture_states as cs
import helper_timing as ht
from PIL import Image
from tech_timing import MAX_PARTS, spawn_times, coordinate, fall_time, super_pause, dynamic_damage
from io import StringIO
from normal_routes import transitions
from form_rules import FORMS, form_matches, resolve_animation, slide_y
from combat_assets import actions
from motion import fields, impact, hit_values, reaction
from assets import SFF
from hud import bank,pcm
from cancels import definition,field,sources

def num(v,d=0):
    try: return int(v)
    except (TypeError,ValueError): return d

def speed(v):
    try: return int(max(-100,min(100,float(v)))*4000)
    except (TypeError,ValueError): return 0

def pair(v):
    items=v.split(',')
    return num(items[0]),num(items[1]) if len(items)>1 else 0

def pack(*v): return struct.pack('>'+str(len(v))+'i',*v)

def controls(body):
    return [fields(b) for b in re.split(r'(?m)^\s*\[state\b',body)[1:]]

def time(v,clip):
    if v in ('1','!time'):return 0
    if m:=re.fullmatch(r'time\s*>=\s*(\d+)',v):return int(m[1])
    m=re.fullmatch(r'(time|animelem)\s*=\s*(\d+)',v)
    if not m:return None
    if m[1]=='time':return int(m[2])
    return sum(max(1,row[3]) for row in clip[:int(m[2])-1])

def command_list(folder,is_giant=False,active_form=0):
    cmd,linked=sources(folder)
    names={}
    for block in re.split(r'(?m)^\s*\[command\]',cmd)[1:]:
        h=fields(block.split('[')[0]); seq=re.sub(r'[\s~$/]','',h.get('command',''))
        m=re.fullmatch(r'd,d([fb]),\1,([abc])',seq) or re.fullmatch(r'd,([fb]),([abc])',seq)
        if re.fullmatch('d,[abc]',seq):names[h.get('name','').strip('"')]=7+'abc'.index(seq[-1])
        if m:names[h.get('name','').strip('"')]=(1 if m[1]=='f' else 4)+'abc'.index(m[2])
    # Giants route their actual player inputs through a negative CNS state.
    # Some also carry unrelated template commands in their CMD.
    giant=[b for b in re.split(r'(?m)^\s*\[state\b',linked)[1:]
           if re.search(r'stateno\s*=\s*3401\b',b) and re.search(r'command\s*=\s*"',b)]
    blocks=giant if is_giant and any(re.search(r'value\s*=\s*3430\b',b) for b in giant) else re.split(r'(?m)^\s*\[state\b',cmd)[1:]
    for block in blocks:
        h=fields(block)
        if h.get('type')!='changestate':continue
        n=num(h.get('value')); c=re.search(r'\bpower\s*>=\s*(\d+)',block)
        if not n or not c:continue
        label=block.split(']')[0].partition(',')[2].strip()
        buttons=re.findall(r'command\s*=\s*"([^"]+)"',block)
        key=next((names[name] for name in buttons if name in names),0)
        if 'holddown' in buttons:
            key=next((7+'abc'.index(name) for name in buttons if name in ('a','b','c')),0)
        if not key:continue
        # Positive form flags cannot be assumed true in the initial form.
        if not form_matches(folder.name,block,active_form):continue
        if re.search(r'statetype\s*=\s*a\b',block):continue
        yield n,int(c[1]),key,label

def compile_book(folder,report,index,side=160,is_giant=False,attacks=(),deferred=(),extend=(),capture_set=(),compact_fx=False,summons=(),isolated=None,linked=None,carry=None):
    dest,report=report,StringIO()
    overflow=False
    files,definition_text=definition(folder)
    def resource(key):
        return files[field(definition_text,key).strip('"')]
    _,text=sources(folder)
    # Select the startup form for literal conditional sprite and damage selectors.
    from tech_timing import base_expressions
    active_form=FORMS[index-134][1] if index>=134 else 0
    text=base_expressions(text,folder.name)
    if linked:text=ht.prepare(text)
    # Startup offsets that are never assigned in this fighter's states.
    zero_offsets=set()
    for v in (11,14):
        if not re.search(r'(?m)^\s*(?:v\s*=\s*'+str(v)+r'\s*$|var\('+str(v)+r'\)\s*[:]?=)',text):
            zero_offsets.add(v)
            text=re.sub(r'(?m)^([ \t]*anim\s*=\s*\d+)\s*\+\s*\(?var\('+str(v)+r'\)\)?[ \t]*$',r'\1',text)
    if folder.name=='Boruto time skip':
        def jogan(m):
            return m[1]+str(int(m[2])+(10000 if active_form==7 else 0))
        text=re.sub(r'(?m)^([ \t]*(?:anim|value)\s*=\s*)(\d+)\s*\+\s*\(var\(7\)\s*\*\s*10000\)[ \t]*$',jogan,text)

    sections=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states={}
    for state,body in zip(sections[1::2],sections[2::2]):
        states.setdefault(state,body)
    flags={}
    invisible={}
    clips=actions(resource('anim'),True,blend_flags=flags,first=True,collision_only=invisible)
    sff=SFF(resource('sprite'))
    snd=bank(resource('sound'))
    # One stream per fighter. Identical sprites and audio are stored once.
    data=bytearray()
    cache={}
    moves=[]
    used=set()
    def sprite(key,scale,flip,cap):
        ident=key,scale,cap
        if ident in cache:return cache[ident]
        if min(key)<0:return (0,1,1,0,0,1000)
        im,x,y=sff.sprite(key)
        bounds=im.getbbox()
        if not bounds:return (0,1,1,0,0,1000)
        im=im.crop(bounds)
        x-=bounds[0];y-=bounds[1]
        # Keep original coordinates for CLSN. Only resample large textures.
        factor=min(scale,cap/max(im.size))
        if factor<=0:raise ValueError
        w,h=[max(1,round(v*factor)) for v in im.size]
        if im.size!=(w,h):im=im.resize((w,h),Image.Resampling.LANCZOS)
        rec=len(data),w,h,round(x*scale),round(y*scale),round(1000*scale/factor)
        if rec[-1]>64000:raise ValueError
        data.extend(im.tobytes());cache[ident]=rec
        return rec
    animations={}
    def pictures(anim,scale,attack,first=0):
        sig=anim,scale,attack,first
        if sig in animations:return animations[sig]
        frames=clips[anim][first:]
        if not frames or len(frames)>256:raise ValueError
        # Retry wide new beams alone before reducing existing fighter textures.
        cap=72 if compact_fx and attack and any(len(r[5])>16 for r in frames) else side
        rows=[]
        for j,(key,x,y,t,flip,hit,hurt) in enumerate(frames):
            try:off,w,h,ax,ay,ratio=sprite(key,scale,flip,cap)
            except KeyError as err:
                # Some original SFFs omit the last, non-colliding tail.
                # Keep the AIR duration. Never borrow a different sprite.
                if not (extra_capture and attack and j and j==len(frames)-1 and
                        not hit and not hurt and err.args==(key,)):raise
                print(index,anim,key,'missing empty tail',t,file=sys.stderr)
                off,w,h,ax,ay,ratio=sprite((-1,-1),1,False,cap)
            boxes=hit if attack else []
            if linked and attack and scale!=1:
                # Explicit helper size.xscale/yscale affects both the visible
                # sprite and collision rectangles, unlike AngleDraw.
                boxes=[tuple(round(v*scale) for v in box) for box in boxes]
                hurt=[tuple(round(v*scale) for v in box) for box in hurt]
            if len(boxes)>64 or len(hurt)>64:raise ValueError
            rows.append(pack(off,w,h,round(x*scale)+(ax-round(w*ratio/1000) if flip else -ax),
                         round(y*scale)-ay,ratio,int(flip)|flags.get((anim,j+first),0),min(600,t) if t>0 else 1,len(boxes),len(hurt))+
                         b''.join(pack(*b) for b in boxes+hurt))
        pos=len(data);data.extend(b''.join(rows))
        animations[sig]=pos,len(rows)
        return animations[sig]
    def rotating(clip,scale,spin,duration):
        key,x,y,_,flip,hit,hurt=clip[0]
        if len(clip)!=1 or x or y or flip or hit or hurt:raise ValueError
        mult,angle,step=spin
        rows=[]
        for phase,w,rgba in bh.rotations(sff,key,scale*mult,angle,step,duration):
            ident=key,scale*mult,phase
            if ident not in cache:
                cache[ident]=len(data)
                data.extend(rgba())
            rows.append(pack(cache[ident],w,w,-(w//2),-(w//2),1000,2,1,0,0))
        pos=len(data);data.extend(b''.join(rows))
        return pos,duration
    def sound(v):
        m=re.fullmatch(r's\s*(\d+)\s*,\s*(\d+)',v)
        if not m:return (0,0)
        pair=tuple(map(int,m.groups()))
        if pair not in snd:return (0,0)
        if pair not in cache:
            try: wave=pcm(snd[pair])
            except Exception:return (0,0)
            cache[pair]=(len(data),len(wave)//2);data.extend(wave)
        return cache[pair]
    def visit(n,start,kind,x,y,scale,depth,seen,rx=0,ry=0,prior=-1,parent=None,anchor=0,required=0):
        nonlocal reason
        if n in seen or depth>7 or len(tracks)>=MAX_PARTS or start>480 or n not in states:return
        if not n.isdigit() or int(n)>2147483647 or max(abs(x),abs(y))>10000:return
        body=states[n]
        if extra_capture and parent:
            body=bh.resolve_form(body,form_matches(folder.name,'var(2)=1',active_form))
        head=fields(body.split('[')[0])
        ctrls=controls(body)
        if not depth and carry and int(n) in carry:ctrls.append(carry[int(n)])
        anim=resolve_animation(head,ctrls,prior)
        if not depth and anim<0: # command_list admits only grounded starters
            ground=re.fullmatch(r'ifelse\(pos\s+y\s*([<=])\s*0,\s*(\d+),\s*(\d+)\)',head.get('anim',''))
            if ground:anim=int(ground[2 if ground[1]=='=' else 3])
        if isinstance(linked,list):
            for c in ctrls:
                if (c.get('type')=='changeanim' and bt.compact(c.get('trigger1',''))=='time=0'
                    and bt.compact(c.get('triggerall',''))=='var(2)=1' and c.get('value','').isdigit()
                    and form_matches(folder.name,'var(2)=1',active_form)):
                    anim=int(c['value'])
        clip=clips.get(anim,[])
        root=not depth
        if root and isolated:
            clip=clips[anim]=cs.jump_clip(ctrls,anim,clip)
        follow_contact=None
        if expanded and kind==1 and parent:
            follow_contact=next((c.get('value') for c in ctrls if c.get('type')=='changestate'
                and c.get('trigger1')=='movecontact' and c.get('value') in states),None)
        opener=expanded and kind==1 and parent and any(
            re.fullmatch(r'helper\('+n+r'\),\s*movehit',c.get('trigger1','')) for c in parent[2])
        bound_art=False
        # Some projectile controllers put Clsn1 on a zero-time, empty
        # sprite. A BindToParent child supplies the actual looping pixels.
        # Fixed BindToParent offsets move the pixels, never the parent's
        # Clsn1. Reject expressions rather than treating them as zero.
        if kind and not clip and anim in invisible:
            for h in ctrls:
                if h.get('type')!='helper' or time(h.get('trigger1',''),[])!=0 or pair(h.get('pos','0,0'))!=(0,0):continue
                child=states.get(h.get('stateno'),'')
                cc=controls(child)
                bind=next((c for c in cc if c.get('type')=='bindtoparent' and c.get('trigger1')=='1'),None)
                if not bind or not re.fullmatch(r'-?\d+\s*,\s*-?\d+',bind.get('pos','0,0')):continue
                bx,by=pair(bind.get('pos','0,0'))
                visual=num(fields(child.split('[')[0]).get('anim'),-1)
                if not clips.get(visual):continue
                mult=next((c.get('scale','1').split(',')[0] for c in cc if c.get('type')=='angledraw'),'1')
                try: mult=float(mult)
                except ValueError:continue
                if not 0<mult<=4:continue
                scale*=mult
                bound_art=True
                hitbox,hurtbox=invisible[anim]
                anim=-1000000-int(n)
                clip=[(g,dx+round(bx/scale),dy+round(by/scale),t,flip,hitbox,hurtbox)
                      for g,dx,dy,t,flip,*_ in clips[visual]]
                clips[anim]=clip
                for j in range(len(clip)):flags[anim,j]=flags.get((visual,j),0)
                break
        # Some stationary beams use a collision-only AIR and a visible
        # sibling on the same parent. Both must be spawned on the same tick.
        sustained=False
        if not clip and kind and anim in invisible and parent and any(
                c.get('type')=='bindtoparent' and c.get('trigger1')=='1' for c in ctrls):
            for c in parent[2]:
                if c.get('type')!='helper' or c.get('stateno')==n:continue
                if time(c.get('trigger1',''),[])!=start-parent[3]:continue
                other=states.get(c.get('stateno'),'')
                if not clips.get(num(fields(other.split('[')[0]).get('anim'),-1)):continue
                if not any(b.get('type')=='bindtoparent' for b in controls(other)):continue
                sustained=True
                clip=clips[anim]=[((-1,-1),0,0,1,False,*invisible[anim])]
                break
        if not clip:
            if not depth:reason='animacao_indisponivel'
            return
        if not depth:reason='sem_hitdef_e_clsn1'
        hit=next((c for c in ctrls if c.get('type')=='hitdef'),None)
        vals=hit_values(body,False) if hit else (0,0,0,0)
        delta=0
        if hit and not vals[0]:
            dmg,guard,delta=dynamic_damage(hit.get('damage',''))
            vals=dmg,guard,*vals[2:]
        # A zero-damage opener can gate a subsequent state through MoveHit.
        contact_only=hit and hit.get('damage')=='0' and any(
            c.get('type')=='changestate' and c.get('triggerall')=='movehit'
            and time(c.get('trigger1',''),clip) for c in ctrls)
        # Status moves deliberately deal zero damage. Only enable them
        # when the original HitDef supplies a real hold or target timer.
        status=grab=0
        victim=[]
        scene=0
        if hit and key<=9 and not kind and (not depth or (expanded and charge)) and not vals[0] and not contact_only and any(row[5] for row in clip):
            pauses=pair(hit.get('pausetime','0,0'))
            target=next((c for c in ctrls if c.get('type')=='targetstate' and
                        re.sub(r'\s+','',c.get('trigger1',''))=='movehit=1'),None)
            if target:
                exits=[time(c.get('trigger1',''),[]) for c in controls(states.get(target.get('value'),''))
                       if c.get('type') in ('changestate','selfstate')]
                status=next((t for t in exits if t and t<=90),0)
            elif 0<pauses[1]<=120 and not pauses[0] and not hit.get('p1stateno') and not hit.get('p2stateno'):
                status=vals[3]
            child=states.get(hit.get('p1stateno'),'')
            if child and hit.get('p2stateno') in states:
                damage=hit_values(child,False)[0]
                if expanded and not damage:
                    victim=bt.victim_life(states[hit['p2stateno']])
                cc=cs.resolve_loops(controls(child),zero_offsets)
                if expanded and victim and extra_capture:
                    scene=cs.scene_length(cc,controls(states[hit['p2stateno']]),time)
                linked_hit=expanded and extra_capture and cs.bound_attack(cc,states,controls,clips,fields,time,
                             resolve_animation(fields(child.split('[')[0]),cc,-1))
                if scene or ((damage or victim or linked_hit) and any(c.get('type')=='targetbind' for c in cc)):
                    grab=int(hit['p1stateno'])
            if status:vals=0,vals[1],vals[2],status
        if opener and hit and hit.get('damage')=='0' and any(r[5] for r in clip):status=vals[3]
        if vals[0] or contact_only:
            push=impact(body)[0];lift=reaction(body,0)[2]
        else:push=lift=0
        gate=hit.get('trigger1','') if hit else ''
        if linked and hit:
            m=re.fullmatch(r'time%(\d+)=0',bt.compact(gate))
            if m:gate='timemod='+m[1]+',0'
        period=re.fullmatch(r'timemod\s*=\s*(\d+),\s*0',gate)
        # A collision-only beam with a literal unconditional HitDef
        # rearms each tick while MoveType is A.
        if sustained and gate=='1' and not hit.get('triggerall') and hit.get('hitonce','0')=='0':
            period=(None,1)
        active=time(gate,clip) or 0
        targetPause=vals[2]
        hitmask=0
        if hit:
            pauses=hit.get('pausetime','').split(',')
            if len(pauses)>1:targetPause=min(120,max(0,num(pauses[1],vals[2])))
            if '||' in gate and all(re.fullmatch(r'animelem\s*=\s*\d+',v.strip()) for v in gate.split('||')):
                for el in re.findall(r'animelem\s*=\s*(\d+)',gate):
                    if 0<int(el)<=30:hitmask|=1<<(int(el)-1)
        limit=0
        if hit:
            first=next((x for x in re.split(r'(?m)^\s*\[state\b',body)[1:] if fields(x).get('type')=='hitdef'),'')
            if not period:period=re.search(r'(?m)^\s*triggerall\s*=\s*timemod\s*=\s*(\d+),\s*0\s*$',first)
            threshold=re.search(r'(?m)^\s*triggerall\s*=\s*time\s*(>=|>)\s*(\d+)',first)
            if threshold:active=max(active,int(threshold[2])+(threshold[1]=='>'))
            maximum=re.search(r'(?m)^\s*triggerall\s*=\s*hitcount\s*<\s*(\d+)',first)
            if maximum:limit=int(maximum[1])
        near=far=0
        duration=sum(max(1,c[3]) for c in clip)
        follow=on_hit=0
        vx=speed(head.get('velset','').split(',')[0])
        vy=speed((head.get('velset','').split(',')+['0'])[1])
        varia=0
        events=[]
        bound=False
        for h in ctrls:
            k=h.get('type')
            when=time(h.get('trigger1',''),clip)
            if sustained and k=='statetypeset' and h.get('movetype')=='i' and when:
                duration=when
                break
            if linked and k=='bindtoroot' and parent:
                gate=re.fullmatch(r'root,stateno=(\d+)',bt.compact(h.get('triggerall','')))
                if gate and gate[1]!=parent[4]:continue
            if k=='bindtoroot' and kind and when==0 and re.fullmatch(r'-?\d+\s*,\s*-?\d+',h.get('pos','')):
                x,y=pair(h['pos'])
            if linked and k=='bindtoroot' and parent and active_form==6:
                # The Senpo DEF selects var(6), with the base var(11) offset.
                m=re.fullmatch(r'(-?\d+),ifelse\(root,var\(11\)>0,-?\d+,(-?\d+)\)',bt.compact(h.get('pos','')))
                if m:x,y=map(int,m.groups())
            if k=='bindtoparent' and kind and when==0:
                bound=True
                if parent:
                    offset=pair(h.get('pos','0,0'))
                    x,y=parent[0]+offset[0],parent[1]+offset[1]
            if k=='posadd' and when==0 and kind:
                target=re.fullmatch(r'\(?p2dist\s+x\)?\s*([+-]\s*\d+)?',h.get('x',''))
                if target:
                    anchor|=36
                    x=num((target[1] or '0').replace(' ',''))
                else:x+=num(h.get('x'))
                y+=num(h.get('y'))
            if k=='velset' and kind and when and 'y' in h and len(events)<4 and not h.get('triggerall'):
                if re.fullmatch(r'[+-]?[0-9.]+',h['y']):events.append((when,speed(h['y']),2))
            if k=='velset' and when==0:
                if 'x' in h:vx=speed(h['x'])
                if 'y' in h:
                    vy=speed(h['y'])
                    if 'random' in h['y']:
                        base,varia=coordinate(h['y'],0);vy=speed(base)
            if k=='velset' and when and 'x' in h and len(events)<4 and h.get('triggerall','') in ('','movehit'):
                if carry and kind and speed(h["x"])==next((v for _,v,mode in reversed(events) if not mode),vx):continue
                if re.fullmatch(r'[+-]?[0-9.]+',h['x']):
                    # VelSet before Turn keeps its world direction on that tick.
                    turn=expanded and any(c.get('type')=='turn' and time(c.get('trigger1',''),clip)==when
                                          for c in ctrls[ctrls.index(h)+1:])
                    events.append((when,(-1 if turn else 1)*speed(h['x']),int('triggerall' in h)))
            if k=='posset' and when==0 and kind and re.fullmatch(r'-?\d+',h.get('y','')):y=num(h['y'])
            if k=='playsnd' and when is not None and len(sounds)<12:
                off,length=sound(h.get('value',''))
                if length:sounds.append(pack(start+when,off,length))
            if k=='changestate' and not kind:
                gate_id=re.fullmatch(r'helper\((\d+)\),\s*movehit',h.get('trigger1',''))
                if gate_id and num(h.get('value')) and not h.get('triggerall'):
                    on_hit=int(gate_id[1]);follow=num(h['value']);break
            if required and k=='velset' and when and 'y' in h and len(events)<=2:
                cond=re.fullmatch(r'prevstateno\s*!=\s*(\d+)',h.get('triggerall',''))
                if cond and cond[1] not in seen:
                    events.extend([(when,speed(h.get('x')),0),(when,speed(h['y']),2)])
            if k in ('changestate','destroyself'):
                t=when if when is not None else time(h.get('trigger2',''),clip)
                if t is None and kind:t=fall_time(h,y,vy)
                root_time=re.fullmatch(r'root,\s*stateno\s*=\s*(\d+)\s*&&\s*root,\s*time\s*=\s*(\d+)',h.get('trigger1',''))
                if root_time and root_time[1] in seen and int(root_time[2])>start:
                    t=int(root_time[2])-start
                if t and t<=480:
                    duration=t;follow=num(h.get('value'))
                    gap=re.fullmatch(r'p2bodydist\s*x\s*=\s*\[(-?\d+),\s*(-?\d+)\]',h.get('trigger1',''))
                    if gap: near,far=map(int,gap.groups())
                    if isinstance(linked,list) and not kind:
                        within=re.fullmatch(r'p2bodydistx<(\d+)',bt.compact(h.get('trigger2','')))
                        if within:near,far=-4096,int(within[1])-1
                    break
                if re.fullmatch(r'animtime\s*=\s*0',h.get('trigger1','')):
                    follow=num(h.get('value'));break
        if linked and root:
            air=ht.air_cancel(ctrls,states,controls,fields)
            if air:
                tick,button,dest,bx,by=air
                ops.append((int(n),27,tick,1,button,0,dest))
                ops.append((dest,bt.BOUNCE,0,1,bx,by,0))
            duration=ht.wait_for_helpers(ctrls,duration,clip,states,clips,controls,fields,time)
            # CMD threshold is tested before entry. Statedef poweradd is a
            # separate delta and can consume more than the threshold.
            if 'poweradd' in head:
                adjustment=cost+int(head['poweradd'])
                if adjustment:ops.append((int(n),25,0,1,adjustment,0,0))
        if linked and kind==1:
            shrink=ht.fade(ctrls)
            if shrink:
                begin,span=shrink
                ops.append((int(n),26,start,duration,begin,span,0))
            # Projectile which changes to a non-attacking state on contact.
            for c in ctrls:
                if c.get('type')!='changestate' or bt.compact(c.get('trigger2',''))!='movecontact=1':continue
                expiry=time(c.get('trigger3',''),clip)
                if expiry and vx and fields(states[c['value']].split('[')[0]).get('movetype')=='i':
                    duration=min(480,expiry)
                    anchor|=16
        if extra_capture and not kind:
            jump=cs.landing(ctrls,states,controls,time,clip if isolated else ())
            if jump and len(events)<4:
                lo,height,follow,launch,vy0=jump
                duration=120
                events.append((launch,speed(vy0),2))
                ops.append((int(n),17,start+lo,duration-lo,height,0,start+duration))
            if isolated:
                if root and not jump:raise ValueError(('missing landing',n))
                for op in cs.jump_ops(ctrls,clip,time,duration,start,head,cost):
                    ops.append((int(n),*op))
                if root:
                    for e in bt.motion_events(ctrls,clip,time):
                        # A body-distance offset excludes both players' front widths.
                        if e[0]==bt.TURN_MOVE and not e[-1]:
                            e=(bt.BODY_MIN,e[1],1,e[3],0,-1000)
                        ops.append((int(n),*e))
        counter=bt.counter(ctrls,duration) if expanded and root else None
        if expanded and root and not counter and not hit:
            counter=bt.hit_override(body,duration)
        if counter:
            follow,event=counter
            ops.append((int(n),*event))
        if expanded and root and charge:
            duration=charge[1];follow=0
        if expanded and root and on_hit:
            # Hold the projectile pose until contact or passage beyond the far edge.
            duration=max(duration, next((time(c.get('trigger1',''),clip) or 0 for c in ctrls
                if c.get('type')=='helper' and c.get('stateno')==str(on_hit)),0)+80)
        if opener or follow_contact:
            duration=480
        if expanded and kind==64:
            for c in ctrls:
                if c.get('type')=='statetypeset' and c.get('movetype')=='i':
                    cutoff=time(c.get('trigger1',''),clip)
                    if cutoff:limit=(cutoff-1)//int(period[1])+1 if period and int(period[1]) else limit
        if expanded and not kind and depth:
            if isinstance(linked,list):
                positions=list(bt.range_positions(body))
                for op,at,mode,dx,dy,lo,hi in positions:
                    ops.append((int(n),op,start+at,mode,dx,dy,lo,hi))
                if positions:
                    ctrls=[c for c in ctrls if c.get('type')!='posadd']
            for e in bt.motion_events(ctrls,clip,time):
                ops.append((int(n),e[0],start+e[1],*e[2:]))
            for e in bt.repeat_events(ctrls,clip,time):
                if e[1]<duration:ops.append((int(n),e[0],start+e[1],*e[2:]))
            for h in ctrls:
                if h.get('type')!='changestate':continue
                match=re.fullmatch(r'ifelse\(movehit,(\d+),(\d+)\)',bt.compact(h.get('value','')))
                if match and time(h.get('trigger1',''),clip)==duration:
                    follow=int(match[1])
                    ops.append((int(n),bt.FINISH,start+duration,1,0,0,0))
        if expanded and root:
            for e in bt.medical(ctrls,duration):
                if not hit:ops.append((int(n),*e))
        if grab:
            follow=grab
            if scene:
                layers=cs.layers(controls(states[str(grab)]),start+duration,scene,clips,pictures,pack,time,pair,speed)
                if not any(struct.unpack_from('>i',a,16)[0]==cs.BACKDROP for a in layers):
                    invalid.append('no_background')
                art.extend(layers)
            if victim:
                victim+=bt.victim_life(states[hit['p2stateno']],'poweradd')
                # A split PowerAdd charges the second portion only on capture.
                paid=-num(head.get('poweradd'))
                deferred_cost=-num(fields(states[str(grab)].split('[')[0]).get('poweradd'))
                if root and 0<paid<cost and deferred_cost==cost-paid:
                    ops.append((grab,bt.DEFER_COST,start+duration,1,deferred_cost,0,0))
                for c in controls(states[hit['p2stateno']]):
                    if c.get('type')!='velset' or 'triggerall' in c:continue
                    when=time(c.get('trigger1',''),[])
                    if when and all(re.fullmatch(r'-?\d+',c.get(k,'')) for k in ('x','y')):
                        ops.append((grab,bt.RELEASE,start+duration+when,1,int(c['x']),int(c['y']),0))
            for op,t,span,hp,kill,periodic in victim:
                ops.append((grab,op,start+duration+t,span,hp,kill,periodic))
        if required and required<0:
            loop=cs.bound_attack(cs.resolve_loops(ctrls,zero_offsets),states,controls,clips,fields,time,anim) if extra_capture else None
            if loop:
                elem,begin,end=loop
                # Preserve the held AIR element until the helper leaves its state.
                hold=sum(max(1,r[3]) for r in clip[:elem])
                duration=end+sum(max(1,r[3]) for r in clip[elem:])
                ops.append((int(n),bt.REPEAT,start+begin,end-begin,hold,1,0))
                ops.append((int(n),bt.REPEAT,start+end,1,hold,0,0))
            # Bind events are data, disjoint from VelSet and velocity changes.
            for h in ctrls:
                if h.get('type')!='targetbind' or not re.fullmatch(r'-?\d+\s*,\s*-?\d+',h.get('pos','')):continue
                tick=time(h.get('trigger1',''),clip)
                span=1
                if extra_capture and h.get('triggerall'):
                    if bt.compact(h['triggerall'])!='var(13)=0' or re.search(r'(?m)^\s*(?:v\s*=\s*13\s*$|var\(13\)\s*:=)',text):continue
                    h={k:v for k,v in h.items() if k!='triggerall'}
                if tick is None and not h.get('triggerall'):
                    match=re.fullmatch(r'time<(\d+)',bt.compact(h.get('trigger1','')))
                    if match and 0<int(match[1])<=duration:tick,span=0,int(match[1])
                if tick is None:continue
                dx,dy=pair(h['pos'])
                if max(abs(dx),abs(dy))<=1000:bindings.append((start+tick,span,dx,dy))
        # An explicit ChangeAnim loop keeps the state alive through its spawn window.
        if not kind and any(h.get('type')=='changeanim' and num(h.get('value'))==anim and
                            'numhelper' in h.get('trigger1','') for h in ctrls):
            for h in ctrls:
                if h.get('type')=='helper':
                    m=re.search(r'time\s*=\s*\[\d+,\s*(\d+)\]',h.get('trigger1',''))
                    if m:duration=max(duration,int(m[1])+1)
        if extra_capture and root:
            # Hold the existing AIR element while NumHelper is 1. Make an
            # isolated sequence so the same AIR in another state is untouched.
            loop=cs.bound_attack(ctrls,states,controls,clips,fields,time,anim)
            if loop:
                elem,begin,end=loop
                prefix=sum(max(1,r[3]) for r in clip[:elem])
                if not prefix<=begin<prefix+clip[elem][3]:
                    invalid.append('hold_outside_element')
                else:
                    alias=-(3000000+int(n))
                    row=clip[elem]
                    clips[alias]=clip[:elem]+[(*row[:3],end-prefix,*row[4:])]+clip[elem+1:]
                    for j in range(len(clip)):flags[alias,j]=flags.get((anim,j),0)
                    duration=end+sum(max(1,r[3]) for r in clip[elem+1:])
                    anim=alias
        if isinstance(linked,list) and not kind:
            for c in ctrls:
                if c.get('type')!='velset' or 'x' not in c or 'y' not in c:continue
                gate=bt.compact(c.get('trigger1',''))
                window=re.fullmatch(r'time<(\d+)&&time>(\d+)',gate)
                since=re.fullmatch(r'time>=(\d+)',gate)
                if window or since:
                    at,end=(int(window[2])+1,int(window[1])) if window else (int(since[1]),duration)
                    if at<end:ops.append((int(n),bt.TRACK_VEL,start+at,end-at,speed(c['x']),speed(c['y']),0))
            loop=bh.repeat_tail(ctrls,anim,clip,states,controls)
            if loop:
                alias=-(4000000+int(n))
                clips[alias]=[(*clip[j][:3],ticks,*clip[j][4:]) for j,ticks in loop]
                for i,(j,_) in enumerate(loop):flags[alias,i]=flags.get((anim,j),0)
                anim=alias
                duration=sum(t for _,t in loop)
        if extra_capture and kind==1 and hit and period:
            cutoff=re.fullmatch(r'time<(\d+)',bt.compact(hit.get('triggerall','')))
            if linked and not cutoff:
                ops.append((int(n),bt.WINDOW,start,duration,0,0,0))
            if cutoff and 0<int(cutoff[1])<=duration:
                pause=next((num(c.get('time')) for c in ctrls if c.get('type')=='pause'
                            and 'triggerall' not in c and bt.compact(c.get('trigger1',''))=='movehit=1'
                            and c.get('movetime')=='0'),0)
                ops.append((int(n),bt.WINDOW,start,int(cutoff[1]),pause,0,0))
        spin=None
        if extra_capture and bound and parent and any(
                c.get('type')=='destroyself' and bt.compact(c.get('trigger1',''))==
                'parent,stateno!='+parent[4] for c in ctrls):
            # Parent StateTime advances even while the hit helper is paused.
            duration=parent[3]+parent[5]-start
            pulse=bh.pulse(hit) if hit else None
            if pulse:
                every,at,dx,dy,stop,targetPause=pulse
                period=(None,every)
                push=lift=0
                ops.append((int(n),bt.PULSE,parent[3]+at,1,dx,dy,stop))
            elif isinstance(linked,list) and period and follow and hit.get('ground.velocity')==hit.get('air.velocity')=='0':
                # Literal TimeMod, then a separate finisher with its own HitDef.
                duration=min(duration,next(int(g[5:]) for g in (bt.compact(c.get('trigger1',''))
                    for c in ctrls if c.get('type')=='changestate' and c.get('value')==str(follow))
                    if re.fullmatch('time=[0-9]+',g)))
                push=lift=0
            elif hit:
                invalid.append('unsupported_bound_hit')
            else:spin=bh.spin(ctrls)
        if extra_capture and not kind:
            for c in ctrls:
                early=bh.early_exit(c)
                if early and num(c.get('value'))==follow and 0<early[1]<duration:
                    ops.append((early[0],bt.MISS,start+early[1],1,0,0,start+duration))
        # A hold (-1) does not expire before a state timer fires.
        if clip[-1][3]<0 or any(c.get('type')=='changestate' and 'numhelper' in c.get('trigger1','') for c in ctrls):
            for c in ctrls:
                if c.get('type')=='helper':
                    duration=max(duration,(time(c.get('trigger1',''),clip) or 0)+1)
        duration=max(1,min(480,duration))
        if root and int(n) in summons and any(c.get('postype')=='left' and
                c.get('type')=='helper' for c in ctrls):
            # Restore the authored body on the selected element after 9999.
            change=next(c for c in ctrls if c.get('type')=='changeanim' and 'elem' in c)
            pos=time(change['trigger1'],clip)
            dest=int(change['value'])
            first=int(change['elem'])-1
            assert 0<=first<len(clips[dest]) and 0<pos<duration
            length=sum(max(1,f[3]) for f in clip)
            assert length<=pos
            alias=-4000000-int(n)
            frames=list(clip)
            frames[-1]=(*clip[-1][:3],clip[-1][3]+pos-length,*clip[-1][4:])
            tail=clips[dest][first:]
            clips[alias]=frames+tail
            for j in range(len(frames)):flags[alias,j]=flags.get((anim,j),0)
            for j in range(len(tail)):flags[alias,len(frames)+j]=flags.get((dest,first+j),0)
            anim=alias
        # An AIR sequence with positive frame times repeats until the
        # authored timed DestroySelf. Keep the original clip and axes for
        # all other users of that AIR number.
        if extra_capture and kind==1 and not bound_art and all(f[3]>0 for f in clip) and any(
                c.get('type')=='destroyself' and time(c.get('trigger1',''),clip)==duration for c in ctrls):
            cycle=sum(f[3] for f in clip)
            copies=(duration+cycle-1)//cycle
            if copies>1 and copies*len(clip)<=256:
                alias=-(2000000+int(n))
                clips[alias]=clip*copies
                for j in range(copies*len(clip)):flags[alias,j]=flags.get((anim,j%len(clip)),0)
                anim=alias
        if bound_art:
            loop=sum(max(1,r[3]) for r in clip)
            frames=(duration+loop-1)//loop
            if frames*len(clip)>256:return
            for i in range(len(clip),len(clip)*frames):flags[anim,i]=flags.get((anim,i%len(clip)),0)
            clips[anim]=clip*frames
        try:
            if spin:off,count=rotating(clip,scale,spin,duration)
            else:off,count=pictures(anim,scale,bool(vals[0] or contact_only or status or grab or counter))
        except (ValueError,IndexError,KeyError,OSError,StopIteration):
            if linked:print('missing frame',index,n,anim,sys.exc_info()[1],file=sys.stderr)
            reason='quadro_ou_sprite_indisponivel'
            return
        hidden=any(c.get('type')=='assertspecial' and c.get('trigger1')=='1' and c.get('flag')=='invisible' for c in ctrls)
        # A second animelem can re-arm the same attack with a different
        # push on a late first contact. Keep this separate from VelSet.
        if hit and kind:
            for c in ctrls:
                if c is hit or c.get('type')!='hitdef' or len(events)>=4:continue
                gate=re.fullmatch(r'animelem\s*=\s*(\d+)',c.get('trigger1',''))
                if gate and c.get('triggerall')=='!movecontact' and c.get('damage')==hit.get('damage') and 'ground.velocity' in c:
                    events.append((int(gate[1])-1,speed(c['ground.velocity'].split(',')[0]),3))
        event_data=[v for row in events for v in row]+[-1,0,0]*(4-len(events))
        # Bits 2..4 select origin and whether to retire a helper on contact.
        mode=kind | anchor
        if bound_art and any('movecontact' in c.values() for c in ctrls):mode|=16
        if kind and any(c.get('type')=='turn' and time(c.get('trigger1',''),clip)==0 for c in ctrls):
            mode ^= 8
        if mode&8:vx=-vx
        if kind and any(c.get('type')=='destroyself' and re.fullmatch(r'movecontact(?:\s*=\s*1)?',c.get('trigger1','')) for c in ctrls):mode|=16
        attack=2 if contact_only else int(bool(vals[0] and any(c[5] for c in clip)))
        if status or grab:
            attack=32 if grab else 8
            if any(h.get('type')=='assertspecial' and h.get('flag')=='unguardable' and
                   h.get('trigger1')=='1' for h in ctrls):attack|=16
        # A non-recoverable launch ends on landing, not when ground.hittime expires.
        if attack==1 and hit and hit.get('fall')=='1' and hit.get('fall.recover')=='0':
            attack|=4|(max(0,min(999,num(hit.get('fall.damage'))))<<8)
        if opener:mode|=16
        if follow_contact and attack:
            mode|=16
            near=int(follow_contact);attack|=128
        if expanded and not kind and depth and any(e[0]==int(n) and e[1]==bt.REPEAT for e in ops):
            attack|=64
        tracks.append(pack(near,far,-required if required>0 else limit,int(n),mode,start,duration,x,y,vx,off,count,*vals,push,lift,active,
                           int(period[1]) if period else 0,vy,rx,ry,varia,delta,targetPause,hitmask,int(hidden),*event_data,attack))
        seen=seen|{n}
        if follow_contact and attack:
            before=len(tracks)
            visit(follow_contact,0,64,0,0,scale,depth+1,seen)
            if len(tracks)==before or not tracks[before][-1]:invalid.append('movecontact')
        if root and charge:
            lo,hi,button,paths=charge
            cursor=hi
            for dest,threshold in paths.items():
                before=len(tracks)
                visit(str(dest),cursor,0,0,0,1,depth+1,seen)
                added=[struct.unpack('>41i',r) for r in tracks[before:]]
                if not added or not any(a[-1] for a in added):
                    invalid.append('hold');break
                end=max(a[5]+a[6] for a in added if not a[4] or a[-1])
                ops.append((int(n),bt.CHARGE,lo,hi-lo+1,threshold,button,cursor,end))
                cursor=end
        if follow and follow!=int(n) and follow!=3401:
            owner_slot=len(tracks)-1
            nx=x+int(duration*vx/4000) if kind else x
            ny=y+int(duration*vy/4000) if kind else y
            if bound and parent and not isinstance(linked,list):
                ny+=slide_y(parent[2],start+duration-parent[3])
            visit(str(follow),start+duration,kind,nx,ny,scale,depth+1,seen,rx,ry,anim,None,anchor,-1 if grab else on_hit)
            if expanded and kind==1 and near and far and vx and len(tracks)>owner_slot+1:
                # Subtree positions were integrated through the full dash.
                # At P2BodyDist contact, rebase only this helper's children.
                for c in controls(states.get(str(follow),'')):
                    if c.get('type')!='posadd' or c.get('trigger1')!='time = 1':continue
                    shift=re.fullmatch(r'p2bodydistx([+-]\d+)',bt.compact(c.get('x','')))
                    if shift and 'p2bodydist' in c.get('triggerall',''):
                        ops.append((int(n),bt.CHASE,start,duration,owner_slot,len(tracks),int(shift[1])))
                        break
        for h in ctrls:
            if h.get('type')!='helper' or bound_art:continue
            # A template owns its spawn. Do not also draw an inert helper at P1.
            if int(n) in summons and h.get('stateno')=='15002':continue
            choice=re.fullmatch(r'ifelse\(var\(13\)\s*=\s*1,\s*(\d+),\s*(\d+)\)',h.get('stateno',''))
            if choice and not active_form:h={**h,'stateno':choice[2]}
            origin=h.get('postype','p1')
            if origin not in ('p1','p2'):continue
            if origin=='p1' and re.fullmatch(r'p2bodydist\s*x\s*<\s*0',h.get('triggerall','')):continue
            gate_form=re.fullmatch(r'var\(2\)\s*=\s*([01])',h.get('triggerall',''))
            if gate_form and int(gate_form[1])!=int(folder.name in ('G6_Naruto_Kid_1_Tail','G6_Sasuke_Kid_CS2','G6_Sasuke_Hebi_CS2','G6_Minato_Jonin','G6_Obito_Rikudou','G6_Jiraiya_Sennin')):continue
            if gate_form:h={**h,'triggerall':''}
            if re.fullmatch(r'prevstateno\s*=\s*[1-9]\d*',h.get('triggerall','')):continue
            try: sc=float(h.get('size.xscale',1))
            except ValueError:continue
            if not 0<sc<=4:continue
            coords=h.get('pos','0,0').split(',')+['0']
            for when in spawn_times(h,duration,time,clip):
                dx,jx=coordinate(coords[0],when);dy,jy=coordinate(coords[1],when)
                target=origin=='p2'
                visit(h.get('stateno'),start+when,1,(0 if target else x)+dx,(0 if target else y)+dy,
                      sc,depth+1,seen,jx,jy,-1,(x,y,ctrls,start,n,duration),
                      (4 if target else anchor) ^ (8 if h.get('facing')=='-1' else 0))
        for h in ctrls:
            if h.get('type')!='explod' or h.get('postype','p1')!='p1' or len(art)>=MAX_PARTS:continue
            when=time(h.get('trigger1',''),clip)
            if extra_capture and bt.compact(h.get('trigger1',''))=='animtime=0':
                when=duration
            a=num(h.get('anim'),-1)
            if when is None or a not in clips or start+when>960:continue
            pos=h.get('pos','0,0')
            if extra_capture and not active_form:
                pos=re.sub(r'ifelse\(var\(13\)\s*=\s*1,\s*-?\d+,\s*(-?\d+)\)',r'\1',pos)
            dx,dy=pair(pos)
            try:
                sc=float(h.get('scale','1').split(',')[0])
                if not 0<sc<=3:continue
                pos,cnt=pictures(a,sc,False)
            except (ValueError,IndexError,KeyError,OSError,StopIteration):continue
            length=sum(max(1,c[3]) for c in clips[a])
            # The first word is unused for passive art. Store its AIR cycle
            # separately from the lifetime requested by RemoveExplod.
            loop=bt.effect_loop(h,ctrls,when,length) if expanded and required<0 and all(c[3]>0 for c in clips[a]) else 0
            if extra_capture and not kind:
                remove=num(h.get('removetime'),-2)
                if 0<remove<=480:loop=remove
                if remove==-1 and follow and any(
                        c.get('type')=='removeexplod' and c.get('id','-1') in ('-1',h.get('id')) and
                        time(c.get('trigger1',''),[])==0 for c in controls(states.get(str(follow),''))):
                    loop=duration-when
            fx_ratio=0
            if linked:
                scales=h.get('scale','1').split(',')
                if len(scales)==2:
                    ratio=round(1000*float(scales[1])/sc)
                    if not 0<ratio<=4000:raise ValueError('effect scale')
                    if ratio!=1000:fx_ratio=-ratio
                if h.get('removetime')=='-1':
                    stop=next((time(e.get('trigger1',''),clip) for e in ctrls
                               if e.get('type')=='removeexplod' and e.get('id','-1') in ('-1',h.get('id'))),None)
                    loop=max(1,(stop or duration)-when)
            if int(n) in summons and 'trigger2' in h:
                second=time(h['trigger2'],clip)
                if second is not None and when!=second and 0<=second<duration:
                    art.append(pack(0,0,0,a,2|anchor,start+second,max(1,min(180,length)),x+dx,y+dy,0,pos,cnt,*([0]*29)))
            art.append(pack(length if loop else 0,fx_ratio,0,a,2|anchor,start+when,loop or max(1,min(180,length)),x+dx,y+dy,0,pos,cnt,*([0]*29)))
    data.extend(bytes(4))
    commands=sorted(command_list(folder,is_giant,active_form),key=lambda e:('susano' not in e[3],e[2]))
    if active_form:
        _,_,start_state,name=FORMS[index-134]
        commands.insert(0,(start_state,500 if active_form==7 else 3000,10,name))
        commands.insert(1,(start_state+1,0,11,name+' fim'))
    # Keep the supplied starter slots. Only add missing branches, including
    # moves whose attack belongs to a helper rather than the root AIR.
    routes=transitions(states,attacks)
    extra=list(dict.fromkeys(t for _,t,*_ in routes if t not in attacks))[:12]
    for j,t in enumerate(extra):
        commands.append((t,0,12+j,'combo'))
    if isinstance(linked,list):
        bykey={(c[0],c[2]):c for c in commands}
        commands=[bykey[n,k] if k<12 else (n,0,k,'combo') for n,k in linked]
        assert not routes
    elif isolated or linked:
        state,key=isolated or linked
        commands=([c for c in commands if (c[0],c[2])==(state,key)] if key<12 else [(state,0,key,'combo')])
        assert len(commands)==1 and not routes
    clone_keys=set()
    for n,cost,key,label in commands:
        if summons and n not in summons:continue
        recast=key in clone_keys and 'shuriken henge' in label
        if recast:key+=24
        if key in used or (key<11 and not 0<cost<=9000):continue
        if n in deferred:
            print(index,folder.name,n,key,label,'pendente','sequencia_nao_validada',sep='\t',file=report)
            continue
        reason="estado_ausente"
        expanded=n in capture_set or n in extend and any(
            (c.get('type')=='lifeadd' and c.get('value','').startswith(('lifemax/','4','300'))) or
            c.get('type') in ('reversaldef','hitoverride') or
            (c.get('type')=='changestate' and 'ifelse(time' in c.get('value','')) or
            (c.get('type')=='hitdef' and 'p1stateno' in c and 'p2stateno' in c) or
            (c.get('type')=='changestate' and 'helper(' in c.get('trigger1','') and 'movehit' in c.get('trigger1','')) or
            (c.get('type')=='helper' and any(cc.get('type')=='changestate' and cc.get('trigger1')=='movecontact' for cc in controls(states.get(c.get('stateno'),''))))
            for c in controls(states.get(str(n),'')))
        extra_capture=n in capture_set
        tracks=[];sounds=[];art=[];bindings=[];ops=[];invalid=[]
        root_controls=controls(states.get(str(n),''))
        charge=bt.release(root_controls) if expanded else None
        save=len(data);old=cache.copy();previous=animations.copy()
        visit(str(n),0,0,0,0,1,0,set())
        if recast and tracks:
            from helper_bank import shuriken
            try:
                parts,trigger=shuriken(states,text,n,pictures,controls,pack,pair,speed)
                tracks.extend(parts)
                for tick,ref in trigger:
                    off,length=sound(ref)
                    if length and len(sounds)<12:sounds.append(pack(tick,off,length))
            except (IndexError,KeyError,ValueError,OSError,StopIteration):tracks=[]
        if tracks and key<=9:
            from helper_bank import helpers
            try: templates=helpers(states,n,clips,pictures,controls,pack,time,pair,speed,n in summons)
            except (KeyError,IndexError,ValueError,OSError,StopIteration) as exc:
                if n in summons:print(index,n,"helper rejected",repr(exc),file=sys.stderr)
                templates=[]
            if templates and len(tracks)+len(templates)<=MAX_PARTS:
                tracks.extend(templates)
                if any(struct.unpack_from('>i',t,16)[0]==65 for t in templates):
                    for c in controls(states['15002']):
                        if c.get('type')!='playsnd' or c.get('trigger1')!='time = 0':continue
                        off,length=sound(c.get('value',''))
                        at=next(struct.unpack_from('>i',t,20)[0] for t in templates if struct.unpack_from('>i',t,16)[0]==65)
                        if length and len(sounds)<12:sounds.append(pack(at,off,length))
        combat=key in (10,11) or any(t[-1] for t in tracks)
        if expanded and tracks and ops:
            off,count=struct.unpack_from('>2i',tracks[0],40)
            for state,op,at,span,x,y,extra,*end in ops:
                if not 0<=at<=960 or len(tracks)>=MAX_PARTS:
                    invalid.append('event_limit');break
                tracks.append(pack(op,extra,end[0] if end else 0,state,bt.EVENT,at,span,x,y,0,off,count,*([0]*15),1,*([0]*13)))
                if op==bt.HEAL:combat=True
        if any(t[-1]&32 for t in tracks):
            # A grab without a damaging follow-up must never lock a player.
            scripted=[e for e in ops if e[1]==bt.VICTIM_LIFE]
            end=max((a[5]+a[6] for a in map(lambda t:struct.unpack('>41i',t),tracks) if not a[4]),default=0)
            if scripted and any(e[2]+e[3]>end for e in scripted):invalid.append('short_capture')
            screen=any(struct.unpack_from('>i',a,16)[0]==cs.BACKDROP for a in art)
            combat=bool((bindings or screen) and (scripted or any(t[-1]&1 and
                        (extra_capture or struct.unpack_from('>i',t,16)[0]==0) for t in tracks)))
            if screen and len(tracks)+len(art)>MAX_PARTS:invalid.append('scene_limit')
            if len(tracks)+len(bindings)>MAX_PARTS:combat=False
            if combat:
                off,count=struct.unpack_from('>2i',tracks[0],40)
                for at,span,dx,dy in bindings:
                    # Hidden, non-drawing binding track. Reserved kind 62.
                    tracks.append(pack(0,0,0,n,62,at,span,dx,dy,0,off,count,*([0]*15),1,*([0]*13)))
        if invalid:combat=False
        if tracks and combat and len(data)>9000000:overflow=True;reason='memoria'
        if not tracks or not combat or len(data)>9000000:
            print(index,folder.name,n,key-24 if recast else key,label,'pendente',reason,sep='\t',file=report)
            del data[save:];cache=old;animations=previous
            continue
        tracks.extend(art[:MAX_PARTS-len(tracks)])
        used.add(key)
        if any(struct.unpack_from('>i',t,16)[0]==65 for t in tracks):clone_keys.add(key)
        print(index,folder.name,n,key-24 if recast else key,label,cost,','.join(str(struct.unpack_from('>i',t,12)[0]) for t in tracks),sep='\t',file=report)
        controls0=controls(states[str(n)])
        from tech_timing import background_fx
        moves.append(pack(n,key,cost,len(tracks),len(sounds),*super_pause(controls0),*background_fx(controls0))+b''.join(tracks+sounds))
    route_data=b''.join(struct.pack('>3H3B',*row) for row in routes)
    # Timed airborne launchers with alternatives selected by PrevStateNo.
    leaps=[]
    for state in attacks:
        body=states.get(str(state),'')
        for c in controls(body):
            if c.get('type')!='velset' or not c.get('y'):continue
            when=re.fullmatch(r'time\s*=\s*(\d+)',c.get('trigger1',''))
            cond=re.fullmatch(r'prevstateno\s*(!?=)\s*(\d+)',c.get('triggerall',''))
            if not when or not cond or int(when[1])>480 or speed(c['y'])>=0:continue
            if len(leaps)<16:
                leaps.append(pack(state,int(when[1]),int(cond[2]),int(cond[1]=='!='),speed(c.get('x')),speed(c['y'])))
    result=zlib.compress(pack(len(moves),len(data),len(routes))+route_data+pack(len(leaps))+b''.join(leaps+moves)+data,5)
    if (overflow or len(result)>5*1048576) and side>56:
        if side==112 and capture_set and not compact_fx:
            return compile_book(folder,dest,index,side,is_giant,attacks,deferred,extend,capture_set,True,summons,isolated,linked,carry)
        return compile_book(folder,dest,index,{160:112,112:80,80:56,64:56}[side],is_giant,attacks,deferred,extend,capture_set,summons=summons,isolated=isolated,linked=linked,carry=carry)
    assert len(result)<=5*1048576
    dest.write(report.getvalue())
    print(index,side,len(data),len(moves),file=sys.stderr)
    return result

def generate(root,out,rows):
    from multiprocessing import Pool
    tasks=[]
    for i in range(134+len(FORMS)):
        base=i if i<134 else FORMS[i-134][0]
        folder=root/'chars'/rows[base].split('\t')[1]
        attacks=struct.unpack_from('>13i',(out/f'm{base}.bin').read_bytes(),252)
        tasks.append((i,folder,attacks))
    with Pool(3) as pool,(out/'tech.new').open('wb') as dst:
        dst.write(bytes(len(tasks)*8))
        for i,(data,lines) in enumerate(pool.imap(one,tasks)):
            pos=dst.tell();dst.seek(8*i);dst.write(pack(pos,len(data)));dst.seek(pos);dst.write(data)
            print(lines,end='',flush=True)
    (out/'tech.new').replace(out/'tech.bin')

def one(task):
    i,folder,attacks,*options=task
    deferred,extend,extra=(options+[(),(),()])[:3]
    report=StringIO()
    blob=compile_book(folder,report,i,is_giant=attacks[0]==3430,attacks=attacks,deferred=deferred,extend=extend,capture_set=extra,summons=options[3] if len(options)>3 else ())
    return blob,report.getvalue()

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    generate(root,out,sys.stdin.read().splitlines()[:134])
