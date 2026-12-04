#!/usr/bin/env bash
# Copy the disc image from R2 into rom/, for the agent's cloud container and for CI.
#
# Needs these environment variables:
#   R2_ENDPOINT           https://<account_id>.r2.cloudflarestorage.com
#   R2_BUCKET             bucket name
#   FF8_DISC_PREFIX       key prefix holding the disc image(s), e.g. "ff8/"
#                         Every .bin/.img/.iso/.cue/.7z/.zip under it is copied into rom/,
#                         and archives are unpacked there.
#                         Disc 1 (SLUS-00892) is required; make extract checks the SHA1.
#   AWS_ACCESS_KEY_ID     R2 access key (read-only is enough)
#   AWS_SECRET_ACCESS_KEY R2 secret key
#
# Needs p7zip-full for archives. Does nothing when rom/ already holds an image.
# Run from the repo root: bash tools/fetch_disc.sh

set -euo pipefail
cd "$(git rev-parse --show-toplevel)"

: "${R2_ENDPOINT:?set R2_ENDPOINT}"
: "${R2_BUCKET:?set R2_BUCKET}"
: "${FF8_DISC_PREFIX:?set FF8_DISC_PREFIX}"

if ls rom/*.bin rom/*.img rom/*.iso >/dev/null 2>&1; then
    exit 0
fi

# A throwaway venv, so awscli never lands in the project venv.
python3 -m venv /tmp/awscli-venv
/tmp/awscli-venv/bin/pip install -q awscli
AWS_DEFAULT_REGION=auto /tmp/awscli-venv/bin/aws s3 cp \
    "s3://${R2_BUCKET}/${FF8_DISC_PREFIX}" rom/ \
    --recursive --only-show-errors --endpoint-url "$R2_ENDPOINT" \
    --exclude "*" --include "*.bin" --include "*.img" --include "*.iso" --include "*.cue" \
    --include "*.7z" --include "*.zip"

# Unpack archives flat into rom/; extract finds Disc 1 by its SHA1, whatever the names.
# Repeat until none are left, so an archive inside an archive (a .7z wrapped in a .zip) works.
for pass in 1 2 3; do
    found=0
    for archive in rom/*.7z rom/*.zip; do
        [ -e "$archive" ] || continue
        found=1
        7z e -y -orom "$archive" >/dev/null
        rm -f "$archive"
    done
    [ "$found" = 1 ] || break
done
