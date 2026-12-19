#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$ROOT"
source tools/toolchain.lock
source tools/env.sh
[[ $(git -C .local/src/sdk rev-parse HEAD) == "$SDK_REV" ]]
git -C .local/src/sdk diff --quiet HEAD --
bash tools/build-media-launcher.sh menu-overlay
OUT="$ROOT/build/adhan-installer"
mkdir -p "$OUT"
python3 - "$OUT/title-data.S" <<'PY'
from pathlib import Path
import sys

app = Path("build/adhan-menu-overlay-title/PPSA97943")
files = {
    "launcher": "eboot.bin", "service": "athan-service.elf", "catalog": "cities.tsv",
    "runtime": "sce_module/libc.prx", "icon": "sce_sys/icon0.png",
    "metadata": "sce_sys/param.json",
}
lines = [".section .rodata"]
for symbol, path in files.items():
    lines.extend((
        f".global {symbol}_start, {symbol}_end",
        f"{symbol}_start:",
        f'.incbin "{app / path}"',
        f"{symbol}_end:",
    ))
lines.append('.section .note.GNU-stack,"",@progbits')
Path(sys.argv[1]).write_text("\n".join(lines) + "\n")
PY
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L \
    -Wall -Wextra -Werror -O2 probes/toast/install-media.c "$OUT/title-data.S" \
    -lSceNotification -o "$OUT/Adhan.elf"
readelf -h -d -s "$OUT/Adhan.elf" > "$OUT/elf-inspection.txt"
python3 tools/record-probe-build.py adhan-installer "$OUT/Adhan.elf" \
    probes/toast/install-media.c probes/common/toast.h probes/toast/media-launcher.cpp \
    probes/toast/http-preview.c tools/build-adhan-installer.sh tools/build-media-launcher.sh \
    tools/build-toast.sh tools/stage-native-audio.py tools/draw-adhan-icon.py tools/native-app.lock \
    tools/cities.tsv build/adhan-menu-overlay-title/sha256.json \
    build/adhan-menu-overlay-title/PPSA97943/eboot.bin build/adhan-menu-overlay-title/PPSA97943/athan-service.elf \
    build/adhan-menu-overlay-title/PPSA97943/sce_module/libc.prx build/adhan-menu-overlay-title/PPSA97943/sce_sys/icon0.png \
    build/adhan-menu-overlay-title/PPSA97943/sce_sys/param.json "$OUT/title-data.S"
(cd "$OUT" && sha256sum Adhan.elf > SHA256SUMS && cat SHA256SUMS)
