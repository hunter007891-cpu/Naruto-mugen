#!/usr/bin/env bash
# RPCS3 default keyboard controls on this project's dedicated Xvfb and audio sink.
set -euo pipefail
cd "${CAPTURE_DIR:-/workspace/scratch}"
export DISPLAY=${1:?Specify virtual display}
export HOME=$PWD PULSE_SERVER="${PULSE_SERVER:-unix:$PWD/pa/socket}"
export PATH=$PWD/deps/usr/bin:$PATH LD_LIBRARY_PATH=$PWD/deps/usr/lib/x86_64-linux-gnu
# Second take uses the other player folder and the same map.
tag=398
case ${3:-} in enma) tag=enma3928 ;; clone) tag=clone3930 ;; esac
case ${3:-} in duelo) tag=duelo3926 ;; esac
case ${3:-} in montaria) tag=montaria3923 ;; esac
case ${3:-} in sorteio23) tag=sorteio3923 ;; esac
case ${3:-} in gamaken|mist|ondas) tag=${3}3921 ;; esac
case ${3:-} in canto|esfera) tag=${3}3920 ;; esac
case ${3:-} in nevoa|eremita) tag=${3}3919 ;; esac
case ${3:-} in guerra|rikudou) tag=${3}3918 ;; esac
case ${3:-} in gaara|katsuyu|sorteado) tag=${3}3917 ;; esac
case ${3:-} in sakura|tsunade|aleatorio) tag=${3}3916 ;; esac
case ${3:-} in carga|random) tag=${3}3915 ;; esac
case ${3:-} in cauda|marca|mapa|sorteio|retorno) tag=${3}3914 ;; esac
case ${3:-} in presai|sai|onda|agua) tag=${3}3913 ;; esac
if [[ ${3:-} == preay || ${3:-} == ay || ${3:-} == kimimaro ]]; then tag=${3}3912; fi
if [[ ${3:-} == prefx || ${3:-} == impact || ${3:-} == block ]]; then tag=${3}3911; fi
if [[ ${3:-} == mei || ${3:-} == rasengan || ${3:-} == base399 ]]; then tag=${3}3910; fi
if [[ ${3:-} == obito || ${3:-} == antes ]]; then tag=${3}399; fi
if [[ ${3:-} == iwabe ]]; then tag=iwabe398; fi
if [[ ${3:-} == ponte || ${3:-} == recuo || ${3:-} == itachi || ${3:-} == chidori || ${3:-} == minato || ${3:-} == indra || ${3:-} == tenten || ${3:-} == zabuza || ${3:-} == indrakid ]]; then tag=${3}398; fi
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
if [[ $tag == duelo3926 ]]; then
    # Show the optional 25% mist preset. Leave the saved settings untouched.
    keys Up Up; pause; keys x; pause
    keys Up Up Up Up Up Up Up Up; pause; keys Right; sleep 2
    keys c; pause; keys Up Up
else
    keys Up Up Up Up
fi
pause; keys x; sleep 1
if [[ $tag == block3911 ]]; then keys Right; pause; fi
keys Down Right; pause; keys x; sleep 2
case $tag in
    gaara3917) keys Down Down Down Down Right Right Right Right Right Right; pause ;;
    esfera3920|rikudou3918) keys Down Down Down Down Down Down Down Down Down Down Right Right Right; pause ;;
    guerra3918|katsuyu3917) keys Down Down Right Right Right Right Right; pause ;;
    sakura3916) keys Down Down Right Right Right Right; pause ;;
    tsunade3916) keys Down Down Down Down Down Right; pause ;;
    carga3915) pause ;;
    sorteio3923|sorteado3917|aleatorio3916|random3915|sorteio3914) keys Up Left; pause ;;
    mapa3914) keys Down Down Left Left Left; pause ;;
    cauda3914|retorno3914) keys e Right Right; sleep 2 ;;
    marca3914) keys e Right Right Right; sleep 2 ;;
    presai3913|sai3913) keys Down Down Left Left Left; pause ;;
    onda3913) keys Left Left Left; pause ;;
    agua3913) keys Up Up Up Up Up Up Left Left; pause ;;
    preay3912|ay3912) keys Down Down Down Down Down Down Left Left Left; pause ;;
    kimimaro3912) keys Up Up Up Up Up Up; pause ;;
    impact3911|prefx3911|block3911) keys Down Right Right; pause ;;
    rasengan3910|base3993910) keys Down Down Down Down Down Left; pause ;;
    mei3910) keys Down Down Down Down Down Down Left Left Left Left; pause ;;
    enma3928) keys Down Down Down Down Down Left Left; pause ;;
    clone3930|recuo398) pause ;;
    iwabe398|obito399|antes399) keys e Right Right; sleep 2 ;;
    itachi398) keys Down Down Down Down Down Down Down Left Left Left; pause ;;
    ponte398|chidori398) keys Down Right Right Right; pause ;;
    tenten398) keys Down Down Down Left Left; pause ;;
    gamaken3921|montaria3923) keys Down Down Down Down Down Right Right; pause ;;
    ondas3921|canto3920|eremita3919) keys Down Down Down Down Down Right Right Right; pause ;;
    duelo3926|mist3921|nevoa3919|zabuza398) keys Down Down Down Down Down Down Down Down Down Right; pause ;;
    minato398) keys Down Down Down Down Down Down Right; pause ;;
    indra398|indrakid398) keys Down Down Right; pause ;;
    *) keys Left; pause ;;
