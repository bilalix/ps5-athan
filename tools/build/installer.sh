#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
cd "$ROOT"
source tools/toolchain.lock
source tools/env.sh
[[ $(git -C .local/src/sdk rev-parse HEAD) == "$SDK_REV" ]]
git -C .local/src/sdk diff --quiet HEAD --
OUT="$ROOT/build/installer"
mkdir -p "$OUT"
python3 tools/build/embed.py "$OUT/title-data.S" build/title/PPSA97943
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L \
    -Wall -Wextra -Werror -O2 src/installer/main.c "$OUT/title-data.S" \
    -lSceNotification -o "$OUT/Adhan.elf"
readelf -h -d -s "$OUT/Adhan.elf" > "$OUT/elf-inspection.txt"
python3 tools/build/manifest.py installer "$OUT/Adhan.elf" \
    src/installer/main.c src/platform/ps5/notifications.h tools/build/{installer.sh,embed.py} \
    build/title/sha256.json build/service/build-manifest.json tools/native-app.lock \
    src/launcher/main.cpp assets/* tools/build/launcher.sh "$OUT/title-data.S" VERSION
(cd "$OUT" && sha256sum Adhan.elf > SHA256SUMS && cat SHA256SUMS)
