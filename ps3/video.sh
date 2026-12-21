#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
tag=394
name=Combate394
if [[ ${1:-} == iwabe ]]; then tag=iwabe394; name=Iwabe394; fi
if [[ ${1:-} == minato || ${1:-} == indra ]]; then tag=${1}394; name=${1^}394; fi
if [[ ${1:-} == indrakid ]]; then tag=indrakid394; name=IndraKid394; fi
awk '$2=="FPS:" && $3+0>0' fps${tag}.txt > amostras${tag}.txt
python3 "$repo/ps3/captions.py" amostras${tag}.txt fps${tag}.srt
ffmpeg -loglevel error -y -i menu${tag}.mp4 -vf "subtitles=fps${tag}.srt:force_style='Alignment=2,MarginV=4,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 20 -pix_fmt yuv420p -c:a copy -movflags +faststart "${name}.mp4"
