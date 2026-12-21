#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
game=$(realpath "${1:?USRDIR}")
root=$(realpath "${2:?PC folder}")
slots=$(realpath "${3:?slots}")
tmp=$(mktemp -d /workspace/scratch/src399.XXXXXX)
trap 'rm -rf -- "$tmp"' EXIT
gcc -O1 -Wall -Werror -std=c11 "-DROOT=\"$game/\"" ps3/test_sources.c ps3/menu.c -lz -o "$tmp/verify"
PYTHONPATH=ps3 python3 -B - "$root" "$slots" <<'PY' > "$tmp/paths"
from pathlib import Path
import sys
from cancels import definition
root,slots=map(Path,sys.argv[1:])
for row in slots.read_text().splitlines()[:134]:
    folder=root/'chars'/row.split('\t')[1]
    files,_=definition(folder)
    print(files.get(folder.name.lower()+'.def') or sorted(p for p in files.values() if p.suffix.lower()=='.def')[0])
PY
"$tmp/verify" < "$tmp/paths"
# Repointing the same DEF at a different ACT must invalidate the match.
src=$(sed -n '4p' "$tmp/paths")
cp -al "$(dirname "$src")" "$tmp/changed"
unlink "$tmp/changed/1.act"
printf '%0768d' 0 > "$tmp/changed/1.act"
echo "$tmp/changed/${src##*/}" | "$tmp/verify" modified
