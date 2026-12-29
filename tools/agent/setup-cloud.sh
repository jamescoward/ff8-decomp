#!/usr/bin/env bash
# Prepare a fresh cloud container for the agent loop: toolchain, disc, verified build.
#
# Needs these environment variables (set them as secrets in the environment):
#   R2_ENDPOINT           https://<account_id>.r2.cloudflarestorage.com
#   R2_BUCKET             bucket name
#   FF8_DISC_PREFIX       key prefix holding the disc image(s), e.g. "ff8/"
#                         Every .bin/.img/.iso/.cue/.7z/.zip under it is copied into rom/,
#                         and archives are unpacked there.
#                         Disc 1 (SLUS-00892) is required; extract checks the SHA1.
#   AWS_ACCESS_KEY_ID     R2 access key
#   AWS_SECRET_ACCESS_KEY R2 secret key
#   OPENCODE_API_KEY      key for the opencode models the pi workers use
#
# Run from the repo root: bash tools/agent/setup-cloud.sh

set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

: "${R2_ENDPOINT:?set R2_ENDPOINT}"
: "${R2_BUCKET:?set R2_BUCKET}"
: "${FF8_DISC_PREFIX:?set FF8_DISC_PREFIX}"

SUDO=""
if [ "$(id -u)" != "0" ]; then SUDO="sudo"; fi

# The native port's host build is 32-bit (make -f port/Makefile port-host), and the orchestrator
# builds and runs it every run (agent/orchestrator.md, step 2): gcc-multilib, g++-multilib (CMake
# checks C++ when it configures PSY-Z and SDL), and a 32-bit Vulkan driver for SDL_GPU. Mesa's
# lavapipe draws in software, so the program runs on a machine with no GPU.
$SUDO dpkg --add-architecture i386
$SUDO apt-get update -qq
$SUDO apt-get install -y -qq binutils-mipsel-linux-gnu cpp make python3-venv cmake g++ gcc-multilib g++-multilib \
    mesa-vulkan-drivers:i386 libvulkan1:i386 p7zip-full >/dev/null

# pi runs the matching workers (tools/agent/pi_pilot.py). The package moved from
# @mariozechner to @earendil-works; the old one offers different model names.
if ! npm ls -g @earendil-works/pi-coding-agent >/dev/null 2>&1; then
    npm uninstall -g @mariozechner/pi-coding-agent >/dev/null 2>&1 || true
    npm install -g @earendil-works/pi-coding-agent >/dev/null
fi
pi --version >/dev/null
# The models of the Command Code plan (command-code/...). The network proxy adds the key, so the file has none.
if [ ! -e "$HOME/.pi/agent/models.json" ]; then
    mkdir -p "$HOME/.pi/agent"
    cp tools/agent/pi-models.json "$HOME/.pi/agent/models.json"
fi
if [ -z "${OPENCODE_API_KEY:-}" ]; then
    echo "setup-cloud: OPENCODE_API_KEY is not set, so the pi workers can't run" >&2
fi

git submodule update --init --recursive --depth 1
chmod +x tools/gcc-2.7.2-cdk/cc1 tools/gcc-2.8.0-psx/cc1 tools/objdiff/objdiff 2>/dev/null || true

# Pull the disc from R2 (does nothing when rom/ already holds one).
bash tools/fetch_disc.sh

# venv, extract (SHA1-checked), split, build, assets, expected, verify
make setup

# The game data must never be committed. rom/ and original/ are gitignored; check anyway.
if git status --porcelain --ignored=no | grep -E '^(\?\?|A ) (rom|original)/' ; then
    echo "game data is visible to git, refusing to continue" >&2
    exit 1
fi

echo "setup-cloud: build verified, ready for the agent loop"
