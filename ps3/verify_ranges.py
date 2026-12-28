"""Check input, timing, symmetry and positive evidence at sampled distances."""
import csv
import sys
from collections import Counter, defaultdict
from pathlib import Path


def read(path, response=False):
    by_route = defaultdict(dict)
    with path.open() as source:
        for row in csv.DictReader(source, delimiter='\t'):
            kind = row.pop('effect', None)
            r = {k: int(v) for k, v in row.items()}
            route = (r['slot'], r['key'], r['state'])
            probe = (r['side'], r['gap'])
            assert r['entered'] == r['state'] and r['state'] > 0, (route, probe)
            assert probe not in by_route[route], (route, probe)
            if response:
                assert kind in ('counter', 'heal', 'mist', 'status')
                r['effect'] = kind
            else:
                assert 0 < r['end'] <= 1500 and r['damage'] >= 0
                assert bool(r['first']) == bool(r['damage'])
                assert not r['detached'] or r['first'] > r['end']
            by_route[route][probe] = r
    distances = range(80, 1041, 40 if response else 80)
    for key, trial in by_route.items():
        assert len(trial) == 2 * len(distances)
        for gap in distances:
            field = 'value' if response else 'damage'
            assert bool(trial[-1, gap][field]) == bool(trial[1, gap][field]), (key, gap)
    return by_route


def positive(table, field):
    return {key for key, probes in table.items() if any(p[field] > 0 for p in probes.values())}


def verify(directory):
    before = read(directory/'before.tsv')
    after = read(directory/'after-range.tsv')
    responses = read(directory/'response.tsv', True)
    assert len(after) == 786 and before.keys() == after.keys()
    assert {k[0] for k in after} == set(range(134))
    assert responses.keys() <= after.keys()
    base = positive(before, 'damage')
    landed = positive(after, 'damage')
    assert not base - landed, base - landed
    fixed = {(1, 18000), (22, 1700), (37, 3100), (53, 1200), (54, 1200),
             (112, 1400), (127, 3490), (127, 3495), (128, 3495), (128, 3497), (133, 3491)}
    assert {(i, n) for i, _, n in landed - base} == fixed
    for key in sorted(landed - base):
        hits = [p for p in after[key].values() if p['damage'] and p['side'] == 1]
        print(*key, 'first', min(p['first'] for p in hits), 'gaps', *(p['gap'] for p in hits))
    effects = positive(responses, 'value') - landed
    counts = Counter(responses[k][1, 80]['effect'] for k in effects)
    print('trials', sum(map(len, after.values())), 'response trials', sum(map(len, responses.values())))
    print('damaging', len(base), '->', len(landed), 'late', len(positive(after, 'detached')))
    print('additional effects', len(effects), dict(sorted(counts.items())))
    assert counts == {'counter': 21, 'heal': 15, 'mist': 1, 'status': 23}
    missing = after.keys() - landed - effects
    # Narrower probe for the nine routes without evidence on a standing target.
    movement = defaultdict(dict)
    with (directory/'moving.tsv').open() as source:
        for row in csv.DictReader(source, delimiter='\t'):
            r = {k: int(v) for k, v in row.items()}
            key = (r['slot'], r['key'], r['state'])
            assert r['entered'] == r['state'] and 0 < r['end'] <= 1500
            assert r['damage'] >= 0 and bool(r['first']) == bool(r['damage'])
            probe = (r['pattern'], r['gap'], r['side'])
            assert probe not in movement[key]
            movement[key][probe] = r
    assert movement.keys() == missing
    for key, rows in movement.items():
        assert len(rows) == 624
        for pattern in range(12):
            for gap in range(40, 1041, 40):
                assert rows[pattern, gap, 1]['damage'] == rows[pattern, gap, -1]['damage']
    extra = positive(movement, 'damage')
    assert {k[0] for k in extra} == {36, 64, 70, 103}
    print('movement trials', sum(map(len, movement.values())), 'also hit', sorted(extra))
    missing -= extra
    print('unconfirmed', len(missing))
    for key in sorted(missing):
        print(*key, responses[key][1, 80]['effect'] if key in responses else 'no damage')


if __name__ == '__main__':
    verify(Path(sys.argv[1]))
