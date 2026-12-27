"""Re-export each base motion and compare all installed frames, including transparent pixels."""
import gzip
import zlib
from movement import build
from bank_ids import record
import sys
from pathlib import Path
from struct import unpack_from

from appearance import COSTUMES
from combat_assets import fighter


def check(root, game, slots):
    total = poses = 0
    for name in ('G6_Jiraiya', 'G6_Jiraiya_Sennin', 'G6_Zabuza', 'G6_Obito_Rikudou'):
        folder = root / 'chars' / name
        index = slots.index(name)
        costume = COSTUMES.get(name)
        _, source = fighter(folder, folder, costume=costume)
        installed = gzip.decompress((game / f'p{index}.gz').read_bytes())
        # Fixed costumes can override only the common world scale word.
        scale = costume[0] if costume else unpack_from('>I', source)[0]
        assert unpack_from('>I', installed)[0] == scale, name
        assert installed[4:] == source[4:], name
        frames = sum(unpack_from('>19I', source, 4))
        print(index, name, frames, 'frames, axes, boxes, times and RGBA match')
        total += frames
        with (game / 'poses.bin').open('rb') as f:
            actual = zlib.decompress(record(f, index))
        assert actual == zlib.decompress(build(folder, index, False, costume)), name
        poses += sum(actual[:32:2])
    print(poses, 'movement and charge frames verified')
    print(total, 'body frames verified')


if __name__ == '__main__':
    check(Path(sys.argv[1]), Path(sys.argv[2]), [s.split('\t')[1].strip() for s in sys.stdin])
