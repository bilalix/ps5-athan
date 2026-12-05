#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
OUT="$ROOT/build/probes/audio-diagnostic"
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -Wall -Wextra -Werror -O1 -g "$ROOT/probes/audio-diagnostic/main.c" -lSceAudioOut -lSceUserService -o "$OUT/audio-diagnostic.elf"
readelf -h -d -s "$OUT/audio-diagnostic.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum audio-diagnostic.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" audio-diagnostic "$OUT/audio-diagnostic.elf" "$ROOT/probes/audio-diagnostic/main.c" "$ROOT/probes/audio-diagnostic/audio_diagnostic_api.h" "$ROOT/probes/audio-tone/audio_api.h" "$ROOT/probes/common/notify.h" "$ROOT/tools/audio-diagnostic-reference.lock" "$ROOT/tools/build-audio-diagnostic.sh"
cat "$OUT/SHA256SUMS"
