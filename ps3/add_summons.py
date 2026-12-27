"""Append isolated controller tracks without resampling or replacing prior moves."""
from pathlib import Path
from struct import unpack_from, pack_into, pack
import sys
import zlib
from bank_ids import record
from patch_banks import write_record, groups
from techniques import compile_book, StringIO
from verify_overlay import decode
from combat_cues import bank, compile_actor


def previous(folder, name, slot):
    for version in ('3910', '393', ''):
        with (folder / (name + version + '.bin')).open('rb') as f:
            raw = record(f, slot)
            if raw:
                return raw
    raise ValueError((name, slot))


def merge_book(before, extra, *, compact=False):
    links, original = decode(before)
    _, moves = decode(extra)
    if len(moves) != 1 or original.keys() & moves.keys():
        raise ValueError('expected one new command')
    raw = zlib.decompress(before)
    n, size = unpack_from('>ii', raw)
    tail = zlib.decompress(extra)
    count, length, routes, leaps = unpack_from('>4i', tail)
    assert (count, routes, leaps) == (1, 0, 0) and n < 24
    if not compact and size + length > 9000000:
        return None
    path = bytearray(tail[16:-length])
    data = bytearray(tail[-length:])
    state, key, cost, parts, sounds = unpack_from('>5i', path)
    assert not any(k == key for _, k in original)
    seen = set()
    for j in range(parts):
        offset = 48 + 164*j
        at, frames = unpack_from('>ii', path, offset+40)
        pack_into('>i', path, offset+40, at+size)
        for _ in range(frames):
            px, w, h, *_, hit, hurt = unpack_from('>10i', data, at)
            if at not in seen:
                assert 0 <= px <= length-w*h*4
                pack_into('>i', data, at, px+size)
                seen.add(at)
            at += 40+16*(hit+hurt)
    for j in range(sounds):
        at = 48 + parts*164 + 12*j + 4
        pack_into('>i', path, at, unpack_from('>i', path, at)[0]+size)
    out = zlib.compress(pack('>ii', n+1, size+length) + raw[8:-size] + path + raw[-size:] + data, 6)
    if compact:
        from linked_routes import compact_book
        out = compact_book(out)
        assert len(zlib.decompress(out)) <= 9450000, len(zlib.decompress(out))
    if len(out) > 5*1024*1024:
        return None
    new_links, combined = decode(out)
    assert links == new_links and combined == {**original, **moves}
    return out


def merge_cues(before, extra, allowed, share=False):
    def split(blob):
        source = zlib.decompress(blob)
        n, = unpack_from('>i', source)
        return [unpack_from('>8i', source, 4+32*j) for j in range(n)], source[4+n*32:]
    rows, raw = split(before)
    new, added = split(extra)
    old = {r[0] for r in rows}
    payload = bytearray(raw)
    copied = {}
    images = {}
    for state, tick, kind, off, length, x, y, flags in new:
        if state in old or state not in allowed:
            continue
        if kind == 0:
            key = off, length
            if key not in copied:
                sample = added[off:off+length*2]
                assert len(sample) == length*2
                pos = raw.find(sample)
                if pos < 0 or pos % 2:
                    pos = len(payload)
                    payload.extend(sample)
                copied[key] = pos
            off = copied[key]
        elif kind == 1:
            # Relocate the seven-word effect descriptors and their pixels.
            start = (len(payload)+3) & ~3
            payload.extend(bytes(start-len(payload)+28*length))
            for k in range(length):
                loc, w, h, dx, dy, age, mode = unpack_from('>7i', added, off+28*k)
                rgba=added[loc:loc+w*h*4]
                assert len(rgba)==w*h*4
                at=images.get(rgba) if share else None
                if at is None:
                    at=len(payload)
                    payload.extend(rgba)
                    if share:images[rgba]=at
                pack_into('>7i', payload, start+28*k, at, w, h, dx, dy, age, mode)
            off = start
        rows.append((state,tick,kind,off,length,x,y,flags))
    assert len(rows)<=2048 and len(payload)<=3640000 and payload.startswith(raw), (len(rows),len(payload))
    return zlib.compress(pack('>i',len(rows))+b''.join(pack('>8i',*r) for r in sorted(rows,key=lambda r:(r[0],r[1],r[2],r[5] if r[2]==0 else 0,r[6] if r[2]==0 else 0)))+payload, 6)


def main(root, base, manifest, targets, out):
    out.mkdir(exist_ok=True, parents=True)
    slots = sys.stdin.read().splitlines()
    known = groups(manifest.read_text().splitlines())
    requested = groups(targets.read_text().splitlines())
    common = bank(root/'data/common.snd')
    titles = bytearray((base/'guide.bin').read_bytes())
    with (out/'tech3913.bin').open('wb') as book, (out/'cues3913.bin').open('wb') as sounds:
        book.write(bytes(139*8))
        sounds.write(bytes(139*8))
        for i, (request,) in requested.items():
            assert 0 <= i < 134 and request[1] == slots[i].split('\t')[1]
            old, = [r for r in known[i] if r[:4]==request[:4] and r[5]=='pendente']
            folder = root/'chars'/request[1]
            prev = previous(base, 'tech', i)
            for side in (160,112,80,56):
                report = StringIO()
                blob = compile_book(folder, report, i, side=side, summons={int(request[2])})
                row, = groups(report.getvalue().splitlines())[i]
                assert row[:4] == request[:4] and row[5].isdigit(), row
                updated = merge_book(prev, blob)
                if updated:
                    break
            else:
                raise ValueError(('book too large', i))
            old[:] = row
            ids = set(map(int,row[6].split(',')))
            events, _, size, missing = compile_actor((i, folder, ids, common), random_states=ids)
            merged = merge_cues(previous(base,'cues',i), events, ids)
            write_record(book, i, updated)
            write_record(sounds, i, merged)
            free = next(j for j in range(24) if not any(titles[(24*i+j)*56:(24*i+j+1)*56]))
            pack_into('>ii48s', titles, (24*i+free)*56, int(row[2]), int(row[3]), row[4].encode('ascii','replace')[:47])
            print(i, row[2], side, len(updated), len(merged), 'missing', missing, row[6], flush=True)
    (out/'guide.bin').write_bytes(titles)
    with (out/'tech3913.tsv').open('w') as f:
        for rows in known.values():
            for row in rows:
                print(*row, sep='\t', file=f)


if __name__=='__main__':
    main(*map(Path,sys.argv[1:]))
