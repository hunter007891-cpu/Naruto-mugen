"""Build cumulative 0.39.7 or sparse 0.39.10 records from a read-only base."""
import struct, sys
from collections import Counter
from pathlib import Path
from multiprocessing import Pool
from patch_banks import groups,accepted,write_record,one,combat_cues

def record(path,index):
    with path.open('rb') as f:
        f.seek(index*8)
        at,size=struct.unpack('>II',f.read(8))
        if not size:return
        f.seek(at)
        data=f.read(size)
        assert len(data)==size
        return data

def main():
    sparse=sys.argv[1]=='--sparse'
    root,base,old,out,manifest,extra=map(Path,sys.argv[2 if sparse else 1:])
    source,target=('397','3910') if sparse else ('396','397')
    out.mkdir(parents=True,exist_ok=True)
    slots=sys.stdin.read().splitlines()
    before=groups((old/f'tech{source}.tsv').read_text().splitlines())
    events=groups((old/f'cues{source}.tsv').read_text().splitlines())
    verified=groups(manifest.read_text().splitlines())
    chosen=groups(extra.read_text().splitlines())
    def task(i):
        assert 0<=i<134
        motion=struct.unpack_from('>13i',(base/f'm{i}.bin').read_bytes(),252)
        ids={int(r[2]) for r in chosen[i]}
        return i,root/'chars'/slots[i].split('\t')[1],motion,(),ids|{int(r[2]) for r in verified[i]},ids
    common=combat_cues.bank(root/'data/common.snd')
    tasks=list(map(task,sorted(chosen)))
    changed={}
    with Pool(3) as pool:
        for (i,folder,motion,*_),(data,text) in zip(tasks,pool.imap(one,tasks)):
            rows=groups(text.splitlines())[i]
            prev=accepted(before[i]);new=accepted(rows)
            if not prev<=new:raise ValueError((i,prev-new))
            added=[r for r in rows if tuple(r[:4]) in new-prev]
            if sparse and {tuple(r[:4]) for r in chosen[i]}!=new-prev:
                raise ValueError(f'unexpected command changes in slot {i}')
            if not added:continue
            states={n for n in motion if n>0}
            for r in rows:
                if r[5].isdigit():states.update(map(int,r[6].split(',')))
            # Preserve every prior event, including multiplicity. If a new
            # sample crowds out an impact sprite, reduce the texture only.
            old_events=Counter(tuple(r[1:]) for r in events[i])
            for scale in (.65,.62,.59,.56,.53,.50):
                blob,sounds,size,missing=combat_cues.compile_actor((i,folder,states,common),scale)
                if not old_events-Counter(tuple(map(str,row)) for row in sounds):break
            else:raise ValueError(f'cannot preserve the previous events for {i}')
            changed[i]=data,blob,added
            before[i]=rows
            events[i]=[[str(i),*map(str,row)] for row in sounds]
            print(i,len(added),len(data),len(sounds),missing,scale,flush=True)
    if sparse and set(chosen)!=set(changed):raise ValueError('no gain for requested profile')
    suffix=target if sparse else '393'
    for k,name in enumerate([f'tech{suffix}.bin',f'cues{suffix}.bin']):
        with (out/name).open('wb') as book:
            book.write(bytes(139*8))
            for i in (sorted(changed) if sparse else range(139)):
                data=changed[i][k] if i in changed else record(old/name,i)
                if data:write_record(book,i,data)
    for name,rows in [('tech',before),('cues',events),('gains',{i:t[2] for i,t in changed.items()})]:
        with (out/(name+target+'.tsv')).open('w') as f:
            for i in sorted(rows):
                for row in rows[i]:print(*row,sep='\t',file=f)
if __name__=='__main__':main()
