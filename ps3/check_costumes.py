"""Compare deployed RGBA and axes with the fighter's own SFF and AIR."""
import gzip,sys,zlib
from struct import unpack_from
from pathlib import Path
from appearance import COSTUMES
from cancels import definition,field
from combat_assets import actions,SFF
from bank_ids import record
from costume_tracks import tracks
from movement import ACTIONS
from PIL import Image

def check(folder,game,i,spec):
    files,d=definition(folder)
    a=actions(files[field(d,'anim')],first=True)
    s=SFF(files[field(d,'sprite')])
    _,base,hurt,intro,offset=spec
    tested=0
    latest=game/'tech3919.bin'
    current=latest.exists()
    if i in (48,93) and (game/'tech3920.bin').exists():latest=game/'tech3920.bin'
    if not current:latest=game/'tech3918.bin'
    def verify(src,at,length,action,atlas,tech=False):
        nonlocal tested
        rows=a[action]
        assert 0<length<=len(rows),(folder,action,length)
        for key,x,y,t,flip,*clsn in rows[:length]:
            if tech:
                start,w,h,dx,dy,ratio,flags,ticks,n,m=unpack_from('>10i',src,at)
                assert ratio>=1000
                if current and action==21000:
                    assert (n,m)==tuple(map(len,clsn))
                    for k,box in enumerate(clsn[0]+clsn[1]):
                        assert unpack_from('>4i',src,at+40+16*k)==tuple(box)
                at+=40+16*(n+m)
            else:
                start,w,h,dx,dy,ticks,flags=unpack_from('>I6h',src,at)
                at+=276
            if tech and key[0]<0:
                assert ticks==t and w==h==1 and src[start:start+4]==bytes(4)
                tested+=1
                continue
            img,ax,ay=s.sprite(key)
            b=img.getbbox()
            img=img.crop(b)
            ax-=b[0];ay-=b[1]
            if tech and ratio>1000:
                scale=(80 if current and (i==48 or action in (2410,2420,2430)) else 72)/max(img.size)
                assert round(1000/scale)==ratio,(key,action,ratio,scale,img.size,w,h)
                assert (w,h)==tuple(round(v*scale) for v in img.size)
                img=img.resize((w,h),Image.Resampling.LANCZOS)
            if current and tech and action==21000:assert ticks==t
            assert (w,h)==img.size and ticks>0,(folder,action,key)
            assert (dx,dy,flags&1)==(x+(ax-(round(w*ratio/1000) if tech else w) if flip else -ax),y-ay,int(flip)),(folder,action,key)
            assert src[atlas+start:atlas+start+4*w*h]==img.tobytes(),(folder,action,key)
            tested+=1
    raw=gzip.decompress((game/f'p{i}.gz').read_bytes())
    counts=unpack_from('>19I',raw,4)
    for k,n in enumerate([base,base+20,base+41,base+130,None,None,hurt+5000,hurt+5110]):
        if n is None:continue
        verify(raw,80+276*sum(counts[:k]),counts[k],n,80+276*sum(counts))
    with (game/'entries.bin').open('rb') as f:raw=zlib.decompress(record(f,i))
    counts=unpack_from('>10I',raw)
    verify(raw,40,counts[0],intro or base,40+276*sum(counts))
    with (game/'poses.bin').open('rb') as f:raw=zlib.decompress(record(f,i))
    counts=raw[:32:2]
    for k,n in enumerate(ACTIONS):
        if counts[k] and n!=7015:verify(raw,32+276*sum(counts[:k]),counts[k],base+n,32+276*sum(counts))
    if current and i==48:
        a=actions(files[field(d,'anim')],True,first=True)
        with latest.open('rb') as f:raw=zlib.decompress(record(f,i))
        data=raw[-unpack_from('>I',raw,4)[0]:]
        # TimeMod restarts at 6, 12 or 48. Check every repeated frame.
        for action,first,elem,reps in [(15222,6,1,7),(15620,12,1,7),(18201,48,2,17)]:
            cycle=a[action]
            prefix=[]
            for row in cycle:
                if not first:break
                ticks=min(first,row[3])
                prefix.append((*row[:3],ticks,*row[4:]))
                first-=ticks
            assert not first
            a[action]=prefix+cycle[elem:]*reps
        found=set()
        for root,state,count,pos,src in tracks(raw):
            if root==18100:continue  # repeated slots checked by test_finish
            action={1100:17100,170010:17002,17002:15222}.get(state,state)
            assert len(a[action])==count,(state,len(a[action]),count)
            verify(data,src,count,action,0,True)
            found.add(root)
        assert len(found)==19
    if i==23:
        a=actions(files[field(d,'anim')],True,first=True)
        raw=gzip.decompress((game/'p23.gz').read_bytes())
        counts=unpack_from('>19I',raw,4)
        for k,n in [(4,2200),(5,2210),(8,2220),(9,2300),(14,2410),(15,2420),(16,2600),(17,2610),(18,2620)]:
            verify(raw,80+276*sum(counts[:k]),counts[k],n,80+276*sum(counts))
        with latest.open('rb') as f:raw=zlib.decompress(record(f,i))
        data=raw[-unpack_from('>I',raw,4)[0]:]
        found=set()
        special={1000:21000,1100:21100,415:2415}
        for root,state,count,pos,src in tracks(raw):
            if state in special:
                verify(data,src,count,special[state],0,True)
                found.add(state)
        assert found==set(special)
    if i==93:
        a=actions(files[field(d,"anim")],True,first=True)
        expected={2200,2300,2400,2600,2210,2310,2220,2320,2610}
        if current:expected.update((2410,2420,2430))
        with latest.open('rb') as f:raw=zlib.decompress(record(f,i))
        data=raw[-unpack_from('>I',raw,4)[0]:]
        found=set()
        for root,state,count,pos,src in tracks(raw):
            # Parent animations in RikudouMode.cns. Helpers use their own AIR.
            if state not in expected:continue
            action={2300:2210,2400:2310,2600:2200,2610:2210}.get(state,state)
            verify(data,src,count,action,0,True)
            found.add(state)
        assert found==expected
    print(i,folder.name,tested,'frames match AIR axes and SFF pixels')
    return tested

if __name__=='__main__':
    root,game=map(Path,sys.argv[1:])
    slots=[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]]
    print(sum(check(root/'chars'/n,game,slots.index(n),spec) for n,spec in COSTUMES.items()),'verified')
