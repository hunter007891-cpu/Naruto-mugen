#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd /workspace/scratch
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER=unix:$PWD/pa/socket
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
# Second take uses the other player folder and the same map.
tag=396
if [[ ${3:-} == iwabe ]]; then tag=iwabe396; fi
if [[ ${3:-} == minato || ${3:-} == indra || ${3:-} == tenten || ${3:-} == zabuza || ${3:-} == indrakid ]]; then tag=${3}396; fi
until win=$(xdotool search --onlyvisible --name 'NMBC00039' 2>/dev/null | head -1) && [[ -n "$win" ]]; do sleep .06; done
xdotool windowfocus "$win"
ffmpeg -nostdin -y -loglevel error -thread_queue_size 64 -f x11grab -framerate 30 -video_size "${2:-1280x720}" -i "$DISPLAY" \
    -thread_queue_size 256 -f pulse -i Game.monitor -c:v libx264 -threads 2 -preset ultrafast -pix_fmt yuv420p \
    -c:a aac -b:a 160k -movflags +faststart menu${tag}.mp4 &
record=$!
start=$(date +%s%3N)
trap 'kill -INT "$record" 2>/dev/null || true' EXIT
(while kill -0 "$record" 2>/dev/null; do
    echo "$(( $(date +%s%3N) - start )) $(xdotool getwindowname "$win")"
    sleep 1
done) >fps${tag}.txt &
sample=$!
: > steps${tag}.txt
keys() {
    for key in "$@"; do
        echo "$(( $(date +%s%3N) - start )) $key" >> steps${tag}.txt
        xdotool key --delay 160 "$key"
        sleep .20
    done
}
pause() { sleep 1.05; }
# Training, unlimited meter. Default Rikudou vs Sasuke Kid. Alternate Minato KCM, Indra and direct import.
sleep "${WAIT_BOOT:-8}"
keys Up Up Up Up; pause; keys x; sleep 1
keys Down Right; pause; keys x; sleep 2
case $tag in
    iwabe396) keys e Right Right; sleep 2 ;;
    tenten396) keys Down Down Down Left Left; pause ;;
    zabuza396) keys Down Down Down Down Down Down Down Down Down Right; pause ;;
    minato396) keys Down Down Down Down Down Down Right; pause ;;
    indra396|indrakid396) keys Down Down Right; pause ;;
    *) keys Left; pause ;;
esac
keys x; pause
if [[ $tag == iwabe396 ]]; then keys Up Left Left; pause; fi
if [[ $tag == indra396 ]]; then keys Down Down Down Down Down Down Down Down Down Down Left; pause; fi
keys x; pause; keys x
sleep 8
motion() {
    echo "$(( $(date +%s%3N) - start )) Down Down+Right Right $*" >> steps${tag}.txt
    xdotool keydown Down; sleep .05; xdotool keydown Right; sleep .035
    xdotool keyup Down; sleep .025; xdotool keydown --delay 1 "$@"
    sleep .10; xdotool keyup "$@" Right
}
# Separate neutral and forward jumps, fresh taps, crouch and charge.
hold() {
    echo "$(( $(date +%s%3N) - start )) $1 $2" >> steps${tag}.txt
    xdotool keydown "$1"; sleep "$2"; xdotool keyup "$1"
}
reverse() {
    echo "$(( $(date +%s%3N) - start )) Down Down+Left Left $*" >> steps${tag}.txt
    xdotool keydown Down; sleep .055; xdotool keydown Left; sleep .045
    xdotool keyup Down; sleep .035; xdotool keydown --delay 1 "$@"
    sleep .1; xdotool keyup "$@" Left
}
if [[ $tag == iwabe396 ]]; then
    # Iwabe.cmd, states 1500, 3000, 3100 and 1400.
    hold Right .48
    for attack in x z v; do
        xdotool keydown Down; sleep .09; keys "$attack"; xdotool keyup Down
        sleep 3
    done
    reverse z; sleep 3
    hold Right .7; keys x x x; sleep 1.5;keys z z z; sleep 2
elif [[ $tag == minato396 ]]; then
    motion z; sleep 6
    reverse x; sleep 4
    motion x; sleep 5
    reverse z; sleep 6
elif [[ $tag == indrakid396 ]]; then
    hold Left 1; sleep .45; motion z; sleep 5
    motion z; sleep 4
    hold Right .9; sleep .5; motion z; sleep 5
    reverse x; sleep 4
elif [[ $tag == tenten396 ]]; then
    reverse z; sleep 4
    hold Right .4; sleep .3; reverse z; sleep 4
    motion x; sleep 4; motion z; sleep 4
elif [[ $tag == zabuza396 ]]; then
    hold Right .47; sleep .3; motion v; sleep 6
    hold Right .6; sleep .3; motion v; sleep 6
    reverse x; sleep 4
elif [[ $tag == indra396 ]]; then
    motion z; sleep 4.8
    reverse x; sleep 4
    hold Left .65; sleep .6
    motion z; sleep 5
    reverse x; sleep 4
else
    reverse z; sleep 6
    motion x; sleep 4.5
    hold Right .45; sleep .4
    reverse z; sleep 6
    motion x; sleep 4
fi
keys Return Down x; sleep 2; keys Down; sleep 2; keys Right; sleep 2; keys c Down x; sleep 3
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
