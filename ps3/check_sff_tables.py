"""Check the sprite source and links of every base DEF without altering the game."""
from collections import Counter
from hashlib import sha256
from pathlib import Path
import sys
import subprocess
import zlib
from assets import SFF
from cancels import definition, field


def inspect(root, slots, reader):
    folders=[line.split('\t')[1] for line in slots.read_text().splitlines()
             if line.startswith('C\t') and line.split('\t')[1]!='randomselect']
    assert len(folders)==len(set(folders))==134
    print('slot','folder','file','sha256','version','unique','duplicates','links','max_depth',
          'duplicate_groups_different_rgba_or_axis','native_duplicate_groups_checked',sep='\t')
    for i,name in enumerate(folders):
        folder=root/'chars'/name
        files,d=definition(folder)
        src=files[field(d,'sprite').strip('"')]
        assert src.resolve().parent==folder.resolve()
        f=SFF(src)
        signature=sha256(f.b).hexdigest()
        if f.b[15]==1:
            print(i,name,src.name,signature,1,len(f.legacy),'-','-','-','-','-',sep='\t')
            continue
        depth=links=diff=0
        seen={}
        counts=Counter(f.keys)
        for j,(key,record) in enumerate(zip(f.keys,f.records)):
            k=j
            visited=set()
            while not f.records[k][8]:
                assert k not in visited,(name,k)
                visited.add(k)
                k=f.records[k][4]
                assert k<len(f.records),(name,j,k)
            links+=bool(visited)
            depth=max(depth,len(visited))
            rec=f.records[k]
            off=(f.shared if rec[10]&1 else f.data)+rec[7]
            assert off+rec[8]<=len(f.b),(name,key)
            if counts[key]>1:
                # Inspect each duplicate by table index, keeping links numeric.
                f.index[key]=record
                image,x,y=f.sprite(key)
                image.paste((0,0,0,0),mask=image.getchannel('A').point(lambda a: 0 if a else 255))
                seen.setdefault(key,set()).add((x,y,image.size,sha256(image.tobytes()).digest()))
        assert all(f.index[key]==rec for key,rec in zip(f.keys,f.records) if counts[key]==1)
        if seen:
            output=subprocess.check_output([reader,src,'--duplicates'],text=True)
            checked=set()
            for row in output.splitlines():
                g,n,w,h,x,y,digest,_=row.split()
                key=int(g),int(n)
                assert key in seen and key not in checked
                image,ax,ay=f.sprite(key)
                assert (ax,ay,*image.size)==tuple(map(int,(x,y,w,h))), (name,key)
                image.paste((0,0,0,0),mask=image.getchannel('A').point(lambda a: 0 if a else 255))
                assert zlib.crc32(image.tobytes())==int(digest,16),(name,key)
                checked.add(key)
            assert checked==set(seen), name
        diff=sum(len(variants)>1 for variants in seen.values())
        print(i,name,src.name,signature,2,len(counts),len(f.keys)-len(counts),links,depth,diff,len(seen),sep='\t')


if __name__=='__main__':
    inspect(*map(Path,sys.argv[1:]))
