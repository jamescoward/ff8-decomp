#!/bin/bash
# pair.sh DIR OUT A [B]: 12 cells of each, PS1 left and port right in each cell
d=$1; o=$2; shift 2; in=(); 
for e in "$@"; do f=$d/$e-film.mp4; t=$(ffprobe -v error -count_packets -select_streams v -show_entries stream=nb_read_packets -of csv=p=0 $f); st=$(( (t+11)/12 )); st=$(( st/2*2 )); [ $st -lt 2 ] && st=2
ffmpeg -v error -y -i $f -vf "select='not(mod(n,$st))',scale=iw/3:-2:flags=area,drawtext=text='$e %{n}':fontcolor=yellow:fontsize=14:x=2:y=2,tile=4x3:padding=3:color=white" -frames:v 1 /tmp/pair-$e.png; in+=(-i /tmp/pair-$e.png); done
if [ $# -gt 1 ]; then ffmpeg -v error -y "${in[@]}" -filter_complex "vstack=inputs=$#" -frames:v 1 $o; else cp /tmp/pair-$1.png $o; fi; rm -f /tmp/pair-*.png
