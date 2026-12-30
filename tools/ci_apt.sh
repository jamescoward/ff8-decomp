#!/usr/bin/env bash
# Install the packages a CI job needs, taking the ones already in .apt/ from there and downloading
# the rest into it. build.yml caches .apt/, so a slow mirror matters less. A package in .apt/ is
# only used when its SHA256 is the one in the distribution's signed index.
#
# A mirror that stalls costs minutes, not the whole job: what needs the network has a time limit
# and one more try. Installing what was downloaded has neither, so it is never stopped halfway.
#
#   bash tools/ci_apt.sh port      what "Port (32-bit Linux)" needs
#   bash tools/ci_apt.sh disc      what "Verify (disc)" and the nightly's jobs need
#   bash tools/ci_apt.sh build     the part of that which building the game's binaries needs
#   bash tools/ci_apt.sh yaml      python3-yaml, for "Port (devkitARM)"
#   bash tools/ci_apt.sh azahar    what port/tools/setup_3ds.sh needs
#   bash tools/ci_apt.sh --fill    only download both sets, and drop outdated packages from .apt/

set -euo pipefail
cd "$(dirname "$0")/.."

port=(gcc-multilib g++-multilib cmake ccache)
build=(binutils-mipsel-linux-gnu cpp cmake g++ p7zip-full)
# The host program is 32-bit and draws with SDL_GPU, which needs a Vulkan driver: Mesa's software
# one, as tools/agent/setup-cloud.sh installs.
disc=("${build[@]}" gcc-multilib g++-multilib ccache
    mesa-vulkan-drivers:i386 libvulkan1:i386)
azahar=(cmake curl python3-yaml xvfb openbox libopengl0 libegl1 libgl1 libglx-mesa0
    libgl1-mesa-dri mesa-vulkan-drivers libvulkan1 libxkbcommon-x11-0 libxcb-cursor0 libgomp1
    libasound2-dev libjack-jackd2-0 libusb-1.0-0)

SUDO=""
if [ "$(id -u)" != "0" ]; then SUDO="sudo"; fi
mkdir -p .apt/partial
options=(-o Dir::Cache::archives="$PWD/.apt" -o Acquire::Retries=3 -o Acquire::http::Timeout=20
    -o Acquire::https::Timeout=20 -o Acquire::Languages=none)

# limited SECONDS ARG...: apt-get with a time limit
limited() {
    $SUDO timeout -k 10 "$1" apt-get "${options[@]}" "${@:2}"
}

# An index that can't be had is worth a second try. After that it is only a warning, as it is for
# apt-get itself: it may belong to a repository none of these packages come from. The second try has
# longer, for a mirror that is slow but still sending.
update() {
    limited 90 update -o APT::Update::Error-Mode=any && return
    echo "ci_apt: the package index failed or took more than 90 s, trying once more"
    limited 300 update
}

# apt itself only checks the size of a package it already has, so remove those that aren't the
# index's.
install() {
    local list name hash
    list=$($SUDO apt-get -o Dir::Cache::archives="$empty" -o Acquire::ForceHash=SHA256 \
        install -y -qq --print-uris "$@" | awk '{ print $2, $4 }')
    while read -r name hash; do
        [ -f ".apt/$name" ] || continue
        if [ "$hash" != "SHA256:$(sha256sum ".apt/$name" | cut -d' ' -f1)" ]; then
            echo "ci_apt: .apt/$name isn't the package in the index, downloading it again"
            $SUDO rm -f ".apt/$name"
        fi
    done <<< "$list"
    # The second try goes on from what the first one got.
    if ! limited 240 install -y --download-only "$@"; then
        echo "ci_apt: the download failed or took more than 240 s, trying once more"
        limited 240 install -y --download-only "$@"
    fi
    [ -n "$fill" ] || $SUDO apt-get "${options[@]}" install -y --no-download "$@"
}
empty=$(mktemp -d)
mkdir "$empty/partial"
fill=

case "${1:-}" in
    port)
        update
        install "${port[@]}"
        ;;
    build)
        update
        install "${build[@]}"
        ;;
    disc)
        $SUDO dpkg --add-architecture i386
        update
        install "${disc[@]}"
        ;;
    yaml)
        update
        install python3-yaml
        ;;
    azahar)
        update
        install "${azahar[@]}"
        ;;
    --fill)
        $SUDO dpkg --add-architecture i386
        update
        fill=1
        install "${port[@]}"
        install "${disc[@]}"
        $SUDO apt-get "${options[@]}" autoclean
        ;;
    *)
        echo "usage: ci_apt.sh port|disc|build|yaml|azahar|--fill" >&2
        exit 2
        ;;
esac
