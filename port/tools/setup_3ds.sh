#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Install what the 3DS build and port/tools/azahar.py need on a Debian or Ubuntu machine without a
# display or Docker, such as a cloud session: the packages Azahar and its display need, devkitPro in
# /opt/devkitpro (when it isn't there), and a pinned Azahar in emu/azahar/.
#
# devkitPro comes out of the devkitpro/devkitarm image on Docker Hub, the one CI builds in, since
# devkitPro's own package server isn't reachable from everywhere.
#
# Run from the repo root, as root or with sudo: bash port/tools/setup_3ds.sh
set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

AZAHAR_VERSION=2127.1
AZAHAR_SHA256=da8c528b4af8a992a32e9dc1f388ba9a796b2d7fc481c53bd39533e049e099d1

SUDO=""
if [ "$(id -u)" != "0" ]; then SUDO="sudo"; fi
$SUDO apt-get update -qq
$SUDO apt-get install -y -qq cmake curl python3-yaml xvfb openbox libopengl0 libegl1 libgl1 libglx-mesa0 \
    libgl1-mesa-dri mesa-vulkan-drivers libvulkan1 libxkbcommon-x11-0 libxcb-cursor0 libgomp1 \
    libasound2-dev libjack-jackd2-0 libusb-1.0-0 >/dev/null

if [ ! -x /opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc ]; then
    layers=$(mktemp -d)
    trap 'rm -rf "$layers"' EXIT
    python3 - "$layers" <<'PY'
import json, subprocess, sys, urllib.request

REPO = "devkitpro/devkitarm"
INDEX = "application/vnd.oci.image.index.v1+json, application/vnd.docker.distribution.manifest.list.v2+json"
MANIFEST = "application/vnd.oci.image.manifest.v1+json, application/vnd.docker.distribution.manifest.v2+json"


def get(url, **headers):
    return json.load(urllib.request.urlopen(urllib.request.Request(url, headers=headers)))


token = "Bearer " + get("https://auth.docker.io/token?service=registry.docker.io&scope=repository:%s:pull" % REPO)["token"]
base = "https://registry-1.docker.io/v2/" + REPO
index = get(base + "/manifests/latest", Authorization=token, Accept=INDEX)
digest = [m["digest"] for m in index["manifests"] if m["platform"]["architecture"] == "amd64"][0]
for i, layer in enumerate(get(base + "/manifests/" + digest, Authorization=token, Accept=MANIFEST)["layers"]):
    path = "%s/%02d.tar.gz" % (sys.argv[1], i)
    subprocess.run(["curl", "-fsSL", "-H", "Authorization: " + token, "-o", path,
                    base + "/blobs/" + layer["digest"]], check=True)
    subprocess.run(["sha256sum", "-c", "--quiet"], input="%s  %s\n" % (layer["digest"].split(":")[1], path),
                   universal_newlines=True, check=True)
PY
    for layer in "$layers"/*.tar.gz; do
        if tar tzf "$layer" | grep '^opt/devkitpro/' >/dev/null; then
            $SUDO tar xzf "$layer" -C / opt/devkitpro
        fi
    done
fi
/opt/devkitpro/devkitARM/bin/arm-none-eabi-gcc --version | sed -n 1p

if [ ! -x emu/azahar/squashfs-root/AppRun ]; then
    mkdir -p emu/azahar
    curl -fsSL -o emu/azahar/azahar.AppImage \
        "https://github.com/azahar-emu/azahar/releases/download/$AZAHAR_VERSION/azahar.AppImage"
    echo "$AZAHAR_SHA256  emu/azahar/azahar.AppImage" | sha256sum -c --quiet -
    chmod +x emu/azahar/azahar.AppImage
    (cd emu/azahar && ./azahar.AppImage --appimage-extract >/dev/null)
    rm emu/azahar/azahar.AppImage
fi
echo "Azahar $AZAHAR_VERSION: emu/azahar/squashfs-root/AppRun"
