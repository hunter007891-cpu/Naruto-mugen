"""Check converted UI, viewport limits, player assets and audio lengths."""
from pathlib import Path
import gzip
import struct
import sys
from PIL import Image

d=Path(sys.argv[1])
assert len(gzip.decompress((d/'tiles.gz').read_bytes()))==199*53*29*4
assert len(gzip.decompress((d/'ui.gz').read_bytes()))==(50*29*3+99*99)*4
for i in range(29):
    with Image.open(d/f's{i}.jpg') as a:
        a.load()
        assert a.size==(1920,1080)
    floor,left,width,top,height,lo,hi,x0,x1,follow,threshold,tension,p1,p2=struct.unpack('>14i',(d/f'y{i}').read_bytes())
    assert 0<floor<720 and width>=1280 and height>=720 and 0<lo<=hi
    assert x0<=0<=x1 and -640<p1<0<p2<640
    if i==13: assert (floor,hi,p1,p2)==(600,700,-450,450)
ids=[i for i in range(134) if (d/f'p{i}.gz').exists()]
assert len(ids)==134
clips=0
# Regenerate this manifest with audit_blanks.py from the original AIR files.
blanks=set()
for row in Path(__file__).with_name('air_blanks.tsv').read_text().splitlines():
    actor,slot,frame,anim,group,num=map(int,row.split())
    assert group<0
    if slot in (4,5) or slot>=8:
        blanks.add((actor,slot,frame))
for i in ids:
    motion=struct.unpack('>357i',(d/f'm{i}.bin').read_bytes())
    assert 0<min(motion[:4]) and motion[4]<0<motion[5]
    assert 0<=motion[76]<=1000
    if i==7:
        assert motion[64]==210 and motion[17]==12
        assert motion[81:85]==(-16000,-16000,4000,2)
        assert motion[134:139]==(-16000,-8000,0,87,5)
    raw=gzip.decompress((d/f'p{i}.gz').read_bytes())
    counts=struct.unpack_from('>19I',raw,4)
    assert 0<len(raw)-80-276*sum(counts)<=20000000
    for j in range(sum(counts[:4])):
        frame=80+276*j
        assert struct.unpack_from('>h',raw,frame+18)[0]>0,(i,j,'missing body')
        if i==103 and j<sum(counts[:2]):
            h,y=struct.unpack_from('>h2xh',raw,frame+6)
            assert h+y==4,(i,j,'feet',h+y)
    for action in (4,5,*range(8,19)):
        k=action-4 if action<6 else action-6
        assert bool(counts[action])==bool(motion[63+k])
        if not counts[action]: continue
        active=False
        for j in range(sum(counts[:action]),sum(counts[:action+1])):
            off=80+276*j
            # Do not substitute artwork for intentional AIR blanks.
            pixel,w,h=struct.unpack_from(">Ihh",raw,off)
            start=80+276*sum(counts)+pixel
            if (i,action,j) in blanks:
                assert w==h==1 and raw[start:start+4]==bytes(4)
                blanks.remove((i,action,j))
            else:
                assert w*h>1 and any(raw[start+3:start+4*w*h:4]),(i,action,j)
            na,nh=struct.unpack_from('>hh',raw,off+16)
            assert 0<=na<=16 and 0<=nh<=16
            if i==7 and action==5 and j==sum(counts[:5])+3:
                assert na==1 and struct.unpack_from('>4h',raw,off+20)==(12,-46,105,-11)
            active|=na>0
            for k in range(32):
                l,t,r,b=struct.unpack_from('>4h',raw,off+20+8*k)
                assert l<=r and t<=b
        assert active,(i,action)
    assert len(gzip.decompress((d/f'h{i}.gz').read_bytes()))==480*138*4
    with gzip.open(d/f'a{i}.gz') as f:
        f.read(292*14*4)
        for _ in range(13):
            f.read(4)
            for j in range(3):
                n=struct.unpack('>I',f.read(4))[0]
                offset=struct.unpack(">I",f.read(4))[0]
                assert n<=8000 and offset+2*n<=(d/"voices.pcm").stat().st_size
                clips+=bool(n)
        assert not f.read()
print('29 stages, 134 portraits,',clips,'nonempty audio clips')
with gzip.open(d/'sparks.gz') as fx:
    size,count=struct.unpack('>II',fx.read(8))
    assert 0<size<=24000000 and 0<count<=3484
    seen=set()
    for _ in range(count):
        actor,k,target,x,y,facing,n=struct.unpack('>7i',fx.read(28))
        assert actor in ids and 0<=k<26 and 1<=n<=16 and (actor,k) not in seen
        assert target in (0,1) and facing in (-1,1)
        seen.add((actor,k))
        for _ in range(n):
            offset,w,h,x,y,t,alpha=struct.unpack('>7i',fx.read(28))
            assert 0<w<=384 and 0<h<=384 and t>0 and 0<=alpha<=256
            assert offset>=0 and (offset+w*h)*4<=size
    assert len(fx.read())==size
    for base in (0,13):
        events=[i for i,k in seen if base<=k<base+13]
        print(len(events),"guard" if base else "hit","effects for",len(set(events)),"fighters")

# Compare actual atlas pixels, since matching state numbers are common across forms.
def pose(i,action):
    raw=gzip.decompress((d/f'p{i}.gz').read_bytes())
    counts=struct.unpack_from('>19I',raw,4)
    assert counts[action],(i,action)
    pixel,w,h=struct.unpack_from('>Ihh',raw,80+276*sum(counts[:action]))
    offset=80+276*sum(counts)+pixel
    return raw[offset:offset+4*w*h]

for normal,variant in [(0,1),(2,3),(2,4),(2,6),(11,12),(13,14)]:
    for state in (0,1,4):
        assert pose(normal,state)!=pose(variant,state),(normal,variant,state)
for i in (126,130,132):
    for state in range(8): assert pose(i,state)
print('Distinct idle, walk and light attack in six form pairs. Giant poses present.')

assert not blanks,blanks
