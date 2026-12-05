#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
OUT="$ROOT/build/probes/hello_world"
mkdir -p "$OUT"
# Copy the pinned upstream sample without modifying its source or Makefile.
cp "$ROOT/.local/src/sdk/samples/hello_world/"{main.c,Makefile} "$OUT/"
make -C "$OUT" clean all | tee "$OUT/build.log"
readelf -h -l -d -s "$OUT/hello_world.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum hello_world.elf > SHA256SUMS)
python3 "$ROOT/tools/record-build.py" "$ROOT"
cat "$OUT/SHA256SUMS"
