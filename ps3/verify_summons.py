"""Compare installed 01.13 tracks, audio references and the full input matrix."""
from collections import Counter
from csv import DictReader
from pathlib import Path
from struct import iter_unpack, unpack_from
import sys
import zlib

from add_summons import previous
from bank_ids import record
from verify_overlay import decode


def cues(raw):
    data = zlib.decompress(raw)
    count, = unpack_from('>i', data)
    cut = 4+count*32
    return Counter(iter_unpack('>8i', data[4:cut])), data[cut:]


def verify(root, results):
    with results.open() as src:
        runs = list(DictReader(src, delimiter='\t'))
    targets = Path(__file__).with_name('summons.tsv').read_text().splitlines()
    matrix = {(i, d, g) for i in range(134) for d in (-1, 1) for g in (200, 400, 600)}
    assert len(runs) == len(matrix)*len(targets)
    print('profile\tstate\tkey\tkeptMoves\tkeptCues\taddedCues\tentered\tcontact\tmaxLive\tspawnTick')
    with (root/'tech3913.bin').open('rb') as tech, (root/'cues3913.bin').open('rb') as audio:
        for row in targets:
            slot, _, state, key, *_ = row.split('\t')
            i = int(slot)
            links, old = decode(previous(root,'tech',i))
            updated, current = decode(record(tech,i))
            assert links == updated and old.items() <= current.items()
            assert current.keys()-old.keys() == {(int(state),int(key))}
            events, data = cues(previous(root,'cues',i))
            added, new = cues(record(audio,i))
            assert not events-added and new.startswith(data)
            trials = [r for r in runs if r['actor']==slot and r['state']==state]
            assert len(trials) == len(matrix)
            assert {(int(r['target']),int(r['dir']),int(r['gap'])) for r in trials} == matrix
            assert all(int(r['entered']) and int(r['end']) and int(r['peakLive']) for r in trials)
            at, = {int(r['firstSpawn']) for r in trials}
            print(slot, state, key, len(old), sum(events.values()), sum((added-events).values()),
                  len(trials), sum(int(r['damage'])>0 for r in trials),
                  max(int(r['peakLive']) for r in trials), at, sep='\t')


if __name__ == '__main__':
    verify(*map(Path, sys.argv[1:]))
