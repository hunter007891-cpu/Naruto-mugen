"""Generate sparse cumulative books for the 0.39 base. No writes to the game."""
import struct
import sys
from collections import defaultdict
from multiprocessing import Pool
from pathlib import Path
import combat_cues
from techniques import one, FORMS

# Regression exclusions against Madara, both facings. No substitute
# attack for missing Helper MoveHit or an uncompiled MoveContact branch.
DEFERRED={8:(1300,),19:(1200,),55:(1215,1100)}

def write_record(stream, index, data):
    assert 0 < len(data) <= 5*1024*1024
    start = stream.tell()
    stream.seek(index*8)
    stream.write(struct.pack('>II',start,len(data)))
    stream.seek(start)
    stream.write(data)

def groups(rows):
    out=defaultdict(list)
    for line in rows:
        row=line.rstrip('\n').split('\t')
        out[int(row[0])].append(row)
    return out

def accepted(rows):
    return {tuple(r[:4]) for r in rows if r[5].isdigit()}

if __name__=='__main__':
    root,base,baseline,out=map(Path,sys.argv[1:5])
    out.mkdir(parents=True,exist_ok=True)
    slots=sys.stdin.read().splitlines()
    old=groups(baseline.read_text().splitlines())
    ids=[i for i,rows in old.items() if any(r[5]=='pendente' for r in rows)]
    def args(i):
        k=i if i<134 else FORMS[i-134][0]
        motion=struct.unpack_from('>13i',(base/f'm{k}.bin').read_bytes(),252)
        return i,root/'chars'/slots[k].split('\t')[1],motion
    common=combat_cues.bank(root/'data/common.snd')
    changed={}
    with Pool(3) as pool, (out/'tech393.bin').open('wb') as book, (out/'cues393.bin').open('wb') as cues, (out/'gains393.tsv').open('w') as gains, (out/'cues393.tsv').open('w') as events:
        book.write(bytes(139*8))
        cues.write(bytes(139*8))
        if len(sys.argv)>5: # optional developer cache generated from identical inputs
            cache=Path(sys.argv[5])
            cached=groups((cache/'new.tsv').read_text().splitlines())
            candidates=(((cache/f'{i}.bank').read_bytes(),cached[i]) for i in ids)
        else:
            candidates=((data,groups(rows.splitlines())[i]) for i,(data,rows) in zip(ids,pool.imap(one,((*args(i),*DEFERRED.get(i,())) for i in ids))))
        for i,(data,rows) in zip(ids,candidates):
            assert rows and all(int(r[0])==i for r in rows)
            before,after=accepted(old[i]),accepted(rows)
            if not before < after:continue
            extra=[r for r in rows if tuple(r[:4]) in after-before]
            _,folder,motion=args(i)
            states={n for n in motion if n>0}
            for r in rows:
                if r[5].isdigit():states.update(map(int,r[6].split(',')))
            blob,sounds,size,missing=combat_cues.compile_actor((i,folder,states,common))
            write_record(book,i,data)
            write_record(cues,i,blob)
            for row in sounds:print(i,*row,sep='\t',file=events)
            changed[i]=rows
            for row in extra:print(*row,sep='\t',file=gains)
            print(i,len(extra),len(data),len(sounds),missing,flush=True)
    with (out/'tech393.tsv').open('w') as f:
        for i,rows in old.items():
            for row in changed.get(i,rows):print(*row,sep='\t',file=f)
