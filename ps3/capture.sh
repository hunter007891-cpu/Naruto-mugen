#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
win=$(xdotool search --name 'Battle Climax.*NMBC00007' | head -1)
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size 1280x720 -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu07.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps07.txt &
sample=$!
: > steps07.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps07.txt
        xdotool key --delay 160 "$key"
        sleep .18
    done
}
pause() { sleep 1.05; }
# Start in Arcade on the title screen.
sleep 2
keys Down; pause; keys x; sleep 2
keys Left Left x; pause; keys r Left x; pause
keys t t Right Right Right; pause; keys x
sleep 1.45
xdotool keydown Right; sleep .65; xdotool keyup Right
keys Up; sleep .65
xdotool keydown c; sleep 1; xdotool keyup c
keys z x z Right z x Right z z x z Right z x z z x
sleep 2
keys Return; sleep 1.3
keys Up Right z x Right z x z Right z z x z
sleep 2
keys space; sleep 1
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
