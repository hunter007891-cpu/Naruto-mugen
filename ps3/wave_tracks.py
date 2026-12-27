"""Apply AngleDraw to the supplied wave art. Preserve every combat field."""
import sys
import zlib
from pathlib import Path
from struct import pack_into, unpack_from
from finish_tracks import compact, compact_book, decode, record, write_record
from ride_tracks import Mounted


def rotated_wave(folder, previous):
    art = Mounted(folder)
    angle, = art.get(2770, 'angledraw')
    initial, fade = art.get(2770, 'trans')
    assert (angle['value'], angle['scale']) == ('-25', '3,3')
    assert initial['trans'] == 'add' and compact(initial['trigger1']) == 'time<140'
    assert fade['trans'] == 'addalpha' and compact(fade['trigger1']) == 'time>=140'
    assert compact(fade['alpha']) == '256-(time*1),256'
    anim = art.anim(2770)
    assert anim == 3250 and art.duration(anim) == 183
    table, paths = decode(previous)
    source = zlib.decompress(previous)
    size, = unpack_from('>I',source,4)
    header, atlas = bytearray(source[:-size]), bytearray(source[-size:])
    pos = 8 + len(table)
    replaced = 0
    for move in paths:
        np, ns = unpack_from('>II', header, pos+12)
        pos += 48
        for _ in range(np):
            state, kind, start, duration, x, y, vx, offset, count = unpack_from('>9i',header,pos+12)
            if move == (3000,7) and (state,kind) == (2770,1):
                assert count == len(art.clips[anim]) and duration == art.duration(anim)
                # Compare AIR duration, flags and both collision lists before
                # relocating the replacement art into the original atlas.
                frames = bytearray()
                for i in range(count):
                    frame = bytearray(art.rotated_frame(int(angle['value']),anim,i,3,82,2))
                    assert atlas[offset+24:offset+len(frame)] == frame[24:]
                    offset += len(frame)
                    pixels, = unpack_from('>I',frame)
                    pack_into('>I',frame,0,len(atlas)+pixels)
                    frames.extend(frame)
                atlas.extend(art.data)
                pack_into('>I',header,pos+40,len(atlas))
                atlas.extend(frames)
                replaced += 1
                print('AIR',anim,'frames',count,'ticks',duration,'start',start,'rotation',angle['value'])
            pos += 164
        pos += ns*12
    assert replaced == 1 and pos == len(header)
    pack_into('>I',header,4,len(atlas))
    stream = compact_book(zlib.compress(header+atlas))
    routes, after = decode(stream)
    assert routes == table and paths.keys() == after.keys()
    assert [k for k in paths if paths[k]!=after[k]] == [(3000,7)]
    raw = zlib.decompress(stream)
    used, = unpack_from('>I',raw,4)
    print('atlas',used,'compressed',len(stream),'crc',hex(zlib.crc32(stream)))
    assert used <= 9450000 and len(raw) <= 10*1048576 and len(stream) <= 5*1048576
    return stream


if __name__ == '__main__':
    root, base, out = map(Path,sys.argv[1:])
    with (base/'tech.bin').open('rb') as src:
        result = rotated_wave(root/'chars'/'G6_Zabuza', record(src,82))
    out.mkdir(exist_ok=True,parents=True)
    with (out/'tech3925.bin').open('wb') as f:
        f.write(bytes(139*8))
        write_record(f,82,result)
