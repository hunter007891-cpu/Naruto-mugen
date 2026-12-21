#!/usr/bin/env bash
# Validate the sparse patch over a read-only base without modifying either.
set -euo pipefail
cd "$(dirname "$0")/.."
base=$(realpath "${1:?base USRDIR}")
changes=$(realpath "${2:?changes393}")
tmp=$(mktemp -d)
mkdir "$tmp/game"
for f in "$base"/*; do
    case "${f##*/}" in guide.bin|cancel.bin|tech393.bin|cues393.bin) continue;; esac
    ln -s "$f" "$tmp/game/"
done
for f in guide.bin cancel.bin tech393.bin cues393.bin;do
    test -s "$changes/$f"
    ln -s "$changes/$f" "$tmp/game/$f"
done
python3 -B - "$changes" "${3:?baseline cues39.tsv}" <<'PY'
import sys
from pathlib import Path
from collections import Counter
changes=Path(sys.argv[1])
current=Counter((changes/'cues393.tsv').read_text().splitlines())
ids={row.split('\t')[0] for row in current}
old=Counter(row for row in Path(sys.argv[2]).read_text().splitlines() if row.split('\t')[0] in ids)
assert ids and not old-current, list((old-current).items())[:5]
print(len(ids),'profiles,',sum((current-old).values()),'additional cues',file=sys.stderr)
PY
gcc -std=c11 -O1 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined -DROOT='"./"' ps3/test_patch.c ps3/menu.c -lz -o "$tmp/check"
PYTHONPATH=ps3 python3 -B -c 'from check_roster import actor,sys
for i in [100,*range(134)]: sys.stdout.buffer.write(actor(i))' "$tmp/game" > "$tmp/frames"
(cd "$tmp/game" && "$tmp/check" "$changes/gains393.tsv" < "$tmp/frames")
