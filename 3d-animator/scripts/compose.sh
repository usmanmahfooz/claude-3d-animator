#!/usr/bin/env bash
# compose.sh <inner.mp4> <outer.mp4> "<tlx tly trx try brx bry blx bly>" <mix.wav> <out_prefix> [inner_overlay.mov] [outer_overlay.mov]
# Puts the inner film on a screen inside the outer shot (perspective-correct), adds optional
# transparent text overlays (ProRes 4444 with alpha), normalises audio to -16 LUFS and writes
# <out_prefix>_master.mp4 (CRF 15) and <out_prefix>_web.mp4 (CRF 18).
set -e
inner=$1; outer=$2; read -r x0 y0 x1 y1 x2 y2 x3 y3 <<< "$3"; mix=$4; out=$5; io=$6; oo=$7
W=$(ffprobe -v error -select_streams v -show_entries stream=width -of csv=p=0 "$outer")
H=$(ffprobe -v error -select_streams v -show_entries stream=height -of csv=p=0 "$outer")
iw=$(ffprobe -v error -select_streams v -show_entries stream=width -of csv=p=0 "$inner")
ih=$(ffprobe -v error -select_streams v -show_entries stream=height -of csv=p=0 "$inner")
in="-i $inner -i $outer -i $mix"; f="[0]"; k=3
if [ -n "$io" ]; then in="$in -i $io"; f="[0][$k]overlay=format=auto,"; k=$((k+1)); else f="[0]"; fi
chain="${f}format=rgb24,pad=$((iw+8)):$((ih+8)):4:4:black,scale=${W}:${H}:flags=bicubic,perspective=$x0:$y0:$x1:$y1:$x3:$y3:$x2:$y2:sense=destination:interpolation=cubic[scr];[1]format=rgb24[rm];[rm][scr]blend=all_mode=addition"
if [ -n "$oo" ]; then in="$in -i $oo"; chain="$chain[c];[c][$k]overlay=format=auto"; fi
ffmpeg -v error -y $in -filter_complex "$chain,format=yuv420p[v];[2:a]loudnorm=I=-16:TP=-1.5:LRA=11[a]" \
  -map "[v]" -map "[a]" -c:v libx264 -crf 15 -preset medium -c:a aac -b:a 256k -ar 48000 -movflags +faststart -shortest "${out}_master.mp4"
ffmpeg -v error -y -i "${out}_master.mp4" -c:v libx264 -crf 18 -maxrate 14M -bufsize 28M -preset medium -pix_fmt yuv420p -c:a copy -movflags +faststart "${out}_web.mp4"
echo "wrote ${out}_master.mp4 and ${out}_web.mp4"
