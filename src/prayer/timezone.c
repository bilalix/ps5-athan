/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "timezone.h"
#include <string.h>

struct offset_change { long long at; int offset; };
struct prayer_zone { const char *name; const struct offset_change *changes; size_t count; };
#include "adhan-timezones.h"



const struct prayer_zone *find_zone(const char *name) {
    for (size_t i = 0; i < sizeof(prayer_zones) / sizeof(prayer_zones[0]); ++i)
        if (strcmp(name, prayer_zones[i].name) == 0)
            return &prayer_zones[i];
    return NULL;
}

int offset_at(const struct prayer_zone *zone, long long utc) {
    size_t index = 0;
    while (index + 1 < zone->count && zone->changes[index + 1].at <= utc)
        ++index;
    return zone->changes[index].offset;
}

long long due_at(const struct prayer_zone *zone, long long day, const char *time_text) {
    long long wall = day * SECONDS_PER_DAY +
        ((time_text[0] - '0') * 10 + time_text[1] - '0') * 3600 +
        ((time_text[3] - '0') * 10 + time_text[4] - '0') * 60;
    long long earliest = 0;
    for (size_t i = 0; i < zone->count; ++i) {
        long long utc = wall - zone->changes[i].offset;
        long long until = i + 1 < zone->count ? zone->changes[i + 1].at : ADHAN_TZ_END;
        if (utc >= zone->changes[i].at && utc < until && (!earliest || utc < earliest))
            earliest = utc;
    }
    return earliest;
}

bool scheduler_clock_ok(long long now) {
    return now >= ADHAN_TZ_START && now < ADHAN_TZ_END;
}


long long last_supported_day(void) {
    return ADHAN_TZ_END / SECONDS_PER_DAY;
}
