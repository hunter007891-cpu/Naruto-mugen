#!/usr/bin/env bash
# Begin on Versus with the default keyboard profile, with the stage list reset.
set -eu
cd /workspace/scratch
export DISPLAY=${1:?virtual display}
export LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu PATH=$PWD/deps/usr/bin:$PATH
win=$(xdotool search --name NMBC00027|head -1)
xdotool windowfocus "$win"
mkdir -p maps19
key(){ xdotool key --delay 240 "$@"; }
# Optional stage IDs allow retrying transitions on slow hosts.
shift
if ! (( $# )); then set -- {0..28}; fi
for i in "$@"; do
    [[ $i =~ ^[0-9]+$ ]] && (( i<=28 )) || exit 2
    key x; sleep 1.4; key x; sleep .20; key x; sleep .16
    for ((j=0;j<i/5;j++));do key t;done
    for ((j=0;j<i%5;j++));do key Right;done
    key x; sleep 2.2
    for try in 1 2 3 4; do
        ffmpeg -loglevel fatal -y -f x11grab -i "$DISPLAY" -frames:v 1 -vf scale=320:180 "maps19/$i.png"
        if python3 -c 'from PIL import Image; import sys; sys.exit(Image.open(sys.argv[1]).getbbox() is None)' "maps19/$i.png"; then break; fi
        sleep .6
    done
    key space; sleep .35
done
