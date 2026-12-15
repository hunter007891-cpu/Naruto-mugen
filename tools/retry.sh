#!/usr/bin/env bash
set -eu
scripts=$(cd "$(dirname "$0")" && pwd)
project=$(realpath "$1")
cd /workspace/scratch
export JAVA_HOME=$PWD/jdk25 HOME=$PWD
export PATH="$JAVA_HOME/bin:$PATH" JAVA_TOOL_OPTIONS="-Duser.home=$PWD"
ghidra_12.2_PUBLIC/support/analyzeHeadless "$project" Mugen -process -noanalysis -readOnly -scriptPath "$scripts" -postScript ExportPseudo.java "$project/retry.c" 004c0cc0 >"$project/retry.log" 2>&1
grep 'Exported=1 failed=0' "$project/retry.log"
python3 - "$project" <<'PY'
from pathlib import Path
import re
import sys

folder = Path(sys.argv[1])
original = (folder / 'pseudo.c').read_bytes()
retry = (folder / 'retry.c').read_bytes()
header = b'/* 004c0cc0 */'
missing = header + b'\n/* unavailable */'
if original.count(missing) != 1 or not retry.strip().startswith(header):
    sys.exit("Unexpected function boundaries")
merged = original.replace(missing, retry.strip())
def addresses(text):
    return re.findall(rb'^/\* ([0-9a-fA-F]{8}) \*/$', text, re.M)
entries = addresses(merged)
if (entries != addresses(original) or len(set(entries)) != len(entries)
        or b'/* unavailable */' in merged or b'FUN_004c0cc0(' not in retry):
    sys.exit("Incomplete or duplicate function export")
(folder / 'pseudo-completo.c').write_bytes(merged)
print(len(entries), 'unique addresses')
PY
