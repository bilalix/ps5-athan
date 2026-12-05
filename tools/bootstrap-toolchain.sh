#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source /etc/os-release
if [[ "$ID" != ubuntu || "$VERSION_ID" != 24.04 || "$(dpkg --print-architecture)" != amd64 ]]; then
    echo 'This pinned local toolchain supports Ubuntu 24.04 amd64 only.' >&2
    exit 1
fi
for tool in git apt-get dpkg-deb make python3 sha256sum readelf; do
    command -v "$tool" >/dev/null
done
mkdir -p "$ROOT/.local/downloads" "$ROOT/.local/llvm" "$ROOT/.local/src" "$ROOT/build/toolchain"
while read -r checksum filename; do
    if [[ ! -f "$ROOT/.local/downloads/$filename" ]]; then
        package=${filename%%_*}
        (cd "$ROOT/.local/downloads" && apt-get download "$package=$LLVM_PACKAGE_VERSION")
    fi
done < "$ROOT/tools/llvm-packages.sha256"
(cd "$ROOT/.local/downloads" && sha256sum -c "$ROOT/tools/llvm-packages.sha256")
while read -r checksum filename; do
    dpkg-deb -x "$ROOT/.local/downloads/$filename" "$ROOT/.local/llvm"
done < "$ROOT/tools/llvm-packages.sha256"
checkout() {
    local name=$1 revision=$2 destination="$ROOT/.local/src/$1"
    if [[ ! -e "$destination" ]]; then
        git clone --no-checkout "https://github.com/ps5-payload-dev/$name.git" "$destination"
        git -C "$destination" checkout --detach "$revision"
    fi
    if [[ -n $(git -C "$destination" status --porcelain --untracked-files=no) ]]; then
        echo "Refusing to overwrite modified source: $destination" >&2
        exit 1
    fi
    git -C "$destination" cat-file -e "$revision^{commit}" 2>/dev/null ||
        git -C "$destination" fetch origin "$revision"
    git -C "$destination" checkout --detach "$revision"
}
checkout sdk "$SDK_REV"
checkout elfldr "$ELFLDR_REV"
source "$ROOT/tools/env.sh"
"$("$LLVM_CONFIG" --bindir)/clang" --version
"$("$LLVM_CONFIG" --bindir)/ld.lld" --version
# No target execution, C++ dependency fetching or deployment.
make -C "$ROOT/.local/src/sdk" clean > "$ROOT/build/toolchain/sdk-build.log" 2>&1
make -C "$ROOT/.local/src/sdk" LLVM_CONFIG="$LLVM_CONFIG" DESTDIR="$PS5_PAYLOAD_SDK" install >> "$ROOT/build/toolchain/sdk-build.log" 2>&1
printf 'SDK installed locally. Build log: %s\n' "$ROOT/build/toolchain/sdk-build.log"
