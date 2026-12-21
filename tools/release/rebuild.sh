#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
# Run in an extracted source distribution. Leave the input files intact.
set -euo pipefail
cd "$(dirname "$0")/../.."
sha256sum --quiet -c SOURCE-SHA256SUMS
mkdir -p build
work=$(mktemp -d "$PWD/build/rebuild-XXXXXX")
echo "Building in $work"
cp -R Makefile VERSION tools assets data src web tests "$work/"
mkdir -p "$work/.local/src"
cp -R vendor/{sdk,native-app-template} "$work/.local/src/"
mkdir "$work/.local/src/sdk/samples"
cd "$work"
source tools/release/zones.sh
# The source manifest replaces checkout-only Git checks in this temporary copy.
# Keep the normal package checksum checks and pinned compiler downloads.
sed -i '/^checkout sdk /d' tools/bootstrap-toolchain.sh
sed -i '/^\[\[ $(git -C /d; /^git -C .* diff --quiet HEAD --$/d' tools/build/{service,installer,launcher,setup-launcher}.sh
source tools/toolchain.lock
sed -i \
    -e "s/^ *\"sdk_commit\": run(.*/    \"sdk_commit\": \"$SDK_REV\",/" \
    -e '/^ *"project_.*": .*run(/d' tools/build/manifest.py
make setup
make test
make package
echo "Rebuilt installer at $work/dist/Adhan.elf"
