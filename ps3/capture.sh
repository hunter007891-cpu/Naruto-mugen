#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
win=$(xdotool search --name 'Battle Climax.*NMBC00002' | head -1)
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size 1280x720 -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu02.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps02.txt &
sample=$!
: > steps02.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps02.txt
        xdotool key --delay 160 "$key"
        sleep .18
    done
}
pause() { sleep 1.05; }
sleep 2
keys v; pause; keys c
# Arcade
keys x; pause; keys Right x; pause; keys space
# Versus
keys Down x; pause; keys Down x Right x Right; pause; keys x; pause; keys space
# Team arcade, simultaneous with three members
keys Down x e; pause; keys x; pause; keys x Right x Right x; pause; keys space
# Team versus
keys Down x; pause; keys x; pause; keys x Right x x Right x Right x; pause; keys space
# Co-op
keys Down x; pause; keys x Right x; pause; keys space
# Survival
keys Down x Left; pause; keys x; pause; keys x; pause; keys space
# Survival co-op
keys Down x; pause; keys x Right x; pause; keys space
# Training and Watch
for i in 1 2; do
    keys Down x Right; pause; keys x; pause; keys x Right x x; pause; keys space
done
# Settings, mapping, pad tester, restore defaults and save
keys Down x; pause; keys Right t; pause; keys Down Down Down x; pause
keys Right Left Return Down x; pause; keys Return Down x; pause
xdotool keydown z keydown v; pause; xdotool keyup z keyup v
keys space Down x Down Down x; pause; keys Up x; pause
keys c Down x; pause; keys c Down
sleep 2
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
