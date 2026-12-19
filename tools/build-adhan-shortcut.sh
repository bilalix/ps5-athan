#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
cd "$ROOT"
source tools/toolchain.lock
source tools/env.sh
[[ $(git -C .local/src/sdk rev-parse HEAD) == "$SDK_REV" ]]
git -C .local/src/sdk diff --quiet HEAD --
OUT=build/adhan-shortcut
mkdir -p "$OUT"
python3 tools/draw-adhan-icon.py "$OUT/icon0.png"
cat > "$OUT/param.json" <<'JSON'
{
  "applicationCategoryType": 65536,
  "titleId": "ADHN97943",
  "deeplinkUri": "http://127.0.0.1:18080/",
  "localizedParameters": {
    "defaultLanguage": "en-US",
    "en-US": {"titleName": "Adhan Browser Test"}
  }
}
JSON
cat > "$OUT/title-data.S" <<'ASM'
.section .rodata
.global icon_start, icon_end, metadata_start, metadata_end
icon_start:
.incbin "build/adhan-shortcut/icon0.png"
icon_end:
metadata_start:
.incbin "build/adhan-shortcut/param.json"
metadata_end:
.section .note.GNU-stack,"",@progbits
ASM
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L \
    -DADHAN_WEB_SHORTCUT '-DADHAN_HOME="/user/app"' -Wall -Wextra -Werror -O2 \
    probes/toast/install-media.c "$OUT/title-data.S" -o "$OUT/AdhanBrowserTest.elf"
python3 tools/record-probe-build.py adhan-shortcut "$OUT/AdhanBrowserTest.elf" \
    probes/toast/install-media.c tools/build-adhan-shortcut.sh tools/draw-adhan-icon.py \
    "$OUT/param.json" "$OUT/icon0.png" "$OUT/title-data.S"
sha256sum "$OUT/AdhanBrowserTest.elf"
