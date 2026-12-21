"""Compare test outputs from both revisions, keyed by roster slot and facing."""
import csv
from pathlib import Path
import sys


def rows(path):
    with path.open(encoding="utf-8", newline="") as f:
        yield from csv.reader(f, delimiter="\t")


def audit(root, tag):
    slots = list(rows(root / ("cache" + tag + ".tsv")))
    retreat = list(rows(root / ("retreat" + tag + ".tsv")))
    assert len(slots) == len(retreat) == 134
    exact, supported = set(), set()
    for i, ((slot, hit, filename), (idx, folder, status, *_)) in enumerate(zip(slots, retreat)):
        assert int(slot) == int(idx) == i and Path(filename).parent.name == folder
        assert int(hit) in (-1, i), (folder, hit)
        if int(hit) == i:
            exact.add(i)
        if status == 'ok':
            supported.add(i)
    back = list(rows(root / ("back" + tag + ".tsv")))[1:]
    samples = {tuple(map(int, r[:3])): r[3:] for r in back}
    assert len(samples) == len(back)
    assert set(samples) == {(i, air, d) for i in supported for air in (0,1) for d in (-1,1)}
    return exact, supported, samples, retreat


def compare(root):
    prev, old, baseline, names = audit(root, '398')
    current, new, actual, updated = audit(root, '399')
    assert prev <= current == set(range(134))
    assert old <= new
    assert all(actual[key] == values for key,values in baseline.items())
    for group in ('inputs','projectiles'):
        assert (root / (group+'398.tsv')).read_bytes() == (root / (group+'399.tsv')).read_bytes()
    print("slot","folder","cache398","cache399","back398","back399","state_or_reason",sep="\t")
    for i in range(134):
        assert names[i][1] == updated[i][1]
        print(i,names[i][1],int(i in prev),int(i in current),int(i in old),int(i in new),updated[i][3],sep="\t")
    print(f'cache {len(prev)} -> {len(current)}, BB {len(old)} -> {len(new)}, '
          f'{len(baseline)} stable trials, {len(actual)-len(baseline)} new',file=sys.stderr)


if __name__ == "__main__":
    compare(Path(sys.argv[1]))
