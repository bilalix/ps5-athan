#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
OUT="$ROOT/build/probes/audio-focus"
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -Wall -Wextra -Werror -O1 -g "$ROOT/probes/audio-focus/main.c" -lSceAudioOut -o "$OUT/audio-focus.elf"
readelf -h -d -s "$OUT/audio-focus.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum audio-focus.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" audio-focus "$OUT/audio-focus.elf" "$ROOT/probes/audio-focus/main.c" "$ROOT/probes/audio-diagnostic/audio_diagnostic_api.h" "$ROOT/probes/audio-tone/audio_api.h" "$ROOT/probes/common/notify.h" "$ROOT/tools/audio-diagnostic-reference.lock" "$ROOT/tools/build-audio-focus.sh"
cat "$OUT/SHA256SUMS"
