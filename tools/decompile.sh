#!/usr/bin/env bash
set -eu
scripts=$(cd "$(dirname "$0")" && pwd)
input=$(realpath "$1")
cd /workspace/scratch
export JAVA_HOME=$PWD/jdk25 HOME=$PWD
export PATH="$JAVA_HOME/bin:$PATH" JAVA_TOOL_OPTIONS="-Duser.home=$PWD"
project=$(mktemp -d "$PWD/analysis.XXXXXX")
echo "$project"
ghidra_12.2_PUBLIC/support/analyzeHeadless "$project" Mugen -import "$input" -scriptPath "$scripts" -postScript ExportPseudo.java "$project/pseudo.c" >"$project/run.log" 2>&1
grep -E 'Exported=[1-9]' "$project/run.log"
test -s "$project/pseudo.c"
