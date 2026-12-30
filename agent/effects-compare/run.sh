#!/bin/bash
# run.sh OUTNAME JOBS "options" EFFECTS...
cd /home/user/ff8-decomp; o=$1; j=$2; opt=$3; shift 3; d="$(ls rom/*.cue)"
.venv/bin/python3 port/tools/effect_compare.py --disc "$d" --film --worst 5 --jobs $j --out build/port/fx/$o $opt "$@" >> build/port/fx-$o.log 2>&1
