#!/usr/bin/env bash
# still.sh <exe> <w> <h> <fps> <sheet.jpg> t1 t2 ...  - render single frames at times (s) into a 2-column sheet
set -e
exe=$1; w=$2; h=$3; fps=$4; out=$5; shift 5; tmp=$(mktemp -d); i=0
for t in "$@"; do n=$(python3 -c "print(int(round($t*$fps)))" 2>/dev/null || python -c "print(int(round($t*$fps)))")
  ("$exe" frames $n 1 $w $h | ffmpeg -v error -y -f rawvideo -pix_fmt rgb24 -s ${w}x$h -i - \
     -vf "${FONT:+}drawtext=text='$t s':x=8:y=8:fontsize=20:fontcolor=yellow:box=1:boxcolor=black@.6" "$tmp/s_$i.png") &
  i=$((i+1)); done; wait
inputs=""; layout=""; for k in $(seq 0 $((i-1))); do inputs="$inputs -i $tmp/s_$k.png"; layout="$layout|$(( (k%2)*w ))_$(( (k/2)*h ))"; done
if [ $i -eq 1 ]; then ffmpeg -v error -y -i "$tmp/s_0.png" "$out"; else ffmpeg -v error -y $inputs -filter_complex "xstack=inputs=$i:layout=${layout#|}:fill=black" "$out"; fi
rm -rf "$tmp"; echo "wrote $out"
