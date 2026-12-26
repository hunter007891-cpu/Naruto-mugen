"""Build 01.18 over 01.17 without modifying the PC or installed sources."""
from pathlib import Path
import gzip,sys,zlib,struct
from appearance import COSTUMES,audit
from combat_assets import fighter
import movement,entrances,retreat
from patch_banks import write_record

def rewrite(src,dest,patch,count,width=8):
    raw=src.read_bytes()
    with dest.open('wb') as out:
        out.write(bytes(count*width))
        for i in range(count):
            start,n=struct.unpack_from('>II',raw,i*width)
            old=raw[start:start+n]
            assert len(old)==n
            blob=patch.get(i,old)
            if not blob:continue
            if width==8:write_record(out,i,blob)
            else:
                pos=out.tell()
                out.seek(i*width)
                out.write(struct.pack('>III',pos,len(blob),zlib.crc32(blob)))
                out.seek(pos)
                out.write(blob)

def build(root,base,out,names):
    out.mkdir(exist_ok=True,parents=True)
    assert len(names)==len(set(names))==134
    audit(root,names,out/'costumes.tsv')
    poses,entries,dashes={},{},{}
    for name,spec in COSTUMES.items():
        i=names.index(name)
        f=root/'chars'/name
        m,raw=fighter(f,f,costume=spec)
        assert m==(base/f'm{i}.bin').read_bytes(),('motion changed',name)
        before=gzip.decompress((base/f'p{i}.gz').read_bytes())
        raw=before[:4]+raw[4:]  # retain the original world scale
        (out/f'p{i}.gz').write_bytes(gzip.compress(raw,mtime=0))
        poses[i]=movement.build(f,i,False,spec)
        entries[i]=entrances.pack(f,i,spec)
        body=zlib.decompress(poses[i])
        room=1500000-(len(body)-32-276*sum(body[:32:2]))
        if struct.unpack_from('>I',(base/'retreat.bin').read_bytes(),12*i+4)[0]:
            dash,meta=retreat.compile_dash(f,room,spec)
            dashes[i]=zlib.compress(dash,6)
            print('retreat',i,*meta)
    rewrite(base/'poses.bin',out/'poses.bin',poses,139)
    rewrite(base/'entries.bin',out/'entries.bin',entries,134)
    rewrite(base/'retreat.bin',out/'retreat.bin',dashes,134,12)

if __name__=='__main__':
    build(*map(Path,sys.argv[1:]),[r.split('\t')[1] for r in sys.stdin.read().splitlines()[:134]])
