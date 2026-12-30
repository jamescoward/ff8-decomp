#!/bin/bash
# wait.sh LOG LINES: until the log has that many lines, or the run ends
until [ "$(wc -l < $1)" -ge $2 ] || ! pgrep -f effect_compare.py >/dev/null; do sleep 3; done; tail -n 40 $1 | cut -c1-230
