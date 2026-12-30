#!/bin/bash
# nat.sh NAME FIXTURE "options" EFFECT: the effect as the fight itself shows it
cd /home/user/ff8-decomp; .venv/bin/python3 port/tools/effect_compare.py --disc "$(ls rom/*.cue)" --film --worst 5 --jobs 1 --natural --fixture $2 --out build/port/fx/$1 $3 $4 >> build/port/fx-nat.log 2>&1
