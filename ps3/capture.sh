#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
until win=$(xdotool search --onlyvisible --name 'NMBC00035' 2>/dev/null | head -1) && [[ -n "$win" ]]; do sleep .06; done
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu35.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps35.txt &
sample=$!
: > steps35.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps35.txt
        xdotool key --delay 160 "$key"
        sleep .20
    done
}
pause() { sleep 1.05; }
# Training, unlimited meter. Naruto Kid vs Sasuke Kid on Training Field.
sleep "${WAIT_BOOT:-17}"
keys Up Up Up Up; pause; keys x; sleep 1
keys Down Right; pause; keys x; sleep 2
keys x; pause; keys x; pause; keys x
sleep 12
motion() {
    echo "$(( $(date +%s%3N) - start )) Down Down+Right Right $*" >> steps35.txt
    xdotool keydown Down; sleep .05; xdotool keydown Right; sleep .035
    xdotool keyup Down; sleep .025; xdotool keydown --delay 1 "$@"
    sleep .10; xdotool keyup "$@" Right
}
# Bunshin Rendan (1400), then a cancel and Gamabunta (3000).
motion v; sleep 4
for wait in .08 .14; do
    xdotool keydown Right; sleep .66; xdotool keyup Right; sleep .1
    echo "$(( $(date +%s%3N) - start )) x" >> steps35.txt
    xdotool key --delay 55 x; sleep "$wait"; motion x; sleep 4
done
keys Return; sleep 2; keys Down; sleep 1; keys Up x; sleep 1
xdotool keydown Right; sleep .65; xdotool keyup Right; sleep .1
keys x x x; sleep 3; motion z x; sleep 5
motion z v; sleep 5
keys Return Down x; sleep 3
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
