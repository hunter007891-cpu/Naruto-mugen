#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd "${CAPTURE_DIR:-/workspace/scratch}"
tag=398
name=Combate398
case ${1:-} in enma) tag=enma3928; name=Enma3928 ;; clone) tag=clone3932; name=Clone3932 ;; esac
case ${1:-} in duelo) tag=duelo3926; name=Duelo3926 ;; esac
case ${1:-} in montaria) tag=montaria3923; name=Montaria3923 ;; esac
case ${1:-} in sorteio23) tag=sorteio3923; name=Sorteio3923 ;; esac
case ${1:-} in gamaken|mist|ondas) tag=${1}3921; name=${1^}3921 ;; esac
case ${1:-} in canto|esfera) tag=${1}3920; name=${1^}3920 ;; esac
case ${1:-} in nevoa|eremita) tag=${1}3919; name=${1^}3919 ;; esac
case ${1:-} in guerra|rikudou) tag=${1}3918; name=${1^}3918 ;; esac
case ${1:-} in gaara|katsuyu|sorteado) tag=${1}3917; name=${1^}3917 ;; esac
case ${1:-} in sakura|tsunade|aleatorio) tag=${1}3916; name=${1^}3916 ;; esac
case ${1:-} in carga|random) tag=${1}3915; name=${1^}3915 ;; esac
case ${1:-} in cauda|marca|mapa|sorteio|retorno) tag=${1}3914; name=${1^}3914 ;; esac
case ${1:-} in sai|onda|agua) tag=${1}3913; name=${1^}3913 ;; esac
if [[ ${1:-} == ay || ${1:-} == kimimaro ]]; then tag=${1}3912; name=${1^}3912; fi
if [[ ${1:-} == impact || ${1:-} == block ]]; then tag=${1}3911; name=${1^}3911; fi
if [[ ${1:-} == mei ]]; then tag=mei3910; name=Mei3910; fi
if [[ ${1:-} == rasengan ]]; then tag=rasengan3910; name=Minato3910; fi
if [[ ${1:-} == obito ]]; then tag=obito399; name=Obito399; fi
if [[ ${1:-} == iwabe ]]; then tag=iwabe398; name=Iwabe398; fi
if [[ ${1:-} == ponte || ${1:-} == recuo || ${1:-} == itachi || ${1:-} == chidori || ${1:-} == minato || ${1:-} == tenten || ${1:-} == zabuza || ${1:-} == indra ]]; then tag=${1}398; name=${1^}398; fi
if [[ ${1:-} == indrakid ]]; then tag=indrakid398; name=IndraKid398; fi
awk '$2=="FPS:" && $3+0>0' fps${tag}.txt > amostras${tag}.txt
python3 "$repo/ps3/captions.py" amostras${tag}.txt fps${tag}.srt
ffmpeg -loglevel error -y -i menu${tag}.mp4 -vf "subtitles=fps${tag}.srt:force_style='Alignment=2,MarginV=4,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart "${name}.mp4"
