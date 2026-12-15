#!/usr/bin/env bash
# Fail if git tracks anything that comes from the disc: images, extracted binaries (the
# game's own .ovl, .x, .lzs and .dat files too), split asm, built objects or assets. Run from the repo root: bash tools/check_no_game_data.sh

set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

found=$(git ls-files | grep -E \
    -e '^(rom|original|disc|asm|build|expected|permuter|data)/' \
    -e '^assets/.*\.(bin|tim)$' \
    -e '\.(bin|img|iso|cue|ccd|sub|mdf|mds|chd|ecm|pbp|mcd|mcr|srm|7z|zip|rar|tim|str|xa|vag)$' \
    -e '\.(ovl|x|lzs|dat|exe|o|elf)$' \
    -e '(^|/)SLUS_008\.9[0-9]$' \
    | grep -v -E '^rom/\.gitkeep$' || true)

if [ -n "$found" ]; then
    echo "These tracked files look like game data, which must never be committed:" >&2
    echo "$found" >&2
    exit 1
fi
echo "check_no_game_data: OK"
