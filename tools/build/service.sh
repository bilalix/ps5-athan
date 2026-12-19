#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/../.." && pwd)
cd "$ROOT"
source tools/toolchain.lock
source tools/env.sh
[[ $(git -C .local/src/sdk rev-parse HEAD) == "$SDK_REV" ]]
git -C .local/src/sdk diff --quiet HEAD --
OUT=build/service
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L \
    -D__BSD_VISIBLE=1 -DATHAN_PS5 -Wall -Wextra -Werror -O1 -g0 \
    -Ibuild/web -Ibuild/generated src/service/*.c src/prayer/*.c src/location/*.c -lSceNotification -o "$OUT/athan-service.elf"
readelf -h -d -s "$OUT/athan-service.elf" > "$OUT/elf-inspection.txt"
python3 tools/build/manifest.py service "$OUT/athan-service.elf" \
    src/service/* src/location/* src/prayer/* src/platform/ps5/* \
    tools/build/{service.sh,bundle.py} tools/data/*.py data/* build/generated/*.h build/web/index.html
