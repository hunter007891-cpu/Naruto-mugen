"""Compare installed idle pixels directly against the DEF-selected SFF/AIR."""
import gzip,sys
from pathlib import Path
from struct import unpack_from
from combat_assets import SFF,actions
from cancels import definition,field

def check(folder,body,action):
    files,d=definition(folder)
    s=SFF(files[field(d,'sprite')])
    air=actions(files[field(d,'anim')])[action]
    raw=gzip.decompress(body.read_bytes())
    counts=unpack_from('>19I',raw,4)
    assert len(air)==counts[0]
    atlas=80+sum(counts)*276
    for j,(key,x,y,t,flip,*_) in enumerate(air):
        im,ax,ay=s.sprite(key)
        clip=im.crop(im.getbbox())
        pos,w,h=unpack_from('>Ihh',raw,80+276*j)
        start=atlas+pos
        assert (w,h)==clip.size and raw[start:start+w*h*4]==clip.tobytes(),(folder,j,key)
    print(folder.name,action,len(air),sum(r[3] for r in air),'ticks RGBA OK')

if __name__=='__main__':
    root,base=map(Path,sys.argv[1:])
    names=[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]]
    for name in ('G6_Zabuza','C-Rin','G6_MaskedMan','G6_Obito','G6_Jiraiya','G6_Jiraiya_Sennin'):
        check(root/'chars'/name,base/f'p{names.index(name)}.gz',15000 if name.endswith('Sennin') else 0)
