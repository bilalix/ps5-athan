#!/usr/bin/env bash
# SPDX-License-Identifier: GPL-3.0-or-later
set -euo pipefail
cd "$(dirname "$0")/../.."
ROOT=$PWD
source tools/toolchain.lock
source tools/native-app.lock
version=$(<VERSION)
[[ $version == 0.9.0-beta ]]
name="Adhan-$version-source"
mkdir -p build dist
stage=$(mktemp -d "$PWD/build/source-XXXXXX")
out="$stage/$name"
mkdir -p "$out/vendor"
git ls-files -z -- assets data src tests tools/build tools/data tools/development tools/native-app.lock tools/toolchain.lock tools/env.sh tools/bootstrap-toolchain.sh tools/llvm-packages.sha256 |
    xargs -0 cp --parents -t "$out"
cp VERSION Makefile LICENSE "$out"
# Copy exactly the assets referenced by the offline page, including new files.
python3 - "$out" <<'WEB'
from pathlib import Path
import re, shutil, sys
out = Path(sys.argv[1])
page = Path('web/index.html')
for rel in ['index.html', *re.findall(r'\{\{([\w./-]+\.(?:js|json|css))\}\}', page.read_text())]:
    asset = page.parent / rel
    if not asset.resolve().is_relative_to(page.parent.resolve()) or asset.is_symlink():
        raise ValueError(asset)
    (out / asset).parent.mkdir(parents=True, exist_ok=True)
    shutil.copyfile(asset, out / asset)
WEB
python3 "$out/tools/build/bundle.py"
cmp build/web/index.html "$out/build/web/index.html"
# The release maintainer target requires a checkout and is excluded from the recipient Makefile.
sed -i -e 's/^.PHONY: release /.PHONY: /' -e '/make release  /d' -e '/^release:$/,+1d' "$out/Makefile"
python3 tools/release/notices.py "$out/THIRD_PARTY_NOTICES.md"
cp --parents tools/release/{zones.txt,zones.sh,tzdata.zi,rebuild.sh,licenses/*.txt} "$out"
source tools/env.sh
python3 tools/release/headers.py "$out/tools/release/licenses/SDK-headers.txt"
cp tools/release/BUILD.md "$out"
sdk_files=(LICENSE Makefile Makefile.inc crt host include libc libcxx.sh libufs sce_stubs)
export_tree() {
    local repo=$1 commit=$2 dest=$3
    shift 3
    mkdir "$out/vendor/$dest"
    git -C ".local/src/$repo" archive "$commit" -- "$@" | tar -xf - -C "$out/vendor/$dest"
    echo "$dest $commit" >> "$out/vendor/REVISIONS"
}
export_tree sdk "$SDK_REV" sdk "${sdk_files[@]}"
export_tree sdk 4eb701204fc3f8d31e84cf8ca272974e2be9c867 launcher-sdk "${sdk_files[@]}"
export_tree native-app-template "$NATIVE_TEMPLATE_REV" native-app-template \
    LICENSE THIRD_PARTY_NOTICES.md Makefile runtime tooling third_party/miniz \
    src/demo_renderer.cpp src/demo_renderer.hpp src/frame_submission.hpp \
    tools/{build-host-tools.sh,build.sh,ninja-build.sh,package-app.py,rebuild-libc.sh,setup-native-dependencies.sh,validate-assets.sh}
(
    cd "$out"
    find . -path ./build -prune -o -type f ! -name SOURCE-SHA256SUMS -print0 | LC_ALL=C sort -z | xargs -0 sha256sum > SOURCE-SHA256SUMS
)
tar --sort=name --owner=0 --group=0 --numeric-owner --exclude="$name/build" --mtime='2026-12-21 UTC' -C "$stage" -cf - "$name" | gzip -n >"$stage/$name.tar.gz"
mv "$stage/$name.tar.gz" dist/
