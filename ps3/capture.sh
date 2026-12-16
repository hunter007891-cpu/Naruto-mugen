#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
win=$(xdotool search --name 'Mugen Battle.*NMBC00020' | head -1)
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu20.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps20.txt &
sample=$!
: > steps20.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps20.txt
        xdotool key --delay 160 "$key"
        sleep .20
    done
}
pause() { sleep 1.05; }
# Start in Arcade on the title screen.
sleep 2
keys Up Up Up Up; pause; keys x; pause; keys Down Right Down Right x; sleep 2
keys Right x; pause; keys Up Right x; pause; keys Left x; sleep 4
xdotool keydown Right; sleep .24; xdotool keyup Right
keys x x x; sleep 2
xdotool keydown Left; sleep .45; xdotool keyup Left
keys Up; sleep 1; keys z; sleep 2
keys space; sleep 2
keys x; pause; keys Down Right x; sleep 2
keys Down Down Down Left Left Left Left x; pause; keys Up Left x; pause; keys t Left x; sleep 4
keys z; sleep 1; keys Up; sleep 1; keys x x; sleep 1
xdotool keydown Right; sleep .6; xdotool keyup Right
keys x x x; sleep 1; keys q; sleep 3; keys e; sleep 3
keys space; sleep 1
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
