"""Export the timed mist, defensive state and the two common dash states."""
import math
import re
import sys
import zlib
from pathlib import Path
from struct import pack_into
from PIL import Image

from mount_tracks import mount
from cancels import definition, field, read
from finish_tracks import (Export, bank, charge_flash, command_list, compact,
                           compact_book, compile_actor, decode, latest, merge_book,
                           merge_cues, pair, record, time, water, write_record)


class WaterExport(Export):
    # Bake a constant AngleDraw into the atlas. AIR axes pivot with the
    # texture. Collision rectangles stay in unrotated CNS coordinates.
    def frame(self, anim, j, scale, cap, blend):
        if anim == self.anim(2770):
            key, x, y, _, flip, *_ = self.clips[anim][j]
            assert not x and not y and not flip
            sprite = self.sff.sprite
            def rotated(k):
                im, ax, ay = sprite(k)
                x,y = ax-im.width/2,ay-im.height/2
                c,s = math.cos(math.radians(25)),math.sin(math.radians(25))
                im = im.rotate(-25, Image.Resampling.BICUBIC, expand=True)
                return im, round(im.width/2+x*c-y*s), round(im.height/2+y*c+x*s)
            self.sff.sprite = rotated
            try:
                return super().frame(anim, j, scale, 64, blend)
            finally:
                self.sff.sprite = sprite
        return super().frame(anim, j, scale, cap, blend)


def mist(e):
    n, cost, key, label = next(row for row in command_list(e.folder) if row[0] == 3100)
    assert (cost,key) == (2500,8)
    span = e.duration(e.anim(n))
    e.track(n,0,0,span)
    charge_flash(e,n)
    e.event(n,24,0,span)  # PlayerPush
    _,rise,burst = e.get(n,'explod')
    assert 'trigger1=timemod=13,0trigger1=time<=120' in compact(e.states[str(n)])
    for fx in (rise,burst):
        a = int(fx['anim'])
        scale, sy = map(float,fx['scale'].split(','))
        length = int(fx['removetime'])
        for t in range(0,121,13):
            p = e.track(a,2,t,e.duration(a) if length<0 else length,
                        pair(fx['pos']),pair(fx.get('vel','0,0')),anim=a,scale=scale,cap=44)
            p[0],p[1] = e.duration(a),-round(1000*sy/scale)
    source = e.get(n,'helper')[0]
    child = int(source['stateno'])
    assert child==991 and float(source['size.xscale'])==.0175
    born = time(source['trigger1'],[])
    a = e.anim(child)
    # Keep the runtime's prefix in lockstep with the supplied AIR file.
    air = read(next(e.folder.glob('*.[aA][iI][rR]'))).lower()
    body = re.split(r'\[begin\s+action\s+6577\s*\]', air)[1].split('[begin action')[0]
    assert a == 6577 and len(e.clips[a]) == 30 and all(f[3]==8 for f in e.clips[a])
    assert 'loopstart' in body and len(re.findall(r'(?m)^\s*4868\s*,', body.split('loopstart')[0])) == 8
    # The hidden texture is read by the helper after the parent returns to idle.
    fog = e.track(child,2,born,e.duration(a),pair(source['pos']),anim=a,cap=50,blend=2)
    fog[27] = 1
    fx, = e.get(child,'explod')
    assert fx['scale']=='2.5,2.5' and pair(fx['pos'])==(60,93)
    start = time(e.get(child,'helper')[0]['trigger1'],[])
    end = time(e.get(child,'destroyself')[0]['trigger1'],[])
    active = time(e.get(1550,'helper')[0]['trigger1'],[])
    assert (born,start,end,active)==(30,100,250,1150)
    assert end+int(fx['removetime'])==start+active
    e.event(child,36,born,1,start,end,active,len(e.parts)-1)
    return e.result(n,key,cost),label


