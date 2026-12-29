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
    fixed = {(44, 1400), (55, 1800), (73, 1100), (80, 1200), (93, 3200)}
    for route in before.keys() - (landed - base):
        assert before[route] == after[route], route
    assert responses == read(directory/'response-before.tsv', True)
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
    # Repeat the same nine moving-target fixtures as in the previous release.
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
    assert movement.keys() == missing | (landed - base)
    with (directory/'moving-before.tsv').open() as source:
        for row in csv.DictReader(source, delimiter='\t'):
            r = {k: int(v) for k, v in row.items()}
            key = (r['slot'], r['key'], r['state'])
            if key in missing:
                assert movement[key][r['pattern'], r['gap'], r['side']] == r
            else:
                assert r['damage'] == 0
    for key, rows in movement.items():
        assert len(rows) == 624
        for pattern in range(12):
            for gap in range(40, 1041, 40):
                assert rows[pattern, gap, 1]['damage'] == rows[pattern, gap, -1]['damage']
    assert positive(movement, 'damage') == movement.keys()
    extra = positive(movement, 'damage') - landed
    assert {k[0] for k in extra} == {36, 64, 70, 103}
    print('movement trials', sum(map(len, movement.values())), 'also hit', sorted(extra))
    missing -= extra
    print('unconfirmed', len(missing))
    assert not missing
    check_links(directory/'links.tsv', fixed, True)
    for slot in (11, 23, 48, 82, 130):
        check_links(directory/'rivals'/f'{slot}.tsv', fixed, False)


def check_links(path, fixed, primary):
    attempts = {}
    with path.open() as source:
        for row in csv.DictReader(source, delimiter='\t'):
            r = {k: int(v) for k, v in row.items()}
            key = (r['slot'], r['state'])
            assert key in fixed and r['entered'] == key[1] and 0 < r['end'] <= 1500
            probe = (key, r['guard'], r['gap'], r['side'])
            assert probe not in attempts
            attempts[probe] = r
    assert len(attempts) == 520
    for key in sorted(fixed):
        slot = key[0]
        events = Counter()
        branches = 0
        for gap in range(40, 1041, 40):
            for guard in (0, 1):
                x, y = (attempts[key, guard, gap, side] for side in (-1, 1))
                assert all(x[col] == y[col] for col in x if col != 'side'), (key, gap, guard)
                if not guard:
                    branches |= x['branches']
                    events['hits' if x['damage'] else 'misses'] += 2
                if slot in (55, 93):
                    follow = bool(x['open']) and not guard
                    assert x['entry_cost'] == 1000
                    assert x['cost'] == (3000 if follow else 1000)
                    assert bool(x['next']) == follow == bool(x['damage'])
                    if follow:
                        assert x['open'] < x['next'] < x['first']
                    if guard and x['open']:
                        events['blocked'] += 2
        assert events['hits'] > 0
        if slot in (55, 93):
            assert events['blocked'] > 0
        if slot == 44:
            assert branches == 1  # 4310
        if slot == 80 and primary:
            assert branches == 126  # 4301..4303 and 1961..1963
        print(path.name, *key, dict(events), 'branch mask', branches)


if __name__ == '__main__':
    verify(Path(sys.argv[1]))
