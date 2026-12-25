#!/usr/bin/env bash
# Synchronize both unedited Xvfb captures at the first walk after stage selection.
set -euo pipefail
cd /workspace/scratch
mkdir -p pc13
anchor() {
    awk '$2=="Right" && $3==".32" {printf "%.3f", $1/1000-1.5;exit}' "$1"
}
cut -d' ' -f2- stepspresai3913.txt >pc13/before.keys
cut -d' ' -f2- stepssai3913.txt >pc13/after.keys
cmp pc13/before.keys pc13/after.keys
font=/usr/share/fonts/truetype/dejavu/DejaVuSans-Bold.ttf
ffmpeg -v error -y -ss "$(anchor stepspresai3913.txt)" -i menupresai3913.mp4 \
       -ss "$(anchor stepssai3913.txt)" -i menusai3913.mp4 -t 14 \
       -filter_complex "[0:v]scale=960:540,pad=960:608:0:68:0x111827,drawtext=fontfile=$font:text='0.39.12    /    Sai':x=22:y=17:fontsize=30:fontcolor=white[l];\
[1:v]scale=960:540,pad=960:608:0:68:0x111827,drawtext=fontfile=$font:text='0.39.13    /    Sai':x=22:y=17:fontsize=30:fontcolor=0xffdc58[r];\
[l][r]hstack=inputs=2:shortest=1[both]" \
       -map '[both]' -map 1:a -c:v libx264 -crf 19 -preset veryfast -pix_fmt yuv420p -c:a aac -movflags +faststart Comparacao3913.mp4
