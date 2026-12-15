#!/usr/bin/env bash
set -eu
repo=$(cd "$(dirname "$0")/.." && pwd)
cd /workspace/scratch
awk '$1<28000' fps07.txt > amostras07.txt
python3 "$repo/ps3/captions.py" amostras07.txt fps07.srt
ffmpeg -loglevel error -y -i menu07.mp4 -t 28 -vf "subtitles=fps07.srt:force_style='Alignment=8,MarginV=41,FontSize=11,Outline=1'" -c:v libx264 -preset veryfast -crf 18 -pix_fmt yuv420p -c:a copy -movflags +faststart Combate07.mp4
