"""VictoryBG and 9000,2 winner strips from the supplied Battle Climax data."""
import io
import re
import struct
import subprocess
import sys
import textwrap
import unicodedata
from pathlib import Path
from PIL import Image
from assets import SFF

root,out=map(Path,sys.argv[1:])
system=SFF(root/'data/systemHD.sff')
bg=Image.new('RGBA',(1280,720),'black')
for n,x,y in ((0,640,0),(8,37,433),(11,640,0)):
    layer,u,v=system.sprite((500,n))
    bg.alpha_composite(layer,(x-u,y-v))
bg.convert('RGB').save(out/'winner.jpg',quality=92)
folders=[root/'chars'/line.split('\t')[1] for line in sys.stdin.read().splitlines()[:134]]
assert len(folders)==134
with (out/'winner.bin').open('wb') as bank:
    bank.write(bytes(134*8))
    for i,folder in enumerate(folders):
        s=SFF(max(folder.glob('*.[sS][fF][fF]'),key=lambda p:p.stat().st_size))
        image=bg.crop((0,131,1280,382))
        try:
            layer,x,y=s.sprite((9000,2))
            image.alpha_composite(layer,(-x,-y))
        except (KeyError,ValueError):
            print('missing',i)
        stream=io.BytesIO()
        image.convert('RGB').resize((832,163),Image.Resampling.LANCZOS).save(stream,format='JPEG',quality=76,optimize=True)
        data=stream.getvalue()
        lines=[]
        for path in sorted(folder.glob('*.[cC][nN][sS]')):
            for quote in re.findall(r'(?im)^\s*victory\d+\s*=\s*"([^"\n]+)"',path.read_text('latin1')):
                text=unicodedata.normalize('NFKD',quote).encode('ascii','ignore').decode().strip()
                if text and text not in lines: lines.append(text)
        print(i,folder.name,len(lines),len(data),flush=True)
        pos=bank.tell()
        bank.seek(i*8)
        bank.write(struct.pack('>II',pos,len(data)))
        bank.seek(pos)
        for j in range(4):
            quote=lines[j%len(lines)] if lines else 'Winner!'
            for line in (textwrap.wrap(quote,73)+['']*3)[:3]:
                bank.write(line.encode().ljust(74,b'\0'))
        bank.write(data)
subprocess.run(['ffmpeg','-nostdin','-y','-loglevel','error','-i',str(root/'data/win.mp3'),
                '-ac','1','-ar','24000','-af','volume=0.35','-c:a','libvorbis','-q:a','0',str(out/'music32.ogg')],check=True)
