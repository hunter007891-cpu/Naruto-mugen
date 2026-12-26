"""Restore authored moves whose first damaging AIR is in the landing state."""
from pathlib import Path
from struct import unpack_from, pack_into, pack
import sys
import zlib
from add_summons import merge_book, merge_cues
from audit_pending import readstates
from bank_ids import record
from patch_banks import write_record, groups
from techniques import compile_book, StringIO, transitions, controls
from verify_overlay import decode
from combat_cues import bank, compile_actor

# Reviewed roots in the PC manifest. Keys and labels come from the original import.
ROOTS = {22:[3200],38:[3200],46:[1400,220],51:[410],60:[3000],
         61:[1000],68:[1500],99:[1100],112:[3100]}


def previous(base, name, i):
    for version in ('3913','3910','393',''):
        with (base/(name+version+'.bin')).open('rb') as stream:
            blob = record(stream,i)
            if blob:
                return blob
    raise ValueError((name,i))


def continue_chain(base, i, blob, states, state, landing):
    raw = zlib.decompress(blob)
    n, = unpack_from('>I', raw, 8)
    routes = [unpack_from('>3H3B',raw,12+9*j) for j in range(n)]
    assert any(t == state for _,t,*_ in routes)
    existing = {s for s,k in decode(blob)[1] if k>=12}
    existing.update(unpack_from('>13i',(base/f'm{i}.bin').read_bytes(),252))
    add = [r for r in transitions(states,[landing]) if r[0]==landing and r[1] in existing and r not in routes]
    print('continuations', i, add)
    assert add
    offset = 12+9*n
    result = zlib.compress(raw[:8]+pack('>I',n+len(add))+raw[12:offset]+
                           b''.join(pack('>3H3B',*r) for r in add)+raw[offset:])
    assert decode(blob)[1] == decode(result)[1]
    return result


def main(root,base,manifest,out):
    out.mkdir(exist_ok=True, parents=True)
    slots = sys.stdin.read().splitlines()
    known = groups(manifest.read_text().splitlines())
    common = bank(root/'data/common.snd')
    titles = bytearray((base/'guide.bin').read_bytes())
    with (out/'tech3916.bin').open('wb') as book, (out/'cues3916.bin').open('wb') as sounds:
        book.write(bytes(139*8))
        sounds.write(bytes(139*8))
        for i, roots in ROOTS.items():
            folder = root/'chars'/slots[i].split('\t')[1]
            states = readstates(folder)
            prev = previous(base,'tech',i)
            ids = set()
            for state in roots:
                old, = [r for r in known[i] if int(r[2])==state and r[5]=='pendente']
                key = int(old[3])
                for side in (160,112,80,64,56,40):
                    if i==46 and side>64: continue  # share remaining atlas between both routes
                    report = StringIO()
                    blob = compile_book(folder, report, i, side=side, isolated=(state,key), capture_set={state})
                    row, = groups(report.getvalue().splitlines())[i]
                    assert row[:5] == old[:5] and row[5].isdigit(), (row,old)
                    updated = merge_book(prev,blob)
                    if updated:
                        break
                else:
                    raise ValueError(('book too large', i))
                old[:] = row
                ids.update(map(int,row[6].split(',')))
                landing = int(row[6].split(',')[1])
                assert any(c.get('type')=='changestate' and c.get('value')==str(landing)
                           for c in controls(states[str(state)]))
                if key>=12:
                    updated = continue_chain(base,i,updated,states,state,landing)
                else:
                    free = next(j for j in range(24) if not any(titles[(24*i+j)*56:(24*i+j+1)*56]))
                    pack_into('>ii48s',titles,(24*i+free)*56,state,key,row[4].encode('ascii','replace')[:47])
                prev = updated
                print(i, state, key, side, len(prev), row[6], flush=True)
            events, _, size, missing = compile_actor((i, folder, ids, common), texture_scale=.4 if i==99 else .65, random_states=ids)
            merged = merge_cues(previous(base,'cues',i),events,ids)
            print('cues',i,len(merged),'missing',missing)
            write_record(book,i,prev)
            write_record(sounds,i,merged)
    (out/'guide.bin').write_bytes(titles)
    with (out/'tech3916.tsv').open('w') as f:
        for rows in known.values():
            for row in rows:
                print(*row,sep='\t',file=f)


if __name__=='__main__':
    main(*map(Path,sys.argv[1:]))
