#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$ROOT"
source tools/native-app.lock
source tools/env.sh
TEMPLATE="$ROOT/.local/src/native-app-template"
LLVM_BIN="$ROOT/.local/llvm/usr/lib/llvm-18/bin"
SERVICE_MODE=media-service
SERVICE_PATH=build/probes/toast-media-service/toast.elf
case "${1:-probe}" in
    probe) TITLE=PPSA97942; NAME='PS5 Athan Launch Probe'; SUFFIX=ATHANLAUNCHPROBE; OUT="$ROOT/build/media-launcher" ;;
    installer) TITLE=PPSA97943; NAME='Adhan'; SUFFIX=ADHANINSTALL0001; OUT="$ROOT/build/adhan-title" ;;
    scheduler)
        TITLE=PPSA97943; NAME='Adhan'; SUFFIX=ADHANINSTALL0001; OUT="$ROOT/build/adhan-schedule-title"
        SERVICE_MODE=schedule-preview
        SERVICE_PATH=build/probes/adhan-schedule-preview/toast.elf
        ;;
    service|browser|quiet-browser|menu-overlay)
        TITLE=PPSA97943; NAME='Adhan'; SUFFIX=ADHANINSTALL0001; OUT="$ROOT/build/adhan-service-title"
        SERVICE_MODE=adhan-service
        SERVICE_PATH=build/probes/adhan-service/toast.elf
        if [[ $1 == browser ]]; then OUT="$ROOT/build/adhan-browser-title"; fi
        if [[ $1 == quiet-browser ]]; then OUT="$ROOT/build/adhan-quiet-browser-title"; fi
        if [[ $1 == menu-overlay ]]; then OUT="$ROOT/build/adhan-menu-overlay-title"; fi
        ;;
    *) printf 'Usage: %s [probe|installer|scheduler|service|browser|quiet-browser|menu-overlay]\n' "$0" >&2; exit 2 ;;
esac
[[ $(git -C "$TEMPLATE" rev-parse HEAD) == "$NATIVE_TEMPLATE_REV" ]]
git -C "$TEMPLATE" diff --quiet HEAD --
export PATH="$LLVM_BIN:$ROOT/.local/native-host/usr/bin:$PATH"
export CXX="$LLVM_BIN/clang++" PS5_CLANG="$LLVM_BIN/clang"
export USE_CCACHE=0 BUILD_JOBS=2
mkdir -p "$OUT"
bash tools/build-toast.sh "$SERVICE_MODE"
python3 tools/stage-native-audio.py
python3 - "$TITLE" "$NAME" "$SUFFIX" "$SERVICE_PATH" "$SERVICE_MODE" "${1:-probe}" <<'PY'
import json
from pathlib import Path
import shutil
import sys

template = Path(".local/src/native-app-template")
stage = template / "athan_launcher_inputs"
for name in ("src", "sce_sys"):
    (stage / name).mkdir(parents=True, exist_ok=True)
shutil.copyfile("probes/toast/media-launcher.cpp", stage / "src/main.cpp")
if sys.argv[5] in ("schedule-preview", "adhan-service"):
    main = stage / "src/main.cpp"
    mode = "SERVICE" if sys.argv[5] == "adhan-service" else "SCHEDULE"
    browser = "#define ADHAN_BROWSER_LAUNCHER 1\n" if sys.argv[6] in ("browser", "quiet-browser", "menu-overlay") else ""
    if sys.argv[6] in ("quiet-browser", "menu-overlay"):
        browser += "#define ADHAN_QUIET_LAUNCHER 1\n"
    if sys.argv[6] == "menu-overlay":
        browser += "#define ADHAN_MENU_OVERLAY 1\n"
    main.write_text(f"#define ADHAN_{mode}_LAUNCHER 1\n" + browser + main.read_text())
for name in ("demo_renderer.cpp", "demo_renderer.hpp", "frame_submission.hpp"):
    shutil.copyfile(template / "src" / name, stage / "src" / name)
shutil.copyfile(template / "probe_inputs/sce_sys/icon0.png", stage / "sce_sys/icon0.png")
shutil.copyfile(sys.argv[4], stage / "athan-service.elf")
param = json.loads((template / "probe_inputs/sce_sys/param.json").read_text())
title, name, suffix = sys.argv[1:4]
param.update(titleId=title, conceptId=title[4:], contentId=f"UP9000-{title}_00-{suffix}")
param["localizedParameters"]["en-US"]["titleName"] = name
(stage / "sce_sys/param.json").write_text(json.dumps(param, indent=2) + "\n")
PY
if [[ $TITLE == PPSA97943 ]]; then
    python3 tools/draw-adhan-icon.py "$TEMPLATE/athan_launcher_inputs/sce_sys/icon0.png"
fi
make -C "$TEMPLATE" APP_SOURCE_DIR=athan_launcher_inputs/src \
    APP_PARAM=athan_launcher_inputs/sce_sys/param.json APP_SCE_SYS=athan_launcher_inputs/sce_sys \
    APP_ASSETS= APP_LAPY_HELPER=0 APP_ROOT_FILES=athan_launcher_inputs/athan-service.elf APP_RUNTIME_MODULES= \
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
if out.name == "adhan-menu-overlay-title":
    shutil.copyfile("tools/cities.tsv", source / "cities.tsv")
    files.add("cities.tsv")
app = out / source.name
if app.exists():
    assert {str(path.relative_to(app)) for path in app.rglob("*") if path.is_file()} <= files
shutil.copytree(source, app, dirs_exist_ok=True)
manifest = {name: hashlib.sha256((app / name).read_bytes()).hexdigest() for name in sorted(files)}
(out / "sha256.json").write_text(json.dumps(manifest, indent=2) + "\n")
print(json.dumps(manifest, indent=2))
PY
