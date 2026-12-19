#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
source "$ROOT/tools/native-app.lock"
source "$ROOT/tools/env.sh"
TEMPLATE="$ROOT/.local/src/native-app-template"
LLVM_BIN="$ROOT/.local/llvm/usr/lib/llvm-18/bin"
[[ -x "$LLVM_BIN/clang++" ]] || { echo 'Run make setup first.' >&2; exit 1; }
mkdir -p "$ROOT/.local/downloads" "$ROOT/.local/native-host"
NINJA_DEB="ninja-build_${NINJA_VERSION}_amd64.deb"
if [[ ! -f "$ROOT/.local/downloads/$NINJA_DEB" ]]; then
    (cd "$ROOT/.local/downloads" && apt-get download "ninja-build=$NINJA_VERSION")
fi
printf '%s  %s\n' "$NINJA_SHA256" "$ROOT/.local/downloads/$NINJA_DEB" | sha256sum -c -
dpkg-deb -x "$ROOT/.local/downloads/$NINJA_DEB" "$ROOT/.local/native-host"
if [[ ! -e "$TEMPLATE" ]]; then
    git clone --no-checkout https://github.com/BlackBearRevived/ps5-native-app-boilerplate.git "$TEMPLATE"
    git -C "$TEMPLATE" checkout --detach "$NATIVE_TEMPLATE_REV"
fi
[[ $(git -C "$TEMPLATE" rev-parse HEAD) == "$NATIVE_TEMPLATE_REV" ]]
git -C "$TEMPLATE" diff --quiet HEAD --
