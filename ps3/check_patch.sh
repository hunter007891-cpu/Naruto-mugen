#!/usr/bin/env bash
# Validate the sparse patch over a read-only base without modifying either.
set -euo pipefail
cd "$(dirname "$0")/.."
base=$(realpath "${1:?base USRDIR}")
changes=$(realpath "${2:?changes397}")
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
mkdir "$tmp/game"
for f in "$base"/*; do
    case "${f##*/}" in guide.bin|cancel.bin|tech393.bin|cues393.bin) continue;; esac
    ln -s "$f" "$tmp/game/"
done
for f in guide.bin cancel.bin tech393.bin cues393.bin;do
    test -s "$changes/$f"
    ln -s "$changes/$f" "$tmp/game/$f"
done
if [[ ! -e $tmp/game/retreat.bin ]]; then
    ln -s "$(realpath "${RETREAT_BIN:-/workspace/scratch/changes398/retreat.bin}")" "$tmp/game/retreat.bin"
fi
python3 -B - "$changes" "${3:?baseline cues39.tsv}" "${4:-}" <<'PY'
import sys
from pathlib import Path
from collections import Counter
changes=Path(sys.argv[1])
current=Counter((changes/'cues397.tsv').read_text().splitlines())
ids={row.split('\t')[0] for row in current}
old=Counter(row for row in Path(sys.argv[2]).read_text().splitlines() if row.split('\t')[0] in ids)
assert ids and not old-current, list((old-current).items())[:5]
if sys.argv[3]:
    prev=Counter(Path(sys.argv[3]).read_text().splitlines())
    prev_ids={r.split('\t')[0] for r in prev}
    assert prev_ids <= ids, 'missing previous profile'
    prev.update({r:n for r,n in old.items() if r.split('\t')[0] not in prev_ids})
    assert not prev-current, list((prev-current).items())[:5]
    print(sum((current-prev).values()),'additional cues since previous patch',file=sys.stderr)
print(len(ids),'profiles,',sum((current-old).values()),'additional cues',file=sys.stderr)
PY
gcc -std=c11 -O1 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined -DROOT='"./"' ps3/test_branches.c ps3/menu.c -lz -o "$tmp/check"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in [100,*range(134)]: sys.stdout.buffer.write(actor(i))' "$tmp/game" > "$tmp/frames"
(cd "$tmp/game" && "$tmp/check" "$changes/gains397.tsv" < "$tmp/frames")
if [[ -n ${5:-} ]]; then
    previous=$(realpath "$5")
    gcc -std=c11 -O1 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined -DROOT='"./"' ps3/test_patch.c ps3/menu.c -lz -o "$tmp/check_old"
    (cd "$tmp/game" && "$tmp/check_old" "$previous" < "$tmp/frames") > "$tmp/previous397.tsv"
    if [[ -n ${6:-} ]]; then cmp "$tmp/previous397.tsv" "$6"; fi
fi
