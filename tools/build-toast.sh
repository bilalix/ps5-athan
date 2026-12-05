#!/usr/bin/env bash
set -euo pipefail
ROOT=$(cd -- "$(dirname -- "${BASH_SOURCE[0]}")/.." && pwd)
source "$ROOT/tools/toolchain.lock"
source "$ROOT/tools/env.sh"
[[ $(git -C "$ROOT/.local/src/sdk" rev-parse HEAD) == "$SDK_REV" ]]
git -C "$ROOT/.local/src/sdk" diff --quiet HEAD --
NAME=toast
SOURCE="$ROOT/probes/toast/main.c"
FLAGS=()
case "${1:-}" in
    "") ;;
    1|2|3)
        NAME="toast-single-$1"
        FLAGS+=("-DATHAN_SINGLE_TOAST=\"$1\"")
        ;;
    scheduled)
        NAME=toast-scheduled
        SOURCE="$ROOT/probes/toast/scheduled.c"
        ;;
    http-preview|media-service)
        NAME="toast-$1"
        SOURCE="$ROOT/probes/toast/http-preview.c"
        FLAGS+=(-D__BSD_VISIBLE=1 -DATHAN_PS5)
        if [[ $1 == media-service ]]; then FLAGS+=(-DATHAN_HTTP_PORT=18080); fi
        ;;
    *) printf 'Usage: %s [1|2|3|scheduled|http-preview|media-service]\n' "$0" >&2; exit 2 ;;
esac
OUT="$ROOT/build/probes/$NAME"
mkdir -p "$OUT"
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -O1 -g "${FLAGS[@]}" "$SOURCE" -lSceNotification -o "$OUT/toast.elf"
readelf -h -d -s "$OUT/toast.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum toast.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" "$NAME" "$OUT/toast.elf" "$SOURCE" "$ROOT/probes/common/toast.h" "$ROOT/tools/build-toast.sh"
cat "$OUT/SHA256SUMS"
