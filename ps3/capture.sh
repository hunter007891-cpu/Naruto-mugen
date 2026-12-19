#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
until win=$(xdotool search --onlyvisible --name 'NMBC00037' 2>/dev/null | head -1) && [[ -n "$win" ]]; do sleep .06; done
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu37.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps37.txt &
sample=$!
: > steps37.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps37.txt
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
    echo "$(( $(date +%s%3N) - start )) Down Down+Right Right $*" >> steps37.txt
    xdotool keydown Down; sleep .05; xdotool keydown Right; sleep .035
    xdotool keyup Down; sleep .025; xdotool keydown --delay 1 "$@"
    sleep .10; xdotool keyup "$@" Right
}
# Separate neutral and forward jumps, fresh taps, crouch and charge.
hold() {
    echo "$(( $(date +%s%3N) - start )) $1 $2" >> steps37.txt
    xdotool keydown "$1"; sleep "$2"; xdotool keyup "$1"
}
reverse() {
    echo "$(( $(date +%s%3N) - start )) Down Down+Left Left $*" >> steps37.txt
    xdotool keydown Down; sleep .055; xdotool keydown Left; sleep .045
    xdotool keyup Down; sleep .035; xdotool keydown --delay 1 "$@"
    sleep .1; xdotool keyup "$@" Left
}
hold Down .55; sleep .5
reverse v; sleep 3.2
hold Left .45; sleep .28
hold Right .06; sleep .05; hold Right .15; sleep .65
xdotool keydown Up; sleep .06; xdotool keyup Up
hold Right .055; sleep .055; hold Right .14; sleep .95
motion v; sleep 3.5
motion x v; sleep 7.5
reverse v; sleep 3.5
hold Right .5; sleep .2
motion z v; sleep 6
hold Left .6; sleep .3
reverse x; sleep 5
hold t 1; sleep 1
motion x; sleep 4
keys Return Down x; sleep 3
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
