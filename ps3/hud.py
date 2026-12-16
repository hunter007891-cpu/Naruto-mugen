"""Battle CliMAX fightHD.def, single lifebar and character HitDef export."""
import gzip
import io
import re
import struct
import sys
import wave
from pathlib import Path
import numpy as np
from PIL import Image
from assets import SFF


def bank(path):
    data=path.read_bytes()
    count,p=struct.unpack_from('<II',data,16)
    result={}
    for _ in range(count):
        nxt,size,g,i=struct.unpack_from('<IIII',data,p)
        result[g,i]=data[p+16:p+16+size]
        p=nxt
    return result


def pcm(blob):
    with wave.open(io.BytesIO(blob)) as w:
        hz=w.getframerate()
        data=w.readframes(hz//2)
        a=np.frombuffer(data,'<i2' if w.getsampwidth()==2 else 'u1').astype(float)
        if w.getsampwidth()==1: a=(a-128)*256
        a=a.reshape(-1,w.getnchannels()).mean(axis=1)
        samples=np.interp(np.arange(0,len(a),hz/16000),np.arange(len(a)),a)[:8000]
        samples[-min(len(samples),100):]*=np.linspace(1,0,min(len(samples),100))
        return samples.astype('>i2').tobytes()


def art(im):
    return im.convert('RGBA').tobytes()


def sequences(d,s,f):
    """Export the two announcement timelines, sharing repeated SFF images."""
    definition=(d/'fightHD.def').read_text('latin1')
    cache={}
    runs=bytearray()
    for number in (301,302):
        block=definition.split(f'[Begin Action {number}]')[1].split('[')[0]
        frames=[]
        for line in block.splitlines():
            if not re.match(r'^33[23],',line): continue
            parts=line.partition(';')[0].split(',')
            g,i,dx,dy,t=map(int,parts[:5])
            if (g,i) not in cache:
                im,x,y=s.sprite((g,i))
                a=np.asarray(im.convert('RGBA')).view('>u4').reshape(-1)
                starts=np.flatnonzero(np.r_[True,a[1:]!=a[:-1]])
                ends=np.r_[starts[1:],len(a)]
                visible=(a[starts]&255)!=0
                start=starts[visible]
                data=np.stack((start,ends[visible]-start,a[start]),axis=1).astype('>u4')
                cache[g,i]=(len(runs)//12,len(data),im.width,640-x,360-y)
                runs.extend(data.tobytes())
            off,count,w,x,y=cache[g,i]
            frames.append((off,count,w,x+dx,y+dy,t,int('AS256D0' in line)))
        f.write(struct.pack('>I',len(frames)))
        for frame in frames: f.write(struct.pack('>7i',*frame))
        print(number,len(frames),sum(r[5] for r in frames))
    print('run bytes',len(runs))
    f.write(struct.pack('>I',len(runs))+runs)


def sounds(body,snd,common):
    # PlaySnd can follow HitDef in the file. Ignore unrelated controller values and group 0 voices.
    blocks=re.split(r'(?m)^\s*\[state\b',body)
    swings=[]; voices=[]
    for b in blocks:

        if not re.search(r'(?m)^\s*type\s*=\s*playsnd\b',b): continue
        for src,g,n in re.findall(r'(?m)^\s*value\s*=\s*([sf]?)\s*(\d+)\s*,\s*(\d+)',b):
            voice = g=='0' and src!='f'
            blob=(common if src=='f' else snd).get((int(g),int(n)))
            if blob: (voices if voice else swings).append(blob)
    result=[(swings or voices or [None])[-1]]
    for field in ('hitsound','guardsound'):
        m=re.search(r'(?m)^\s*'+field+r'\s*=\s*([sf]?)\s*(-?\d+)(?:\s*,\s*(\d+))?',body)
        if m and m[2]=='-1': result.append(b'')
        elif m and m[3]: result.append((snd if m[1]=='s' else common).get((int(m[2]),int(m[3]))))
        else: result.append(None)
    return result


def export(root,out,slots):
    d=root/'data/MugenClimax'
    s=SFF(d/'fightHD.sff')
    bg=Image.new('RGBA',(1280,164))
    for key in [(11,0),(11,2)]:
        im,x,y=s.sprite(key)
        bg.alpha_composite(im,(640-x,89-y) if key==(11,1) else (-x,-y))
    with gzip.open(out/'hud.gz','wb') as f:
        f.write(art(bg))
        for key in [(200,0),(201,0),(202,0),(202,1),(210,0),(211,0)]:
            im,x,y=s.sprite(key)
            print(key,im.size,x,y)
            f.write(art(im))
        for file,chars,w,h in [('Time','0123456789o',38,40),('Power','0123456789',25,23)]:
            font=SFF(d/f'VPHD_{file}.sff')
            for ch in chars:
                im=font.sprite((0,ord(ch)))[0]
                f.write(art(im.resize((w,h))))
        sequences(d,s,f)
    b=(d/'EVE_KOF.fnt').read_bytes()
    pos,size,txt=struct.unpack_from('<III',b,16)
    sheet=Image.open(io.BytesIO(b[pos:pos+size]))
    sheet.info['transparency']=0
    sheet=sheet.convert('RGBA')
    glyphs={k:sheet.crop((int(x),0,int(x)+int(w),70)) for k,x,w in
            re.findall(r'(?m)^(.) +(\d+) +(\d+)',b[txt:].decode('latin1'))}
    names=(out/'names.bin').read_bytes()
    common=bank(root/'data/common.snd')

    for i,line in enumerate(slots[:134]):
        if not (out/f'p{i}.gz').exists(): continue
        folder=root/'chars'/line.split('\t')[1]
        name=names[64*i:64*i+64].split(b'\0')[0].decode().upper()
        for definition in sorted(folder.glob('*.[dD][eE][fF]')):
            match=re.search(r'(?im)^\s*displayname\s*=\s*"([^"]+)"',definition.read_text('latin1'))
            if match:
                name=match[1].upper()
                break
        text=Image.new('RGBA',(1800,70))
        x=0
        for c in name:
            if c in glyphs:
                a=glyphs[c]
                text.alpha_composite(a,(x,0))
                x+=a.width-23
            else: x+=32
        panel=Image.new('RGBA',(292,14))
        panel.alpha_composite(text.resize((360,14),Image.Resampling.LANCZOS))
        snd=bank(max(folder.glob('*.[sS][nN][dD]'),key=lambda p:p.stat().st_size))
        cns='\n'.join(p.read_text('latin1') for p in sorted(folder.glob('*.[cC][nN][sS]')))
        blocks=re.split(r'(?im)^\s*\[statedef\s+(\d+)\s*\]',re.sub(';[^\n]*','',cns.lower()))
        states=dict(zip(blocks[1::2],blocks[2::2]))
        with gzip.open(out/f'a{i}.gz','wb') as f:
            f.write(art(panel))
            ids=struct.unpack_from('>13i',(out/f'm{i}.bin').read_bytes(),63*4)
            for slot,state in enumerate(map(str,ids)):
                # Kimimaro 1500 switches S9,49 to S9,48 after tick 45.
                # Store the late hit in the unused eighth move record.
                if i==81 and slot==7:
                    assert state=='0' and ids[5]==1500
                    late=pcm(snd[9,48])
                    f.write(struct.pack('>III',0,0,len(late)//2)+late+bytes(4))
                    continue
                if state=='0':
                    f.write(bytes(16))
                    continue
                body=states[state]
                power=re.search(r'(?m)^\s*poweradd\s*=\s*(\d+)',body)
                f.write(struct.pack('>I',min(int(power[1]),1000) if power else 0))
                cues=sounds(body,snd,common)
                if i==63 and state=='3500': cues[1]=snd[1,8]
                if i==81 and state=='1500': cues[1]=snd[9,49]
                # Some attacks assign the HitDef to a helper, not the parent.
                for ctrl in re.split(r'(?m)^\s*\[state\b',body):
                    if not re.search(r'(?m)^\s*type\s*=\s*helper\b',ctrl): continue
                    target=re.search(r'(?m)^\s*stateno\s*=\s*(\d+)\s*$',ctrl)
                    if not target: continue
                    child=sounds(states.get(target[1],''),snd,common)
                    for j in (1,2):
                        if cues[j] is None: cues[j]=child[j]
                for field,sound in zip(('swing','hit','guard'),cues):
                    if sound is None and field in ('guard','hit'):
                        # Common MUGEN cues only for absent references, never explicit -1.
                        key=(6,0) if field=='guard' else (5,0)
                        print('common fallback',i,state,field,key)
                        sound=common[key]
                    if sound is None: print('unresolved',i,state,field)
                    elif not sound: print('silent',i,state,field)
                    data=pcm(sound) if sound else b''
                    f.write(struct.pack('>I',len(data)//2)+data)


if __name__=='__main__':
    export(Path(sys.argv[1]),Path(sys.argv[2]),sys.stdin.read().splitlines())
