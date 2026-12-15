#!/usr/bin/env bash
set -eu
cd /workspace/scratch
export HOME=$PWD
state=$(mktemp -d)
LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu deps/usr/bin/Xvfb -displayfd 3 -nolisten tcp -screen 0 1280x720x24 3>"$state/display" &
server=$!
trap 'kill "$server" 2>/dev/null || true' EXIT
for i in {1..100}; do
  [[ -s $state/display ]] && break
  sleep 0.1
done
test -s "$state/display"
export DISPLAY=:$(cat "$state/display")
echo "Display $DISPLAY"
squashfs-root/AppRun "$@"
