"""Encode mono tracks for streaming on the PPU."""
import re
import subprocess
import sys
from pathlib import Path

root,dest=map(Path,sys.argv[1:])
sounds={p.name.lower():p for p in (root/'sound').iterdir()}
def encode(i,args):
    subprocess.run(['ffmpeg','-nostdin','-loglevel','error','-y',*args,'-ac','1','-ar','24000',
                    '-c:a','libvorbis','-q:a','0',str(dest/f'music{i}.ogg')],check=True)
for i in range(3):
    pcm=dest/f'music{i}.pcm'
    if pcm.exists():
        encode(i,['-f','mulaw','-ar','24000','-i',str(pcm)])
        pcm.unlink()
for i,line in enumerate(l for l in sys.stdin if l.startswith('S') and 'Reconstruction' not in l):
    stage=root/line.strip().split('\t')[1]
    data=re.sub(';[^\n]*','',stage.read_text('latin1').lower())
    bg=re.search(r'(?m)^\s*bgmusic\s*=\s*(.*)',data)
    name=bg[1].strip().replace('\\','/').split('/')[-1] if bg else ''
    print(i,stage.stem,name, name in sounds,flush=True)
    if name in sounds:
        encode(i+3,['-i',str(sounds[name]),'-t','90','-af','volume=0.35,afade=t=out:st=88:d=2'])
