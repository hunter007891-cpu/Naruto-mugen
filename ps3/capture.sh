#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
until win=$(xdotool search --onlyvisible --name 'NMBC00023' 2>/dev/null | head -1) && [[ -n "$win" ]]; do sleep .06; done
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu23.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps23.txt &
sample=$!
: > steps23.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps23.txt
        xdotool key --delay 160 "$key"
        sleep .20
    done
}
pause() { sleep 1.05; }
quarter() {
    echo "$(( $(date +%s%3N) - start )) Down $1 $2" >> steps23.txt
    xdotool keydown Down; sleep .055; xdotool keydown "$1"; sleep .055
    xdotool keyup Down; xdotool key --delay 85 "$2"; xdotool keyup "$1"
}
sleep "${WAIT_BOOT:-17}"
keys Up Up Up Up; pause; keys x; pause; keys x; sleep 2
keys Up Up Right Right x; pause; keys Up Left x; pause; keys x; sleep 6
keys Return Down x; sleep 1; keys Right; sleep 1; keys Return
keys Down+v; sleep 1.6
xdotool keydown Right; sleep .6; xdotool keyup Right
keys x z v; sleep 1; keys Down+v; sleep 1.5
keys space; sleep 2
keys x; pause; keys x; sleep 2
keys t Down Down x; pause; keys Up Left x; pause; keys x; sleep 6
xdotool keydown Right; sleep .66; xdotool keyup Right
keys x z; sleep 1; keys z x; sleep 1
keys space; sleep 1
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
