"""Compile the conditional branches of Jiraiya's supplied mount state.
Keep 01.22 read-only. Each replacement includes the previous complete record.
"""
from pathlib import Path
from struct import pack_into, unpack_from
import math
import sys
import zlib
from PIL import Image
from finish_tracks import (Export, bank, charge_flash, compact, compile_actor,
                           compile_book, decode, merge_book, merge_cues, pair,
                           record, StringIO, time, write_record)


class Mounted(Export):
    def frame(self, anim, j, scale, cap, blend):
        if anim not in (3008,3493):
            return super().frame(anim,j,scale,cap,blend)
        # AngleDraw rotates the art around its axis, never the AIR rectangles.
        angle = int(self.get(3350 if anim==3008 else 3510,'angledraw')[0]['value'].split('+')[0])
        assert angle in (-30,-20)
        return self.rotated_frame(angle,anim,j,scale,cap,blend)

    def rotated_frame(self,angle,anim,j,scale,cap,blend):
        original = self.sff.sprite
        def rotate(key):
            image,x,y=original(key)
            x,y=x-image.width/2,y-image.height/2
            a=math.radians(-angle)
            c,s=math.cos(a), math.sin(a)
            image=image.rotate(angle,Image.Resampling.BICUBIC,expand=True)
            return image,round(image.width/2+c*x-s*y),round(image.height/2+s*x+c*y)
        self.sff.sprite=rotate
        try:
            return super().frame(anim,j,scale,cap,blend)
        finally:
            self.sff.sprite=original


def charge(e):
    assert int(e.get(504,'poweradd')[0]['value'])==10
    assert 'time>=6' in compact(e.states['504'])
    e.track(504,0,0,300)
    effect=e.get(504,'explod')[0]
    a=int(effect['anim'])
    fx=e.track(a,2,0,300,pair(effect['pos']),anim=a,scale=.5,cap=46)
    fx[0]=e.duration(a)
    return e.result(504,71,0)


def guard(e, state, duration):
    # Parent in 3001 sits at (+25,-132) relative to the grounded helper.
    a=e.anim(state)
    pose=e.track(state,2,0,duration,(-25,132),scale=.5,cap=150)
    pose[0]=e.duration(a)


def rain(e):
    n=3009
    h=e.get(n,'helper')[0]
    assert compact(h['trigger1'])=='time%15=0&&time>20'
    assert compact(h['pos'])=='-50+random%300,-200'
    assert compact(h['stateno'])=='ifelse(random<500,431,432)'
    assert 'time=200' in compact(e.states['3009'])
    e.track(n,0,0,200,repeat=3)
    guard(e,3495,200)
    charge_flash(e,n)
    fx=e.get(n,'explod')[1]
    e.track(3040,2,time(fx['trigger1'],e.clips[e.anim(n)]),10,pair(fx['pos']),anim=3040,scale=.5)
    for k in (431,432):
        assert compact(e.get(k,'destroyself')[0]['trigger1'])=='time>=90'
        part=e.track(k,64,30,90,(-50,-200),cap=105,repeat=1)
        part[2]=1
        e.hit(part)
        assert part[12:14]==[32,15]
    for a in (3030,370,360):
        fx=next(f for f in e.get(431,'explod') if int(f['anim'])==a)
        scale=float(fx['scale'].split(',')[0])
        e.track(a,64,0,e.duration(a),pair(fx['pos']),anim=a,scale=scale,cap=54)
    return e.result(n,73,-int(e.head(n)['poweradd']))


