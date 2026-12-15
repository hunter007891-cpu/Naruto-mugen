#!/usr/bin/env bash
# Begin on Versus with the default keyboard profile, with the stage list reset.
set -eu
cd /workspace/scratch
export DISPLAY=${1:?virtual display}
export LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu PATH=$PWD/deps/usr/bin:$PATH
win=$(xdotool search --name NMBC00014|head -1)
xdotool windowfocus "$win"
mkdir -p maps07
key(){ xdotool key --delay 130 "$@"; }
for i in $(seq 0 28); do
    key x; sleep .86; key x; sleep .20; key x; sleep .16
    for ((j=0;j<i/5;j++));do key t;done
    for ((j=0;j<i%5;j++));do key Right;done
    key x; sleep 1.6
    ffmpeg -loglevel fatal -y -f x11grab -i "$DISPLAY" -frames:v 1 -vf scale=320:180 "maps07/$i.png"
    key space; sleep .35
done
