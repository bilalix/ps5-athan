#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
cd "$ROOT"
source tools/native-app.lock
source tools/env.sh
TEMPLATE="$ROOT/.local/src/native-app-template"
LLVM_BIN="$ROOT/.local/llvm/usr/lib/llvm-18/bin"
TITLE=PPSA97943
OUT="$ROOT/build/title"
SERVICE_PATH=build/service/athan-service.elf
[[ $(git -C "$TEMPLATE" rev-parse HEAD) == "$NATIVE_TEMPLATE_REV" ]]
git -C "$TEMPLATE" diff --quiet HEAD --
export PATH="$LLVM_BIN:$ROOT/.local/native-host/usr/bin:$PATH"
export CXX="$LLVM_BIN/clang++" PS5_CLANG="$LLVM_BIN/clang"
export USE_CCACHE=0 BUILD_JOBS=2
# The upstream fossils endpoint sometimes responds with HTML. Use the same
# pinned source archive from the zlib project's GitHub release instead.
zlib_dir="$TEMPLATE/.deps/native/zlib"
zlib_file="$zlib_dir/zlib-1.3.2.tar.gz"
if ! printf '%s  %s\n' "$NATIVE_ZLIB_SHA256" "$zlib_file" | sha256sum --check --status; then
    mkdir -p "$zlib_dir"
    download=$(mktemp "$zlib_dir/adhan-zlib-XXXXXX")
    trap 'rm -f -- "$download"' EXIT
    wget -q --timeout=30 --tries=2 https://github.com/madler/zlib/releases/download/v1.3.2/zlib-1.3.2.tar.gz -O "$download"
    printf '%s  %s\n' "$NATIVE_ZLIB_SHA256" "$download" | sha256sum --check --strict
    mv "$download" "$zlib_file"
    trap - EXIT
fi
mkdir -p "$OUT"
STAGE="$TEMPLATE/adhan_inputs"
mkdir -p "$STAGE/src" "$STAGE/sce_sys"
cp src/launcher/main.cpp "$STAGE/src/"
cp "$TEMPLATE"/src/{demo_renderer.cpp,demo_renderer.hpp,frame_submission.hpp} "$STAGE/src/"
cp assets/{icon0.png,param.json} "$STAGE/sce_sys/"
cp "$SERVICE_PATH" "$STAGE/athan-service.elf"
make -C "$TEMPLATE" APP_SOURCE_DIR=adhan_inputs/src \
    APP_PARAM=adhan_inputs/sce_sys/param.json APP_SCE_SYS=adhan_inputs/sce_sys \
    APP_ASSETS= APP_LAPY_HELPER=0 APP_ROOT_FILES=adhan_inputs/athan-service.elf APP_RUNTIME_MODULES= \
    APP_DEFINITIONS= APP_INCLUDE_PATHS= APP_STATIC_ARCHIVES= APP_WRAP_SYMBOLS= \
    PACBREW_PACKAGES= PACBREW_INCLUDE_PATHS= PACBREW_STATIC_ARCHIVES= app \
    >"$OUT/build.log" 2>&1 || { tail -45 "$OUT/build.log" >&2; exit 1; }
printf '%s  %s\n' "$NATIVE_SDK_SHA256" "$TEMPLATE/.deps/native/ps5-payload-sdk.zip" \
    "$NATIVE_ZLIB_SHA256" "$TEMPLATE/.deps/native/zlib/zlib-1.3.2.tar.gz" | sha256sum -c -
python3 - "$OUT" "$TITLE" "$SERVICE_PATH" <<'PY'
import hashlib
import json
from pathlib import Path
import shutil
import sys

out = Path(sys.argv[1])
source = Path(".local/src/native-app-template/dist") / sys.argv[2]
files = {"eboot.bin", "sce_module/libc.prx", "sce_sys/param.json",
         "sce_sys/icon0.png", "athan-service.elf"}
assert {str(path.relative_to(source)) for path in source.rglob("*") if path.is_file()} == files
assert (source / "eboot.bin").read_bytes()[:4] == bytes.fromhex("4f153d1d")
assert (source / "athan-service.elf").stat().st_size <= 512 * 1024
assert (source / "athan-service.elf").read_bytes() == Path(sys.argv[3]).read_bytes()
param = json.loads((source / "sce_sys/param.json").read_text())
assert param["titleId"] == source.name and param["applicationCategoryType"] == 65536
private = Path(".local/private/console.json")
if private.is_file():
    host = json.loads(private.read_text())["host"].encode()
    assert all(host not in (source / name).read_bytes() for name in files)
app = out / source.name
if app.exists():
    assert {str(path.relative_to(app)) for path in app.rglob("*") if path.is_file()} <= files | {"cities.tsv"}
shutil.copytree(source, app, dirs_exist_ok=True)
shutil.copyfile("data/cities.tsv", app / "cities.tsv")
files.add("cities.tsv")
manifest = {name: hashlib.sha256((app / name).read_bytes()).hexdigest() for name in sorted(files)}
(out / "sha256.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(json.dumps(manifest, indent=2))
PY
