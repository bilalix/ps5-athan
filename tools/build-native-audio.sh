#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/native-app.lock"
source "$ROOT/tools/env.sh"
TEMPLATE="$ROOT/.local/src/native-app-template"
LLVM_BIN="$ROOT/.local/llvm/usr/lib/llvm-18/bin"
[[ -x "$LLVM_BIN/clang++" ]] || { echo 'Run make toolchain first.' >&2; exit 1; }
mkdir -p "$ROOT/.local/downloads" "$ROOT/.local/native-host" "$ROOT/build/native-app"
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
export PATH="$LLVM_BIN:$ROOT/.local/native-host/usr/bin:$PATH"
export CXX="$LLVM_BIN/clang++" PS5_CLANG="$LLVM_BIN/clang"
export USE_CCACHE=0 BUILD_JOBS=2
python3 "$ROOT/tools/stage-native-audio.py"
# Reviewed app target only: no deploy/init/helper/update target is invoked.
make -C "$TEMPLATE" APP_SOURCE_DIR=probe_inputs/src \
    APP_PARAM=probe_inputs/sce_sys/param.json APP_SCE_SYS=probe_inputs/sce_sys \
    APP_ASSETS= APP_LAPY_HELPER=0 APP_ROOT_FILES= APP_RUNTIME_MODULES= \
    APP_DEFINITIONS="${ATHAN_NATIVE_DEFINITIONS:-}" APP_INCLUDE_PATHS= APP_STATIC_ARCHIVES= APP_WRAP_SYMBOLS= \
    PACBREW_PACKAGES= PACBREW_INCLUDE_PATHS= PACBREW_STATIC_ARCHIVES= app \
    >"$ROOT/build/native-app/build.log" 2>&1 || {
        tail -45 "$ROOT/build/native-app/build.log" >&2
        exit 1
    }
# Validate pinned archive hashes even if an upstream cache is reused.
printf '%s  %s\n' "$NATIVE_SDK_SHA256" "$TEMPLATE/.deps/native/ps5-payload-sdk.zip" \
    "$NATIVE_ZLIB_SHA256" "$TEMPLATE/.deps/native/zlib/zlib-1.3.2.tar.gz" | sha256sum -c -
python3 "$ROOT/tools/record-native-app.py"
python3 "$ROOT/tools/validate-native-app.py"
