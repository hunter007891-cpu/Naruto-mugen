#!/usr/bin/env bash
set -euo pipefail
cd "$(dirname "$0")/.."
tmp=$(mktemp -d)
trap 'rm -rf -- "$tmp"' EXIT
gcc -O1 -std=c11 -Wall -fsanitize=undefined -fno-sanitize-recover=undefined ps3/test_direct_walk.c ps3/menu.c -lz -o "$tmp/raw"
python3 - "$tmp/raw" "${1:?PC directory}" "${2:?slots}" <<'PY'
from pathlib import Path
import subprocess,sys
exe,root,slots=map(Path,sys.argv[1:])
paths=[]
for row in slots.read_text().splitlines()[:134]:
    name=row.split('\t')[1]
    folder=root/'chars'/name
    defs=sorted(p for p in folder.iterdir() if p.suffix.lower()=='.def')
    paths.append(next((p for p in defs if p.stem.lower()==name.lower()),defs[0]))
assert len(paths)==134
subprocess.run([exe,*paths],check=True)
PY
