#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
win=$(xdotool search --name 'Battle Climax.*NMBC00012' | head -1)
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size 1280x720 -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu12.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps12.txt &
sample=$!
: > steps12.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps12.txt
        xdotool key --delay 160 "$key"
        sleep .18
    done
}
pause() { sleep 1.05; }
# Start in Arcade on the title screen.
sleep 2
keys Up Up Up Up; pause; keys x; pause; keys x; sleep 2
keys Left Left x; pause; keys r Left x; pause
keys t t t Left; pause; keys x
sleep 1.8
approach() { xdotool keydown Right; sleep "$1"; xdotool keyup Right; }
rapid() { xdotool key --delay 105 "$@"; }
approach .21
rapid x z z z z z z z z z
sleep 1
approach .24
xdotool key --delay 45 Up; rapid x x x x x x x x x x x
sleep 1.1
approach .24
rapid x z z z z z z z z z
sleep 1
approach .24
xdotool key --delay 45 Up; rapid x x x x x x x x x x x
sleep 1.1
approach .24
rapid x x x x x x
sleep 1
approach .24
rapid x z z z z z z z z z
sleep 6
keys space; sleep 1
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
