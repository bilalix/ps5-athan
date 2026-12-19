"""Generate bounded IANA offset transitions for the native settings service."""
from datetime import UTC, datetime, timedelta
from pathlib import Path
import sys
from zoneinfo import ZoneInfo, available_timezones

START = datetime(2025, 1, 1, tzinfo=UTC)
END = datetime(2041, 1, 1, tzinfo=UTC)
DAY = timedelta(hours=12)


def offset(instant, zone):
    return int(instant.astimezone(zone).utcoffset().total_seconds())


def transitions(zone):
    before = START
    previous = offset(before, zone)
    entries = [(int(before.timestamp()), previous)]
    while before < END:
        after = before + DAY
        current = offset(after, zone)
        if current != previous:
            low, high = int(before.timestamp()), int(after.timestamp())
            while high - low > 1:
                middle = (low + high) // 2
                if offset(datetime.fromtimestamp(middle, UTC), zone) == previous:
                    low = middle
                else:
                    high = middle
            entries.append((high, current))
        before, previous = after, current
    return tuple(entries)


def main():
    lines = ["/* Generated from the build host's IANA timezone data. */",
             f"#define ADHAN_TZ_START {int(START.timestamp())}LL",
             f"#define ADHAN_TZ_END {int(END.timestamp())}LL"]
    groups = {}
    zones = []
    for name in sorted(available_timezones()):
        entries = transitions(ZoneInfo(name))
        if entries not in groups:
            symbol = f"zone_offsets_{len(groups)}"
            groups[entries] = symbol
            lines.append(f"static const struct offset_change {symbol}[] = {{")
            lines.extend(f"    {{{instant}LL, {seconds}}}," for instant, seconds in entries)
            lines.append("};")
        zones.append((name, groups[entries], len(entries)))
    lines.append("static const struct prayer_zone prayer_zones[] = {")
    lines.extend(f'    {{"{name}", {symbol}, {count}}},' for name, symbol, count in zones)
    lines.append("};")
    Path(sys.argv[1]).write_text("\n".join(lines) + "\n")


if __name__ == "__main__":
    main()
