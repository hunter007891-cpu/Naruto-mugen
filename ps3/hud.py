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


def export(root,out,slots):
    d=root/'data/MugenClimax'
    s=SFF(d/'fightHD.sff')
    bg=Image.new('RGBA',(1280,164))
    for key in [(11,1),(11,0),(11,2)]:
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
        for key in [(332,14),(333,12)]:
            im=s.sprite(key)[0]
            print(key,im.size)
            f.write(struct.pack('>II',*im.size)+art(im))
    b=(d/'EVE_KOF.fnt').read_bytes()
    pos,size,txt=struct.unpack_from('<III',b,16)
    sheet=Image.open(io.BytesIO(b[pos:pos+size]))
    sheet.info['transparency']=0
    sheet=sheet.convert('RGBA')
    glyphs={k:sheet.crop((int(x),0,int(x)+int(w),70)) for k,x,w in
            re.findall(r'(?m)^(.) +(\d+) +(\d+)',b[txt:].decode('latin1'))}
    names=(out/'names.bin').read_bytes()
    common=bank(root/'data/common.snd')
    base=bank(root/'chars/G6_Naruto_Kid/Naruto.snd')
    for i,line in enumerate(slots[:134]):
        if not (out/f'p{i}.gz').exists(): continue
        folder=root/'chars'/line.split('\t')[1]
        name=names[64*i:64*i+64].split(b'\0')[0].decode().upper()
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
            for state in ('200','210'):
                body=states.get(state,'')
                power=re.search(r'(?m)^\s*poweradd\s*=\s*(\d+)',body)
                f.write(struct.pack('>I',min(int(power[1]),1000) if power else 0))
                for field,default in [('value',(5,6)),('hitsound',(1,6)),('guardsound',(4,1))]:
                    matches=re.findall(r'(?m)^\s*'+field+r'\s*=\s*([sf]?)\s*(\d+)\s*,\s*(\d+)',body.split('type = hitdef')[0] if field=='value' else body)
                    sound=None
                    for src,g,n in matches:
                        if field=='value' and (src!='s' or g!='5'): continue
                        sound=(snd if src=='s' else common).get((int(g),int(n)))
                        if sound: break
                    try: data=pcm(sound or base[default])
                    except (wave.Error,ValueError,EOFError): data=pcm(base[default])
                    f.write(struct.pack('>I',len(data)//2)+data)
                    if not sound: print('fallback',i,state,field)


if __name__=='__main__':
    export(Path(sys.argv[1]),Path(sys.argv[2]),sys.stdin.read().splitlines())
