"""Fill empty HURT slots from the fighter's declared AIR 5000 and SFF.

The older body exporter picked the largest files in the directory and
the last duplicate SFF key. Preserve every existing frame and pixel.
"""
import gzip
import struct
import sys
from pathlib import Path

from techniques import definition, field, actions, SFF

HEADER = struct.Struct('>20I')
FRAME = struct.Struct('>I8h128h')
HURT = 6


def restore(raw, folder):
    header = list(HEADER.unpack_from(raw))
    counts = header[1:]
    if counts[HURT]:
        return raw
    files, cfg = definition(folder)
    air, sprite = (files[field(cfg, name).strip('"')] for name in ('anim', 'sprite'))
    frames = actions(air, True, first=True)[5000]
    sff = SFF(sprite)
    if hasattr(sff, 'keys'):
        # A later duplicate may be a 1x1 transparent compatibility placeholder.
        # Link references still index the unmodified table.
        sff.index = dict(zip(reversed(sff.keys), reversed(sff.records)))
    assert 0 < len(frames) <= 36
    cut = HEADER.size + FRAME.size * sum(counts[:HURT])
    pixels = HEADER.size + FRAME.size * sum(counts)
    assert pixels <= len(raw)
    added, rgba = bytearray(), bytearray()
    for key, x, y, t, flip, attack, hurt in frames:
        assert 0 < t <= 120 and not attack and 0 < len(hurt) <= 16
        im, ax, ay = sff.sprite(key)
        bounds = im.getbbox()
        if not bounds:
            raise ValueError((folder, key, 'empty hit response'))
        im = im.crop(bounds)
        ax -= bounds[0]
        ay -= bounds[1]
        boxes = [v for l, u, r, b in hurt for v in (min(l,r), min(u,b), max(l,r), max(u,b))]
        off = len(raw) - pixels + len(rgba)
        added.extend(FRAME.pack(off, *im.size, x + (ax-im.width if flip else -ax),
                                y-ay, t, flip, 0, len(hurt), *([0]*64 + boxes + [0]*(64-len(boxes)))))
        rgba.extend(im.tobytes())
        print(folder.name, air.name, sprite.name, *key, t, len(hurt), *im.size, sep='\t')
    assert len(raw)-pixels+len(rgba) <= 20000000
    header[1+HURT] = len(frames)
    result = HEADER.pack(*header) + raw[HEADER.size:cut] + added + raw[cut:] + rgba
    assert raw[HEADER.size:] == result[HEADER.size:cut] + result[cut+len(added):-len(rgba)]
    return result


if __name__ == '__main__':
    root, base, out = map(Path, sys.argv[1:])
    assert out.resolve() != base.resolve()
    print('folder','air','sff','group','index','ticks','boxes','width','height',sep='\t')
    for i, slot in enumerate(sys.stdin.read().splitlines()[:134]):
        body = base / f'p{i}.gz'
        old = gzip.decompress(body.read_bytes())
        new = restore(old, root / 'chars' / slot.split('\t')[1])
        if old != new:
            (out/body.name).write_bytes(gzip.compress(new,6,mtime=0))
