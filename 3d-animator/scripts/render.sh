#!/usr/bin/env bash
# render.sh <exe> <w> <h> <frames> <fps> <chunks> <out.mp4>
# Renders frames 0..frames-1 in parallel chunks (one process each) and joins them losslessly-ish.
set -e
exe=$1; w=$2; h=$3; N=$4; fps=$5; n=$6; out=$7; dir=$(mktemp -d); per=$(( (N+n-1)/n ))
for k in $(seq 0 $((n-1))); do a=$((k*per)); c=$per; [ $a -ge $N ] && break; [ $((a+c)) -gt $N ] && c=$((N-a))
  ("$exe" frames $a $c $w $h | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s ${w}x$h -r $fps -i - \
     -c:v libx264 -crf 8 -preset fast -pix_fmt yuv444p "$dir/c_$(printf %03d $k).mp4") &
done; wait
for f in "$dir"/c_*.mp4; do echo "file '$f'"; done > "$dir/list.txt"
ffmpeg -v error -y -f concat -safe 0 -i "$dir/list.txt" -c copy "$out"; rm -rf "$dir"
echo "frames: $(ffprobe -v error -count_frames -select_streams v -show_entries stream=nb_read_frames -of csv=p=0 "$out")"