def escape(e,n,key,common):
    if n!=3005:
        split = re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',common)
        e.states.update(dict(zip(split[1::2],split[2::2])))
    a = e.anim(n)
    body = e.track(n,0,0,e.duration(a))
    if n==3005:
        body[9] = int(e.get(n,'velset')[0]['x'])*4000
        assert e.get(n,'nothitby')[0]['time']=='10'
        e.event(n,24,0,e.duration(a))
    else:
        first,air,last = e.get(n,'velset')
        for i,vel in enumerate((first,last)):
            body[28+i*3:31+i*3] = [time(vel['trigger1'],e.clips[a]),int(vel['x'])*4000,0]
        assert air['y']=='-2' and 'time=13' in compact(e.get(n,'changestate')[0]['trigger1'])
    fx = e.get(n,'explod')[0]
    anim = int(fx['anim'])
    scale,sy = map(float,fx['scale'].split(','))
    p = e.track(anim,10 if fx.get('facing')=='-1' else 2,time(fx['trigger1'],[]),
                e.duration(anim),pair(fx['pos']),anim=anim,scale=scale,cap=42)
    p[1] = -round(1000*sy/scale)
    return e.result(n,key,0)


def build(root,base,out,names):
    out.mkdir(parents=True,exist_ok=True)
    i = names.index('G6_Zabuza')
    folder = root/'chars'/names[i]
    files,d = definition(folder)
    common = read(files[field(d,'stcommon')])
    with (base/'tech3920.bin').open('rb') as f:
        before = decode(record(f,i))[1]
    merged = compact_book(latest(base,'tech',i))
    additions = [(3000,water(WaterExport(folder))[0])]
    raw,label = mist(Export(folder))
    additions.append((3100,raw))
    for n,key in [(2060,64),(2070,65),(3005,66)]:
        additions.append((n,escape(Export(folder),n,key,common)))
    for n,raw in additions:
        print(n,len(zlib.decompress(raw)),len(zlib.decompress(merged)))
        merged = merge_book(merged,raw,compact=True)
    after = decode(merged)[1]
    assert all(after[k]==v for k,v in before.items() if k!=(3000,7))
    assert len(after)==len(before)+4
    with (base/'cues3920.bin').open('rb') as f:
        old = record(f,i)
    ids = {3100,991,2060,2070,3005}
    cues,_,_,missing = compile_actor((i,folder,ids,bank(root/'data/common.snd')),extra_states=common)
    assert not missing
    sound = merge_cues(old,cues,ids,True)
    print('tech',len(zlib.decompress(merged)),'cues',len(zlib.decompress(sound)))
    guide = bytearray((base/'guide.bin').read_bytes())
    def title(index,n,k,name):
        idx = next(j for j in range(index*24,index*24+24) if not any(guide[j*56:j*56+56]))
        pack_into('>ii48s',guide,idx*56,n,k,name.encode('ascii')[:47])
    title(i,3100,8,label)
    j = names.index('G6_Jiraiya')
    folder = root/'chars'/names[j]
    records,states,label = mount(folder)
    with (base/'tech3920.bin').open('rb') as f:
        mount_book = compact_book(record(f,j))
    for entry in records:
        mount_book = merge_book(mount_book,entry,compact=True)
    with (base/'cues3920.bin').open('rb') as f:
        audio = record(f,j)
    events,_,_,missing = compile_actor((j,folder,states,bank(root/'data/common.snd')),
                                       texture_scale=.25,random_states=states)
    assert not missing
    mount_audio = merge_cues(audio,events,states,True)
    print('mount',len(zlib.decompress(mount_book)),len(zlib.decompress(mount_audio)))
    title(j,3000,7,label)
    for file,blob,other in [('tech',merged,mount_book),('cues',sound,mount_audio)]:
        with (out/(file+'3921.bin')).open('wb') as f:
            f.write(bytes(139*8))
            write_record(f,i,blob)
            write_record(f,j,other)
    (out/'guide.bin').write_bytes(guide)


if __name__=='__main__':
    build(*map(Path,sys.argv[1:]),[s.split('\t')[1] for s in sys.stdin.read().splitlines()[:134]])
