/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef ADHAN_PRAYER_SCHEDULER_H
#define ADHAN_PRAYER_SCHEDULER_H

struct offset_change { long long at; int offset; };
struct prayer_zone { const char *name; const struct offset_change *changes; size_t count; };
#include "adhan-timezones.h"

enum { SECONDS_PER_DAY = 86400, LATE_LIMIT = 120 };
struct reminder_ledger {
    unsigned revision;
    long long effective;
    long long claimed[PRAYERS];
};

static const struct prayer_zone *find_zone(const char *name) {
    for (size_t i = 0; i < sizeof(prayer_zones) / sizeof(prayer_zones[0]); ++i)
        if (strcmp(name, prayer_zones[i].name) == 0)
            return &prayer_zones[i];
    return NULL;
}

static int offset_at(const struct prayer_zone *zone, long long utc) {
    size_t index = 0;
    while (index + 1 < zone->count && zone->changes[index + 1].at <= utc)
        ++index;
    return zone->changes[index].offset;
}

static long long due_at(const struct prayer_zone *zone, long long day, const char *time_text) {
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

static bool scheduler_clock_ok(long long now) {
    return now >= ADHAN_TZ_START && now < ADHAN_TZ_END;
}

#include "solar-times.h"

static int ledger_load(struct reminder_ledger *ledger) {
    int fd = open(ADHAN_SETTINGS_PATH "/reminders.v1", O_RDONLY | O_NOFOLLOW | O_NONBLOCK);
    if (fd < 0) {
        fd = open(ADHAN_SETTINGS_PATH "/reminders.v1", O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
        return fd >= 0 && close(fd) == 0 ? 0 : -1;
    }
    struct stat entry;
    char raw[192] = {0};
    bool valid = fstat(fd, &entry) == 0 && S_ISREG(entry.st_mode) &&
        (entry.st_mode & 0777) == 0600 && entry.st_size >= 0 &&
        entry.st_size < (off_t)sizeof(raw);
    ssize_t size = valid && entry.st_size ? read(fd, raw, (size_t)entry.st_size) : 0;
    if (close(fd) != 0 || !valid || size != entry.st_size)
        return -1;
    if (size == 0)
        return 0;
    int used = 0;
    if (sscanf(raw, "%u %lld %lld %lld %lld %lld %lld%n", &ledger->revision, &ledger->effective,
        &ledger->claimed[0], &ledger->claimed[1], &ledger->claimed[2],
        &ledger->claimed[3], &ledger->claimed[4], &used) != 7 || used != size ||
        !scheduler_clock_ok(ledger->effective))
        return -1;
    for (size_t i = 0; i < PRAYERS; ++i)
        if (ledger->claimed[i] < 0 || ledger->claimed[i] > ADHAN_TZ_END / SECONDS_PER_DAY)
            return -1;
    return 0;
}

static int ledger_save(int dir, const struct reminder_ledger *ledger) {
    char wire[192];
    int length = snprintf(wire, sizeof(wire), "%u %lld %lld %lld %lld %lld %lld",
        ledger->revision, ledger->effective, ledger->claimed[0], ledger->claimed[1],
        ledger->claimed[2], ledger->claimed[3], ledger->claimed[4]);
    if (length < 0 || (size_t)length >= sizeof(wire))
        return -1;
    return replace_record(dir, "reminders.tmp", "reminders.v1", wire, (size_t)length);
}

/* Update claims for all due entries. Return the newest eligible prayer, if any. */
static int claim_due(struct reminder_ledger *candidate, const struct settings *settings,
                     const struct prayer_zone *zone, long long now) {
    long long today = (now + offset_at(zone, now)) / SECONDS_PER_DAY;
    long long latest = 0;
    int prayer = -1;
    for (long long day = today - 1; day <= today; ++day) {
        long long times[PRAYERS];
        prayer_day(zone, day, settings, times);
        for (size_t i = 0; i < PRAYERS; ++i) {
            if (!(settings->enabled & (1U << i)) || day <= candidate->claimed[i])
                continue;
            long long due = times[i];
            if (due > candidate->effective && due <= now) {
                candidate->claimed[i] = day;
                if (due > latest && now - due <= LATE_LIMIT) {
                    latest = due;
                    prayer = (int)i;
                }
            }
        }
    }
    return prayer;
}

static int next_reminder(const struct reminder_ledger *ledger, const struct settings *settings,
                         const struct prayer_zone *zone, long long now, long long *next) {
    long long today = (now + offset_at(zone, now)) / SECONDS_PER_DAY;
    int prayer = -1;
    *next = 0;
    for (long long day = today; day <= today + 2; ++day) {
        long long times[PRAYERS];
        prayer_day(zone, day, settings, times);
        for (size_t i = 0; i < PRAYERS; ++i) {
            if (!(settings->enabled & (1U << i)) || day <= ledger->claimed[i])
                continue;
            long long due = times[i];
            if (due > now && (!*next || due < *next)) {
                *next = due;
                prayer = (int)i;
            }
        }
    }
    return prayer;
}
#endif
