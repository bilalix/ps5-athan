#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
PID=${1:?Supply the PID captured from the heartbeat startup line}
[[ "$PID" =~ ^[0-9]+$ && ${#PID} -le 7 && "$PID" -gt 1 ]]
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
OUT="$ROOT/build/probes/process-observer-$PID"
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -DHEARTBEAT_PID="$PID" -Wall -Wextra -Werror -O1 -g "$ROOT/probes/process-observer/main.c" -o "$OUT/process-observer.elf"
readelf -h -d -s "$OUT/process-observer.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum process-observer.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" "process-observer-$PID" "$OUT/process-observer.elf" "$ROOT/probes/process-observer/main.c" "$ROOT/tools/build-observer.sh"
cat "$OUT/SHA256SUMS"
