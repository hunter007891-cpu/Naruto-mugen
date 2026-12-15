#!/usr/bin/env bash
# Run on the private Xvfb display printed by tools/virtual.sh with RPCS3 keyboard defaults.
set -eu
cd /workspace/scratch
export DISPLAY=${1:?Display number required}
export PATH="$PWD/deps/usr/bin:$PATH"
export LD_LIBRARY_PATH="$PWD/deps/usr/lib/x86_64-linux-gnu"
win=$(xdotool search --name 'Battle Climax.*NMBC00001' | head -1)
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -f x11grab -framerate 30 -video_size 1280x720 -i "$DISPLAY" -t 17 -c:v libx264 -threads 2 -preset veryfast -pix_fmt yuv420p -movflags +faststart menu.mp4 &
record=$!
(for i in {1..16}; do sleep 1; xdotool getwindowname "$win"; done) >fps.txt &
sample=$!
sleep 2
for k in Down Down Up x Right Down x Left Down Down x c c c; do
    xdotool key --delay 180 "$k"
    sleep .77
done
wait "$record"
wait "$sample"
