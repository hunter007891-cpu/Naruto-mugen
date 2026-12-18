"""Attach AIR blend flags to existing technique frames without re-encoding SFF."""
from pathlib import Path
import re,struct,sys,zlib
from motion import cns,fields
from combat_assets import actions

def patch(folder,data):
    count,size=struct.unpack_from('>ii',data)
    if not count:return 0
    text,_=cns(folder)
    parts=re.split(r'(?m)^\s*\[statedef\s+(\d+)\s*(?:,[^\]\n]*)?\]',text)
    states=dict(zip(parts[1::2],parts[2::2]))
    flags={}
    clips=actions(max(folder.glob('*.[aA][iI][rR]'),key=lambda p:p.stat().st_size),True,blend_flags=flags)
    ptr=8
    changed=0
    for _ in range(count):
        _,_,_,tracks,sounds=struct.unpack_from('>5i',data,ptr)
        ptr+=20
        for _ in range(tracks):
            n,kind,_,_,_,_,_,off,frames=struct.unpack_from('>9i',data,ptr+12)
            ptr+=84
            anim=n if kind==2 else int(fields(states[str(n)].split('[')[0])['anim'])
            assert len(clips[anim])==frames
            p=len(data)-size+off
            for j in range(frames):
                flip,time,boxes=struct.unpack_from('>3i',data,p+24)
                flag=flags.get((anim,j),0)
                if flag:changed+=1
                struct.pack_into('>i',data,p+24,(flip&1)|flag)
                p+=36+16*boxes
        ptr+=12*sounds
    assert ptr+size==len(data)
    return changed

if __name__=='__main__':
    root,bank=map(Path,sys.argv[1:])
    dest=bank.with_suffix('.new')
    with bank.open('rb') as src,dest.open('wb') as dst:
        dst.write(bytes(134*8))
        rows=sys.stdin.read().splitlines()[:134]
        assert len(rows)==134
        for i,line in enumerate(rows):
            folder=root/'chars'/line.split('\t')[1]
            src.seek(8*i)
            pos,size=struct.unpack('>II',src.read(8))
            src.seek(pos)
            data=bytearray(zlib.decompress(src.read(size)))
            n=patch(folder,data)
            print(i,folder.name,n,flush=True)
            blob=zlib.compress(data,5)
            pos=dst.tell()
            dst.seek(i*8);dst.write(struct.pack('>II',pos,len(blob)))
            dst.seek(pos);dst.write(blob)
    dest.replace(bank)
