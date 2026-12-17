#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
until win=$(xdotool search --onlyvisible --name 'NMBC00027' 2>/dev/null | head -1) && [[ -n "$win" ]]; do sleep .06; done
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu27.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps27.txt &
sample=$!
: > steps27.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps27.txt
        xdotool key --delay 160 "$key"
        sleep .20
    done
}
pause() { sleep 1.05; }
quarter() {
    echo "$(( $(date +%s%3N) - start )) Down $1 $2" >> steps27.txt
    xdotool keydown Down; sleep .055; xdotool keydown "$1"; sleep .055
    xdotool keyup Down; xdotool key --delay 85 "$2"; xdotool keyup "$1"
}
sleep "${WAIT_BOOT:-22}"
if [[ ! -f .config/rpcs3/dev_hdd0/game/NMBC00027/USRDIR/tutorial.dat ]]; then
    keys Right Up; sleep 1; keys c
    xdotool keydown t; sleep 1.5; xdotool keyup t
    xdotool keydown Right; sleep .9; xdotool keyup Right
    xdotool key --delay 155 z x v; sleep 1.5
    quarter Right x; sleep 2
    keys space; sleep 1
fi
keys Up Up Up Up; pause; keys x; sleep 1
keys Down Down Up Up; pause; keys x; sleep 2
keys Right x; pause; keys r Left x; pause; keys x; sleep 8
keys Return; sleep 1.2; keys Down; sleep 1; keys x; sleep 2.2
keys Down; sleep 1.5; keys v; sleep 1.6
keys Right; sleep 1.5; keys Left c; pause; keys Return; sleep 1
quarter Left z; sleep 3.5
xdotool keydown Right; sleep .9; xdotool keyup Right
quarter Left v; sleep 4.8
keys Return Down Down x; sleep 6
xdotool keydown Right; sleep .85; xdotool keyup Right
quarter Left v; sleep 4.5
xdotool keydown t; sleep 1; keys v; xdotool keyup t; sleep 2
quarter Right x; sleep 3
keys space; sleep 1
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
