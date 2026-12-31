#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Build makerom, which packs the HOME Menu title (make -f port/Makefile port-cia), into build/makerom/, from its source at a pinned commit.
#
# makerom is from https://github.com/3DSGuy/Project_CTR, MIT. It runs on this machine only, and nothing of it is in the repository.
#
# Run from the repo root: bash port/tools/setup_makerom.sh
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

TAG=makerom-v0.19.0
COMMIT=e8f5f529c54ff9b22a2491a480ffa69206bf7b19

if [ -x build/makerom/makerom ]; then exit 0; fi
source=$(mktemp -d)
trap 'rm -rf "$source"' EXIT
git clone -q --depth 1 --branch "$TAG" https://github.com/3DSGuy/Project_CTR "$source/ctr" 2>/dev/null
if [ "$(git -C "$source/ctr" rev-parse HEAD)" != "$COMMIT" ]; then
    echo "setup_makerom: $TAG isn't the commit it was" >&2
    exit 1
fi
make -s -j2 -C "$source/ctr/makerom" deps >"$source/log" 2>&1 && make -s -j2 -C "$source/ctr/makerom" >>"$source/log" 2>&1 || {
    tail -20 "$source/log" >&2
    exit 1
}
mkdir -p build/makerom
cp "$source/ctr/makerom/bin/makerom" "$source/ctr/makerom/LICENSE" build/makerom/
echo "build/makerom/makerom: $TAG"
