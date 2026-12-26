"""Compile reviewed helper moves from DEF/CNS without changing prior tracks."""
from pathlib import Path
import sys
from struct import pack_into,unpack_from
import zlib

from add_landings import previous
from add_summons import merge_book,merge_cues
from bank_ids import record
from combat_cues import bank,compile_actor
from patch_banks import groups,write_record
from techniques import compile_book,StringIO,FORMS

# Profile 136 is a form bank, not a character in the selection grid.
MOVES={23:[3000],42:[3200],63:[1800],64:[1300],65:[238],81:[230,420,430,320],
       114:[1100],117:[1300],122:[3494],136:[13002]}


def current(base, name, i):
    with (base/(name+'3916.bin')).open('rb') as f:
        return record(f,i) or previous(base,name,i)


def append(prev,folder,i,old):
    state,key=map(int,old[2:4])
    if key>=12:
        raw=zlib.decompress(prev)
        nr,=unpack_from('>I',raw,8)
        assert any(unpack_from('>H',raw,14+j*9)[0]==state for j in range(nr))
    for side in (160,112,80,64,56,48,40,32):
        report=StringIO()
        blob=compile_book(folder,report,i,side=side,is_giant=i==122,
                          linked=(state,key),capture_set={state})
        row,=groups(report.getvalue().splitlines())[i]
        if row[:5]!=old[:5] or not row[5].isdigit():
            raise ValueError((old,row))
        result=merge_book(prev,blob)
        if result:
            print(i,state,side,len(result),row[6],flush=True)
            old[:]=row
            return result
    raise ValueError(('no space',i,state))


def main(root,base,manifest,out):
    out.mkdir(exist_ok=True,parents=True)
    slots=sys.stdin.read().splitlines()
    known=groups(manifest.read_text().splitlines())
    common=bank(root/'data/common.snd')
    titles=bytearray((base/'guide.bin').read_bytes())
    with (out/'tech3917.bin').open('wb') as book,(out/'cues3917.bin').open('wb') as sounds:
        book.write(bytes(139*8))
        sounds.write(bytes(139*8))
        for i,roots in MOVES.items():
            folder=root/'chars'/slots[i if i<134 else FORMS[i-134][0]].split('\t')[1]
            prev=current(base,'tech',i)
            ids=set()
            for state in roots:
                old,=[r for r in known[i] if int(r[2])==state and r[5]=='pendente']
                assert old[1]==folder.name
                prev=append(prev,folder,i,old)
                ids.update(map(int,old[6].split(',')))
                if int(old[3])<12:
                    free=next(j for j in range(24) if not any(titles[(24*i+j)*56:(24*i+j+1)*56]))
                    pack_into('>ii48s',titles,(24*i+free)*56,state,int(old[3]),old[4].encode('ascii','replace')[:47])
            events,_,_,missing=compile_actor((i,folder,ids,common),random_states=ids)
            merged=merge_cues(current(base,'cues',i),events,ids)
            print('cues',i,len(merged),'missing',missing,flush=True)
            write_record(book,i,prev)
            write_record(sounds,i,merged)
    (out/'guide.bin').write_bytes(titles)
    with (out/'tech3917.tsv').open('w') as f:
        for rows in known.values():
            for row in rows:
                print(*row,sep='\t',file=f)


if __name__=='__main__':
    main(*map(Path,sys.argv[1:]))
