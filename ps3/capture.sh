#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
win=$(xdotool search --name 'Mugen Battle.*NMBC00016' | head -1)
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu16.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps16.txt &
sample=$!
: > steps16.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps16.txt
        xdotool key --delay 160 "$key"
        sleep .18
    done
}
pause() { sleep 1.05; }
# Start in Arcade on the title screen.
sleep 2
keys Up Up Up Up; pause; keys x; pause; keys x; sleep 2
keys Up Right Right x; pause; keys r Left x; pause; keys x; sleep 4
keys t; sleep 2; keys z; sleep 2; keys Up; sleep 1.5; keys t; sleep 2
keys space; sleep 2
keys x; pause; keys x; sleep 2
keys Left x; pause; keys r Left x; pause; keys x; sleep 4
keys t; sleep 2; keys t; sleep 2; keys q; sleep 2
xdotool keydown Right; sleep .62; xdotool keyup Right
keys x x x; sleep 2; keys t; sleep 3
keys space; sleep 1
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
