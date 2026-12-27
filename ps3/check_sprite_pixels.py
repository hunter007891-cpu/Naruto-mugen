"""Audit every named SFF2 sprite, including links, axes and large effects."""
from pathlib import Path
import subprocess
import sys
import zlib

from assets import SFF


def verify(reader, file):
    sff = SFF(file)
    rows = subprocess.check_output([reader, file], text=True).splitlines()
    seen = set()
    large = 0
    for row in rows:
        group, number, width, height, x, y, digest, indexed = row.split()
        key = int(group), int(number)
        image, ax, ay = sff.sprite(key)
        assert (image.width, image.height, ax, ay) == tuple(map(int, (width, height, x, y))), key
        image.paste((0, 0, 0, 0), mask=image.getchannel("A").point(lambda a: 0 if a else 255))
        assert zlib.crc32(image.tobytes()) == int(digest, 16), (file, key)
        assert key not in seen
        seen.add(key)
        large += int(indexed)
    assert seen == set(sff.index)
    print(file.parent.name, len(seen), 'named sprites,', large, 'large,',
          len(sff.records) - len(seen), 'duplicate keys, axes and RGBA OK', flush=True)


if __name__ == '__main__':
    for path in sys.argv[2:]:
        verify(sys.argv[1], Path(path))
