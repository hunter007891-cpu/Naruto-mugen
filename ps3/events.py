"""Index per-fighter sound events without duplicating shared samples."""
import audioop
import gzip
import io
import re
import struct
import sys
import wave
from pathlib import Path
from hud import bank,sounds

data=bytearray()
cache={}
def pack(blob):
    if not blob: return 0,0
    if blob in cache: return cache[blob]
    with wave.open(io.BytesIO(blob)) as w:
        hz=w.getframerate()
        width=w.getsampwidth()
        raw=w.readframes(hz*3//2)
        if width==1: raw=audioop.bias(raw,1,-128)
        raw=audioop.lin2lin(raw,width,2)
        if w.getnchannels()==2: raw=audioop.tomono(raw,2,.5,.5)
        raw=audioop.ratecv(raw,2,1,hz,12000,None)[0]
        raw=audioop.mul(raw,2,min(3,16500/max(1,audioop.max(raw,2))))
        encoded=audioop.lin2ulaw(raw,2)
    cache[blob]=len(data),len(encoded)
    data.extend(encoded)
    return cache[blob]

if __name__=='__main__':
    root,out=map(Path,sys.argv[1:])
    common=bank(root/'data/common.snd')
    casts=gzip.decompress((out/'casts.gz').read_bytes())
    entries=(out.parent.parent.parent/'entries32.txt').read_text().splitlines()
    index=bytearray()
    for i,line in enumerate(list(sys.stdin)[:134]):
        folder=root/'chars'/line.strip().split('\t')[1]
        snd=bank(max(folder.glob('*.[sS][nN][dD]'),key=lambda p:p.stat().st_size))
        text='\n'.join(p.read_text('latin1').lower() for p in folder.glob('*.[cC][nN][sS]') if 'common' not in p.name.lower())
        parts=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*\]',re.sub(';[^\n]*','',text))
        states=dict(zip(map(int,parts[1::2]),parts[2::2]))
        intro=int(entries[i].split()[-11])
        start=states.get(intro,'') if intro else ''
        shake=int('envshake' in start)
        cast,helper=struct.unpack_from('>ii',casts,13524*i)
        def cue(k):
            return sounds(states.get(k,''),snd,common)[0] if k else None
        voice=cue(intro) or cue(190) or next((v for (g,n),v in snd.items() if g==0),None)
        clips=[voice,cue(40) or common[6,0],cue(cast) or cue(helper),sounds(states.get(helper,''),snd,common)[1]]
        # Preserve a separate voice channel when an attack also plays an effect.
        moves=struct.unpack_from('>13i',(out/f'm{i}.bin').read_bytes(),63*4)
        def cry(n):
            body=states.get(n,'')
            for block in re.split(r'(?m)^\s*\[state\b',body):
                if not re.search(r'(?m)^\s*type\s*=\s*playsnd\b',block): continue
                m=re.search(r'(?m)^\s*value\s*=\s*s?0\s*,\s*(\d+)',block)
                if m and (0,int(m[1])) in snd: return snd[0,int(m[1])]
        clips.extend([cue(500),cry(moves[4]),cry(moves[5])])
        print(i,folder.name,intro,shake,*map(bool,clips))
        for blob in clips:
            index.extend(struct.pack('>II',*pack(blob)))
        index.extend(struct.pack('>I',shake))
    (out/'events.bin').write_bytes(index+data)
