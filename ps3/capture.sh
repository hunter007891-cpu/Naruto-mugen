#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
until win=$(xdotool search --onlyvisible --name 'NMBC00036' 2>/dev/null | head -1) && [[ -n "$win" ]]; do sleep .06; done
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu36.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps36.txt &
sample=$!
: > steps36.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps36.txt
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
    echo "$(( $(date +%s%3N) - start )) Down Down+Right Right $*" >> steps36.txt
    xdotool keydown Down; sleep .05; xdotool keydown Right; sleep .035
    xdotool keyup Down; sleep .025; xdotool keydown --delay 1 "$@"
    sleep .10; xdotool keyup "$@" Right
}
# Separate neutral and forward jumps, fresh taps, crouch and charge.
hold() {
    echo "$(( $(date +%s%3N) - start )) $1 $2" >> steps36.txt
    xdotool keydown "$1"; sleep "$2"; xdotool keyup "$1"
}
hold Down 1; sleep .45
hold Up .16; sleep .95
xdotool keydown Left; hold Up .14; sleep .29; xdotool keyup Left; sleep .6
hold t 1.3; sleep .55
hold Left .5; sleep .3
xdotool keydown Up; sleep .06; xdotool keyup Up
hold Right .05; sleep .06; hold Right .25; sleep .75
hold Right .05; sleep .06; hold Right .75; sleep .25
for t in .22 .40 .35; do hold v .04; sleep "$t"; done
sleep 2
# Bunshin Rendan (1400), then a cancel and Gamabunta (3000).
motion v; sleep 4
for wait in .08 .14; do
    xdotool keydown Right; sleep .66; xdotool keyup Right; sleep .1
    echo "$(( $(date +%s%3N) - start )) x" >> steps36.txt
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
