#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
OUT="$ROOT/build/probes/audio-tone"
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -Wall -Wextra -Werror -O1 -g "$ROOT/probes/audio-tone/main.c" -lSceAudioOut -o "$OUT/audio-tone.elf"
readelf -h -d -s "$OUT/audio-tone.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum audio-tone.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" audio-tone "$OUT/audio-tone.elf" "$ROOT/probes/audio-tone/main.c" "$ROOT/probes/audio-tone/audio_api.h" "$ROOT/probes/common/notify.h" "$ROOT/tools/audio-reference.lock" "$ROOT/tools/build-audio-tone.sh"
cat "$OUT/SHA256SUMS"
