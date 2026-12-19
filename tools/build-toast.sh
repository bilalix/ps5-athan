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
EXTRA_INPUTS=()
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
    storage-write|storage-read)
        NAME="adhan-$1"
        SOURCE="$ROOT/probes/toast/storage-probe.c"
        if [[ $1 == storage-read ]]; then FLAGS+=(-DADHAN_STORAGE_READ); fi
        ;;
    settings-preview|schedule-preview|automatic-preview|adhan-service)
        NAME="adhan-$1"
        if [[ $1 == adhan-service ]]; then NAME=adhan-service; fi
        SOURCE="$ROOT/probes/toast/http-preview.c"
        FLAGS+=(-D__BSD_VISIBLE=1 -DATHAN_PS5 -DADHAN_SETTINGS_PREVIEW)
        if [[ $1 == automatic-preview ]]; then
            FLAGS+=(-DATHAN_HTTP_PORT=18081)
        else
            FLAGS+=(-DATHAN_HTTP_PORT=18080)
        fi
        EXTRA_INPUTS+=("$ROOT/tools/prayer-preview.html" "$ROOT/probes/toast/settings-store.h")
        if [[ $1 != settings-preview ]]; then
            FLAGS+=(-DADHAN_NATIVE_SCHEDULER)
            EXTRA_INPUTS+=("$ROOT/probes/toast/prayer-scheduler.h" "$ROOT/probes/toast/solar-times.h" "$ROOT/tools/build-adhan-timezones.py")
        fi
        if [[ $1 == adhan-service ]]; then FLAGS+=(-DADHAN_LONG_RUNNING -g0); fi
        if [[ $1 == automatic-preview ]]; then
            FLAGS+=(-DADHAN_AUTO_PREVIEW '-DADHAN_SETTINGS_PATH="/data/adhan-auto-preview"')
        fi
        ;;
    *) printf 'Usage: %s [1|2|3|scheduled|http-preview|media-service|storage-write|storage-read|settings-preview|schedule-preview|automatic-preview|adhan-service]\n' "$0" >&2; exit 2 ;;
esac
OUT="$ROOT/build/probes/$NAME"
mkdir -p "$OUT"
if [[ $NAME == adhan-settings-preview || $NAME == adhan-schedule-preview || $NAME == adhan-automatic-preview || $NAME == adhan-service ]]; then
    python3 - "$ROOT/tools/prayer-preview.html" "$OUT/adhan-page.h" <<'PY'
import sys
from pathlib import Path

page = Path(sys.argv[1]).read_bytes()
lines = [", ".join(str(value) for value in page[i:i + 24]) for i in range(0, len(page), 24)]
Path(sys.argv[2]).write_text("static const char page[] = {\n" + ",\n".join(lines) + ",\n0\n};\n")
PY
    FLAGS+=("-I$OUT")
fi
if [[ $NAME == adhan-schedule-preview || $NAME == adhan-automatic-preview || $NAME == adhan-service ]]; then
    python3 "$ROOT/tools/build-adhan-timezones.py" "$OUT/adhan-timezones.h"
    python3 "$ROOT/tools/build-adhan-cities.py" "$ROOT/tools/adhan-cities.json" "$OUT/adhan-cities.h"
    EXTRA_INPUTS+=("$OUT/adhan-timezones.h" "$OUT/adhan-cities.h"
        "$ROOT/tools/build-adhan-cities.py" "$ROOT/tools/adhan-cities.json" "$ROOT/tools/cities.tsv" "$ROOT/probes/toast/city-search.h")
fi
"$PS5_PAYLOAD_SDK/bin/prospero-clang" -std=c11 -D_POSIX_C_SOURCE=200809L -Wall -Wextra -Werror -O1 -g "${FLAGS[@]}" "$SOURCE" -lSceNotification -o "$OUT/toast.elf"
readelf -h -d -s "$OUT/toast.elf" > "$OUT/elf-inspection.txt"
(cd "$OUT" && sha256sum toast.elf > SHA256SUMS)
python3 "$ROOT/tools/record-probe-build.py" "$NAME" "$OUT/toast.elf" "$SOURCE" "$ROOT/probes/common/toast.h" "$ROOT/tools/build-toast.sh" "${EXTRA_INPUTS[@]}"
cat "$OUT/SHA256SUMS"
