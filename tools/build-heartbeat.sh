#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
OUT="$ROOT/build/probes/heartbeat"
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -O1 -g "$ROOT/probes/heartbeat/main.c" -o "$OUT/heartbeat.elf"
readelf -h -d -s "$OUT/heartbeat.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum heartbeat.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" heartbeat "$OUT/heartbeat.elf" "$ROOT/probes/heartbeat/main.c" "$ROOT/probes/common/notify.h" "$ROOT/tools/build-heartbeat.sh"
cat "$OUT/SHA256SUMS"
