#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<32000' fps10.txt > amostras10.txt
python3 "$repo/ps3/captions.py" amostras10.txt fps10.srt
ffmpeg -loglevel error -y -i menu10.mp4 -t 32 -vf "subtitles=fps10.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate10.mp4
