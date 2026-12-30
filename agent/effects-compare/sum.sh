#!/bin/bash
# sum.sh DIR N...: worst squares per film, then sheets of four in $S/q-*.png
cd /home/user/ff8-decomp; S=/tmp/claude-0/s/095839811813/scratchpad; d=$1; shift
.venv/bin/python3 $S/an.py $d "$@" | python3 -c "
import sys
for l in sys.stdin:
    a,b=l.split('squares%:'); v=[int(x) for x in b.split()]; print(a[:14],'max',max(v),'over 2:',[(i,x) for i,x in enumerate(v) if x>2][:14])"
i=0; while [ $# -gt 0 ]; do t=("${@:1:4}"); shift $(( $#<4 ? $# : 4 )); $S/pair.sh $d $S/q.tmp.png "${t[@]}"; ffmpeg -v error -y -i $S/q.tmp.png -vf "scale=iw*0.8:-2:flags=area" $S/q-$i.png; echo "q-$i: ${t[*]}"; i=$((i+1)); done
