/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "scheduler.h"
#include <fcntl.h>
#include <stdio.h>
#include <sys/stat.h>
#include <unistd.h>
#include "calculator.h"

int ledger_load(struct reminder_ledger *ledger) {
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
        if (ledger->claimed[i] < 0 || ledger->claimed[i] > last_supported_day())
            return -1;
    return 0;
}

int ledger_save(int dir, const struct reminder_ledger *ledger) {
    char wire[192];
    int length = snprintf(wire, sizeof(wire), "%u %lld %lld %lld %lld %lld %lld",
        ledger->revision, ledger->effective, ledger->claimed[0], ledger->claimed[1],
        ledger->claimed[2], ledger->claimed[3], ledger->claimed[4]);
    if (length < 0 || (size_t)length >= sizeof(wire))
        return -1;
    return replace_record(dir, "reminders.tmp", "reminders.v1", wire, (size_t)length);
}

/* Update claims for all due entries. Return the newest eligible prayer, if any. */
int claim_due(struct reminder_ledger *candidate, const struct settings *settings,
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

int next_reminder(const struct reminder_ledger *ledger, const struct settings *settings,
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