esac
keys x; pause
if [[ $tag == sorteio3923 || $tag == sorteio3914 || $tag == sorteado3917 || $tag == aleatorio3916 || $tag == random3915 ]]; then keys z; pause; fi
if [[ $tag == clone3930 ]];then keys Down Right Right Right; pause;fi # P2 Sakura War, cell 23
if [[ $tag == duelo3926 ]];then keys Down Down Down Down; pause;fi
if [[ $tag == iwabe398 || $tag == *3911 ]]; then keys Up Left Left; pause; fi
if [[ $tag == indra398 ]]; then keys Down Down Down Down Down Down Down Down Down Down Left; pause; fi
keys x; pause
# Catalog of the clean update, default training stage 3, bonus maps 29/30.
if [[ $tag == sorteio3923 || $tag == sorteio3914 || $tag == sorteado3917 || $tag == aleatorio3916 || $tag == random3915 ]]; then keys z; pause; fi
if [[ $tag == carga3915 ]]; then
    # Cancel a healthy load, try a truncated SFF, then retry without restarting.
    keys x; sleep .38; keys c; sleep 1.2
    keys Left Left Left Left; pause; keys x; sleep 6; keys Right; pause
fi
if [[ $tag == cauda3914 ]]; then keys Left Left Left Left Left; pause; fi
if [[ $tag == marca3914 ]]; then keys Left Left Left Left; pause; fi
if [[ $tag == retorno3914 ]]; then keys Left Left Left Left; pause; keys x; sleep 6; keys Left Left; pause; fi
if [[ $tag == recuo398 ]]; then keys Left Left Left Left Left; pause; fi
if [[ $tag == ponte398 ]]; then keys Left Left Left Left; pause; fi
keys x
sleep 8
motion() {
    echo "$(( $(date +%s%3N) - start )) Down Down+Right Right $*" >> steps${tag}.txt
    xdotool keydown Down; sleep .05; xdotool keydown Right; sleep .035
    xdotool keyup Down; sleep .025; xdotool keydown --delay 1 "$@"
    sleep "${press_time:-.10}"; xdotool keyup "$@" Right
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
if [[ $tag == enma3928 ]]; then
    sleep 2
    # Hiruzen. Show the end of Enma's leap before trying the cancel.
    for interval in .34 .32 .38 .42; do
        hold Right .78; sleep .12
        hold x .055; sleep .145
        hold x .055; sleep "$interval"
        hold x .055
        if [[ $interval != .34 ]];then sleep .35; motion x; fi
        sleep 3
    done
    hold Right .8; sleep .2; reverse z; sleep 4
    hold Right .8; sleep .2; motion v; sleep 6
elif [[ $tag == clone3930 ]]; then
    sleep 2
    # Naruto Kid. The second Triangle overlaps the first attack's hitstop.
    for interval in .27 .32 .23; do
        hold Right .72; sleep .12
        hold v .052; sleep .15
        hold v .052; sleep "$interval"
        motion x; sleep 4.8
    done
    hold Right .65; sleep .25; reverse x; sleep 4
    hold Right .45; sleep .25; motion v; sleep 6
elif [[ $tag == montaria3923 ]];then
    sleep 2
    xdotool keydown Down; sleep .13; keys x; xdotool keyup Down
    sleep 1.45; xdotool key --delay 100 Up g; sleep 1
    motion z; sleep 5
    motion x; sleep 5
    motion v; sleep 6
    keys x z v; sleep 2
elif [[ $tag == gamaken3921 ]];then
    sleep 2
    xdotool keydown Down; sleep .13; keys x; xdotool keyup Down
    sleep 1.45
    xdotool key --delay 100 Up g
    sleep .5; keys v; sleep 1.4;keys z;sleep 1.4;keys x;sleep 1.5
    hold Right .55; keys z;sleep 1.5
    xdotool keydown Down;keys g;xdotool keyup Down;sleep 1
    keys x z v; sleep 5
elif [[ $tag == mist3921 || $tag == duelo3926 ]];then
    sleep 2
    if [[ $tag == duelo3926 ]]; then
        # Both walks, two directional launches with an early release, then B,B.
        hold Left .48; sleep .50; hold Right .45; sleep .60
        for d in Left Right; do
            xdotool keydown "$d"; keys Up; xdotool keyup "$d"; sleep 1.4
        done
        xdotool key --delay 100 Left Left; sleep 1.7
        hold Right .35; sleep .5
    fi
    xdotool keydown Down; sleep .13;keys z;xdotool keyup Down;sleep 6
    xdotool key --delay 105 Right Right; sleep 1;keys x z v;sleep 1.5
    xdotool key --delay 105 Left Left; sleep 2
    xdotool keydown Down;sleep .13;keys x;xdotool keyup Down;sleep 7
    keys z z z; sleep 3
elif [[ $tag == canto3920 || $tag == ondas3921 ]];then
    sleep 2
    xdotool keydown Down; sleep .13; xdotool keydown z; sleep 14; xdotool keyup z Down
    sleep 3; hold Right .5; keys x z v; sleep 2
elif [[ $tag == esfera3920 ]];then
    sleep 2; hold Right .5; sleep .15
    for button in x z v;do
        keys Up; xdotool key --delay 90 "$button"{,,,,,,,,,,,,,,}
        sleep 1.4; hold Right .37
    done
    xdotool key --delay 100 v v v v v v v v v v v v v v
    sleep 3;motion x;sleep 3
elif [[ $tag == *3919 ]];then
    sleep 2; hold Right .54; sleep .3
    keys x z v; sleep 1.4; hold Right .3; keys z z z; sleep 1
    motion x; sleep 4
    if [[ $tag == eremita3919 ]]; then
        xdotool keydown Down; sleep .1; keys x; xdotool keyup Down; sleep 4
        reverse z; sleep 4
    else
        motion z; sleep 4; reverse x; sleep 4
    fi
elif [[ $tag == *3918 ]];then
    sleep 1; hold Down .5; hold Right .45; sleep .3
    keys x x x; sleep .7; keys z z z; sleep .8
    keys Up; keys v; sleep 1; hold Right .4; keys v x; sleep 1
    motion x; sleep 4
    if [[ $tag == guerra3918 ]]; then
        xdotool keydown Down; sleep .1; keys x; xdotool keyup Down; sleep 4
    else
        reverse x; sleep 4
    fi
elif [[ $tag == gaara3917 || $tag == katsuyu3917 ]]; then
    sleep 2
    button=v
    if [[ $tag == katsuyu3917 ]]; then button=x;fi
    for i in 1 2;do
        xdotool keydown Down; sleep .1; keys "$button"; xdotool keyup Down
        if [[ $tag == gaara3917 ]];then sleep 7;else sleep 4;fi
    done
    hold Right .55; keys x x x; sleep 2
elif [[ $tag == sakura3916 ]]; then
    sleep 2; hold Right .22; sleep .35
    xdotool keydown Down; sleep .1; keys x; xdotool keyup Down
    sleep 4; hold Right .45; sleep .3
    xdotool keydown Down; sleep .1; keys x; xdotool keyup Down
    sleep 4; hold Right .42; keys x x x; sleep 2
elif [[ $tag == tsunade3916 ]]; then
    sleep 2; reverse v; sleep 4
    hold Right .66; sleep .25
    for k in x x x x x v;do xdotool key --delay 80 "$k";sleep .16;done
    sleep 3; reverse v; sleep 4
elif [[ $tag == carga3915 ]]; then
    sleep 2; hold Right .30; sleep .3
    motion x; sleep 4; reverse x; sleep 5
    hold Right .42; keys x x x; sleep 2
elif [[ $tag == sorteio3923 || $tag == *3914 || $tag == sorteado3917 || $tag == aleatorio3916 || $tag == random3915 ]]; then
    sleep 3; hold Right .5; sleep .35; keys x x x x; sleep 2
    hold Right .35; keys z z z; sleep 1.3
    hold Right .25; keys v v v; sleep 1.5
    xdotool keydown Right; keys Up; xdotool keyup Right; keys z; sleep 2
    hold Right .35; keys x x x; sleep 2
elif [[ $tag == *3913 ]]; then
    hold Right .32; sleep .35
    if [[ $tag == onda3913 ]];then
        xdotool keydown Down; sleep .09; keys x; xdotool keyup Down
        sleep 7; hold Right .4; sleep .3
        xdotool keydown Down; sleep .09; keys x; xdotool keyup Down
    elif [[ $tag == agua3913 ]];then
        reverse x; sleep 6; hold Right .35; sleep .35; keys x x x
    else
        motion x; sleep 6; hold Right .35; sleep .35; keys x x x
    fi
    sleep 5
elif [[ $tag == *3912 ]]; then
    for step in .32 .43 .55;do
        hold Right "$step";sleep .35
        if [[ $tag == kimimaro3912 ]];then reverse x;else motion x;fi
        sleep 5
    done
elif [[ $tag == *3911 ]]; then
    hold Right .32; sleep .35; motion x; sleep 5
    hold Right .4; sleep .3
    xdotool keydown Down; sleep .09; keys x; xdotool keyup Down; sleep 5
    hold Right .42; sleep .4; motion x; sleep 5
elif [[ $tag == rasengan3910 || $tag == base3993910 ]]; then
    hold Right .32; sleep .4; motion x; sleep 6
    hold Right .35; sleep .35; motion v; sleep 6
    hold Right .42; sleep .35; motion x; sleep 5
elif [[ $tag == mei3910 ]]; then
    reverse x; sleep 4
    hold Right .6; sleep .4; reverse x; sleep 4
    hold Right .48; sleep .4; motion x; sleep 5
elif [[ $tag == obito399 || $tag == antes399 ]]; then
    # Test folder G6_Obito sorts before Iwabe after the two packaged extras.
    hold Right .32; sleep .35
    hold Left .038; sleep .036; hold Left .05; sleep 1.25
    motion z; sleep 4
    hold Right .48; sleep .3; keys x x x; sleep 1
    hold Left .038; sleep .036; hold Left .05; sleep 1
    reverse x; sleep 5
    hold Right .58; sleep .3; motion v; sleep 4
elif [[ $tag == recuo398 ]]; then
    hold Right .32; sleep .35
    hold Left .042; sleep .052; hold Left .055; sleep 1.25
    hold Right .48; sleep .32; motion x; sleep 4
    hold Right .32; sleep .35; keys Up
    hold Left .042; sleep .05; hold Left .055; sleep 1.15
    hold Right .57; sleep .45
    xdotool keydown Down; sleep .09; keys z; xdotool keyup Down
    sleep 5.2; hold Right .45; sleep .32; reverse x; sleep 3
elif [[ $tag == ponte398 ]]; then
    hold Right .38; sleep .4; hold Left .042; sleep .042; hold Left .05
    sleep 1.4
    for repeat in 1 2; do
        xdotool keydown Down; sleep .09; keys z; xdotool keyup Down; sleep 6
    done
    hold Right .35; sleep .3; keys z z z; sleep 2
elif [[ $tag == iwabe398 ]]; then
    # Iwabe.cmd, states 1500, 3000, 3100 and 1400.
    hold Right .48
    for attack in x z v; do
        xdotool keydown Down; sleep .09; keys "$attack"; xdotool keyup Down
        sleep 3
    done
    reverse z; sleep 3
    hold Right .7; keys x x x; sleep 1.5;keys z z z; sleep 2
elif [[ $tag == minato398 ]]; then
    motion z; sleep 6
    reverse x; sleep 4
    motion x; sleep 5
    reverse z; sleep 6
elif [[ $tag == indrakid398 ]]; then
    motion x; sleep 5; hold Right .3; sleep .35
    press_time=1.4 motion x; sleep 6
    hold Right .45; sleep .35; motion z; sleep 5
elif [[ $tag == itachi398 || $tag == chidori398 ]]; then
    for walk in .6 .3; do
        if [[ $tag == itachi398 ]]; then hold Right "$walk"; sleep .35; fi
        xdotool keydown Down; sleep .09; keys z; xdotool keyup Down; sleep 8.5
    done
elif [[ $tag == tenten398 ]]; then
    reverse z; sleep 4
    hold Right .4; sleep .3; reverse z; sleep 4
    motion x; sleep 4; motion z; sleep 4
elif [[ $tag == zabuza398 ]]; then
    hold Right .47; sleep .3; motion v; sleep 6
    hold Right .6; sleep .3; motion v; sleep 6
    reverse x; sleep 4
elif [[ $tag == indra398 ]]; then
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
keys Return Down x; sleep 2; keys Down; sleep 2
if [[ $tag == sorteio3923 || $tag == *3915 || $tag == sorteado3917 || $tag == aleatorio3916 ]]; then keys Down; sleep 2; fi
keys Right; sleep 2; keys c Down x; sleep 3
kill -INT "$record"
wait "$record" || [[ $? == 255 ]]
wait "$sample"
trap - EXIT
