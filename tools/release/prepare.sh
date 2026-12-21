#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/../.."
source tools/release/zones.sh
make package
bash tools/release/source.sh
name="Adhan-$(<VERSION)-source"
check=$(mktemp -d "$PWD/build/check-beta-XXXXXX")
mkdir "$check/home"
tar -xzf "dist/$name.tar.gz" -C "$check"
HOME="$check/home" bash "$check/$name/tools/release/rebuild.sh"
python3 tools/release/package.py "$check/$name"/build/rebuild-*/dist/Adhan.elf
