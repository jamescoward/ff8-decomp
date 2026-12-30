#!/bin/bash
S=/tmp/claude-0/s/095839811813/scratchpad; cd /home/user/ff8-decomp/build/port/fx/try
for x in "9 1 1" "9 2 2" "9 3 1" "147 1 1" "147 2 2" "147 3 1" "431 1 1" "431 2 2" "431 3 2" "9 4 2" "712 5 1" "712 6 2" "712 7 1" "9 5 1" "9 6 2" "9 7 1" "9 8 2" "431 4 1" "431 5 2"; do set -- $x; python3 $S/mkshot.py $1 $2 $3 3 2 > sc$1-$2-$3.txt
echo "$x: $(timeout 14 $S/try.sh sc$1-$2-$3.txt 5000 | grep -a loads | awk '{print $3"/"$9$11$13}' | tr '\n' ' ')"; done
echo END
