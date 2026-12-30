#!/bin/bash
# try.sh FIXTURE FRAMES [extra args]: the port alone, log lines about effects
cd /home/user/ff8-decomp/build/port/fx/try; f=$1; n=$2; shift 2
timeout 100 ../../host/ff8 --disc "/home/user/ff8-decomp/rom/Final Fantasy VIII (USA) (Disc 1).cue" --psxrel ../../psxrel.bin --software --no-wait --scenario $f --frames $n "$@" > $(basename $f .txt).log 2>&1; echo rc $?; grep -aE "^effect|SIG|abort|crash|assert" $(basename $f .txt).log | cut -c1-200 | head -30
