#!/bin/bash
# idle.sh BATTLE SEED FRAMES: nobody of the party acts; which effects load
S=/tmp/claude-0/s/095839811813/scratchpad; cd /home/user/ff8-decomp/build/port/fx/try
printf 'kind=battle\nbattle=%s\nbuffer=1\nkit=4\nlevel=100\nparty1=3\nparty2=1\natb_wait=0\nseed=%s\n' $1 $2 > i$1-$2.txt
echo "$1/$2 $(timeout 40 $S/try.sh i$1-$2.txt $3 | grep -aE 'loads|rc [^0]|SIG' | awk '/loads/{print $3"@"$7;next}{print}' | tr '\n' ' ')"