def flame(e):
    n=3008
    h=e.get(n,'helper')[0]
    assert h['stateno']=='3350' and time(h['trigger1'],[])==30
    assert 'trigger1=time=150' in compact(e.states['3350'])
    # ChangeAnim elem=3 while 3350 lives, then finish the remaining AIR frames.
    original=e.clips[1100]
    e.clips[1100]=[original[0][:3]+(30,)+original[0][4:],
                   original[2][:3]+(150+original[2][3],)+original[2][4:], original[3]]
    end=e.duration(1100)
    e.track(n,0,0,end)
    guard(e,3491,end)
    charge_flash(e,n)
    assert compact(e.get(3350,'bindtoparent')[0]['pos'])=='235,25'
    assert compact(e.get(3510,'bindtoparent')[0]['pos'])=='60,-100'
    for state,tick,xy,span,loop in [(3350,30,(235,25),150,5),(3510,1,(35,32),141,1)]:
        c=e.get(state,'hitdef')[0]
        assert compact(c['trigger1'])=='timemod=2,0'
        assert compact(c['ground.velocity'])=='ifelse(time>147,-6,-1),ifelse(time>147,-8,0)'
        part=e.track(state,1,tick,span,xy,cap=88,blend=2,repeat=loop)
        part[12:14]=pair(c['damage'])
        part[15:17]=[int(c['ground.hittime']),-4000]
        part[19]=2
        part[40]=1
        e.event(state,21,tick,span)
    e.event(3350,18,178,1,-6,-8,12)
    assert compact(e.get(3350,'helper')[0]['pos'])=='-50+random%300,200'
    fire=e.track(3160,64,0,210,cap=38,blend=2)
    fire[0]=e.duration(e.anim(3160))
    return e.result(n,72,-int(e.head(n)['poweradd']))


def finisher(folder,slot):
    out=StringIO()
    data=compile_book(folder,out,slot,side=80,linked=[(3010,74)],capture_set={3010})
    raw=bytearray(zlib.decompress(data))
    assert unpack_from('>4i',raw)==(1,unpack_from('>i',raw,4)[0],0,0),out.getvalue()
    assert unpack_from('>ii',raw,16)==(3010,74)
    cost=-int(Export(folder).head(3010)['poweradd'])
    assert cost==3000 and '3251' in out.getvalue(),out.getvalue()
    # This route lives in state 3001, outside the usual CMD -1 cost table.
    pack_into('>i',raw,24,cost)
    return zlib.compress(raw)


def build(root,base,out):
    slot=47
    folder=root/'chars'/'G6_Jiraiya'
    source=Mounted(folder)
    cmds=compact((folder/'Jiraiya.cmd').read_text('latin1').lower())
    for i,label in enumerate(('rasengan','fuumashuriken','kaerukaerunojutsu')):
        assert f'name="{label}"command=~d,df,f,{"abc"[i]}time=15' in cmds
        assert f'command="{label}"' in compact(source.states['3001'])
    with (base/'tech.bin').open('rb') as f:
        old=tech=record(f,slot)
    for fn in (charge,flame,rain,finisher):
        new=fn(Mounted(folder)) if fn!=finisher else fn(folder,slot)
        tech=merge_book(tech,new,compact=True)
        print(fn.__name__,len(zlib.decompress(tech)),flush=True)
    assert decode(old)[0]==decode(tech)[0]
    assert decode(old)[1].items()<=decode(tech)[1].items()
    with (base/'cues.bin').open('rb') as f:
        audio=record(f,slot)
    states={504,3008,3009,3010,3350,3510,431,432}
    extra,_,_,missing=compile_actor((slot,folder,states,bank(root/'data/common.snd')),texture_scale=.25)
    # The supplied SND has no S5,15. Keep the other cues without substitution.
    assert missing == int((5,15) not in bank(folder/'Jiraiya.snd'))
    audio=merge_cues(audio,extra,states,True)
    print('cues',len(zlib.decompress(audio)))
    out.mkdir(exist_ok=True,parents=True)
    for name,record_data in [('tech',tech),('cues',audio)]:
        with (out/(name+'3923.bin')).open('wb') as f:
            f.write(bytes(8*139))
            write_record(f,slot,record_data)
        print(name,hex(zlib.crc32(record_data)))

if __name__=='__main__':
    build(*map(Path,sys.argv[1:]))
