/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef ADHAN_SETTINGS_STORE_H
#define ADHAN_SETTINGS_STORE_H

#include <fcntl.h>
#include <limits.h>
#include <sys/stat.h>

#ifndef ADHAN_SETTINGS_PATH
#define ADHAN_SETTINGS_PATH "/data/adhan-settings"
#endif
#define ADHAN_SETTINGS_FILE "settings.v1"

enum { PRAYERS = 5, SETTINGS_MAX = 256 };
static const char *const prayer_names[PRAYERS] = {"fajr", "dhuhr", "asr", "maghrib", "isha"};
struct settings {
    unsigned revision;
    char timezone[65];
    unsigned enabled;
    char times[PRAYERS][6];
#ifdef ADHAN_NATIVE_SCHEDULER
    bool automatic, angle_adjustment;
    unsigned method, asr;
    double latitude, longitude;
    char city[16];
#endif
};

static bool digit(char c) { return c >= '0' && c <= '9'; }

static bool valid_zone(const char *zone) {
    size_t length = strlen(zone);
    if (length == 0 || length > 64)
        return false;
    for (const char *c = zone; *c; ++c)
        if (!((*c >= 'A' && *c <= 'Z') || (*c >= 'a' && *c <= 'z') ||
              digit(*c) || *c == '/' || *c == '_' || *c == '+' || *c == '-'))
            return false;
    return true;
}

#ifdef ADHAN_NATIVE_SCHEDULER
static const char *const calculation_methods[] = {"mwl", "isna", "karachi"};

static bool coordinate(const char *text, double limit, double *value) {
    char *end;
    if (!*text || strspn(text, "-+0123456789.eE") != strlen(text))
        return false;
    errno = 0;
    double result = strtod(text, &end);
    if (errno || *end || !(result >= -limit && result <= limit))
        return false;
    *value = result;
    return true;
}

#include "adhan-cities.h"
#ifdef ADHAN_LONG_RUNNING
#include "city-search.h"
#endif

static bool parse_calculation(char *const *fields, struct settings *candidate) {
    size_t city = 0, method = 0;
    const size_t city_count = sizeof(cities) / sizeof(cities[0]);
    while (city < city_count && strcmp(fields[0], cities[city].id) != 0)
        ++city;
    while (method < 3 && strcmp(fields[3], calculation_methods[method]) != 0)
        ++method;
    if (method == 3 ||
        (!coordinate(fields[1], 90, &candidate->latitude) ||
         !coordinate(fields[2], 180, &candidate->longitude)) ||
        (strcmp(fields[4], "1") != 0 && strcmp(fields[4], "2") != 0) ||
        (strcmp(fields[5], "none") != 0 && strcmp(fields[5], "angle") != 0))
        return false;
    if (city < city_count) {
        candidate->latitude = cities[city].latitude;
        candidate->longitude = cities[city].longitude;
        strcpy(candidate->timezone, cities[city].zone);
    }
    else if (strcmp(fields[0], "custom") != 0) {
#ifdef ADHAN_LONG_RUNNING
        if (!catalog_location(fields[0], candidate))
#endif
            return false;
    }
    candidate->automatic = true;
    candidate->angle_adjustment = strcmp(fields[5], "angle") == 0;
    candidate->method = (unsigned)method;
    candidate->asr = (unsigned)(fields[4][0] - '0');
    strcpy(candidate->city, fields[0]);
    return true;
}
#endif

static bool parse_settings(char *wire, struct settings *out) {
    enum { MANUAL_FIELDS = 3 + PRAYERS, AUTO_FIELDS = MANUAL_FIELDS + 6 };
    char *fields[AUTO_FIELDS];
    size_t count = 0;
    for (;;) {
        if (count == AUTO_FIELDS)
            return false;
        fields[count++] = wire;
        char *end = strchr(wire, '|');
        if (!end)
            break;
        *end = '\0';
        wire = end + 1;
    }
#ifdef ADHAN_NATIVE_SCHEDULER
    if (count != MANUAL_FIELDS && count != AUTO_FIELDS)
#else
    if (count != MANUAL_FIELDS)
#endif
        return false;
    if (!*fields[0] || strspn(fields[0], "0123456789") != strlen(fields[0]) ||
        !*fields[2] || strspn(fields[2], "0123456789") != strlen(fields[2]) ||
        (*fields[1] && !valid_zone(fields[1])))
        return false;
    errno = 0;
    unsigned long revision = strtoul(fields[0], NULL, 10);
    unsigned long enabled = strtoul(fields[2], NULL, 10);
    if (errno != 0 || revision >= UINT_MAX || enabled >= 1U << PRAYERS)
        return false;
    if (!*fields[1]) {
        if (count != MANUAL_FIELDS || enabled)
            return false;
        for (size_t i = 0; i < PRAYERS; ++i)
            if (*fields[3 + i])
                return false;
    }
    struct settings candidate = {.revision = (unsigned)revision, .enabled = (unsigned)enabled};
    strcpy(candidate.timezone, fields[1]);
    bool automatic = false;
#ifdef ADHAN_NATIVE_SCHEDULER
    automatic = count == AUTO_FIELDS;
    if (automatic && !parse_calculation(fields + MANUAL_FIELDS, &candidate))
        return false;
#endif
    for (size_t i = 0; i < PRAYERS; ++i) {
        const char *time = fields[3 + i];
        if (!*time && (automatic || !(enabled & (1U << i))))
            continue;
        if (strlen(time) != 5 || !digit(time[0]) || !digit(time[1]) ||
            time[0] > '2' || (time[0] == '2' && time[1] > '3') ||
            time[2] != ':' || time[3] < '0' || time[3] > '5' || !digit(time[4]))
            return false;
        strcpy(candidate.times[i], time);
    }
    *out = candidate;
    return true;
}

static int settings_load(int dir, struct settings *state) {
    int fd = open(ADHAN_SETTINGS_PATH "/" ADHAN_SETTINGS_FILE, O_RDONLY | O_NONBLOCK | O_NOFOLLOW);
    if (fd < 0) {
        /* The console can report EPERM for a missing file. Exclusive create
         * distinguishes first setup from an inaccessible existing file. */
        fd = open(ADHAN_SETTINGS_PATH "/" ADHAN_SETTINGS_FILE, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
        if (fd < 0)
            return -1;
        bool flushed = fsync(fd) == 0;
        return close(fd) == 0 && flushed && fsync(dir) == 0 ? 0 : -1;
    }
    struct stat st;
    char wire[SETTINGS_MAX];
    bool ok = fstat(fd, &st) == 0 && S_ISREG(st.st_mode) && (st.st_mode & 0777) == 0600 &&
        st.st_size >= 0 && st.st_size < (off_t)sizeof(wire);
    size_t used = 0;
    while (ok && used < (size_t)st.st_size) {
        ssize_t count = read(fd, wire + used, (size_t)st.st_size - used);
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            ok = false;
        else
            used += (size_t)count;
    }
    if (close(fd) != 0 || !ok || memchr(wire, '\0', used))
        return -1;
    if (used == 0)
        return 0;
    wire[used] = '\0';
    return parse_settings(wire, state) ? 0 : -1;
}

static int replace_record(int dir, const char *temporary, const char *target,
                          const char *wire, size_t length) {
    int fd = openat(dir, temporary, O_WRONLY | O_CREAT | O_EXCL | O_NOFOLLOW, 0600);
    if (fd < 0)
        return -1;
    size_t offset = 0;
    while (offset < length) {
        ssize_t count = write(fd, wire + offset, length - offset);
        if (count < 0 && errno == EINTR)
            continue;
        if (count <= 0)
            break;
        offset += (size_t)count;
    }
    bool ok = offset == length && fsync(fd) == 0;
    if (close(fd) != 0)
        ok = false;
    if (!ok || renameat(dir, temporary, dir, target) != 0) {
        (void)unlinkat(dir, temporary, 0);
        return -1;
    }
    return fsync(dir) == 0 ? 0 : 1;
}

static int settings_save(int dir, const struct settings *state) {
    char wire[SETTINGS_MAX];
    int length = snprintf(wire, sizeof(wire), "%u|%s|%u|%s|%s|%s|%s|%s",
        state->revision, state->timezone, state->enabled, state->times[0], state->times[1],
        state->times[2], state->times[3], state->times[4]);
    if (length <= 0 || (size_t)length >= sizeof(wire))
        return -1;
#ifdef ADHAN_NATIVE_SCHEDULER
    if (state->automatic) {
        int extra = snprintf(wire + length, sizeof(wire) - (size_t)length, "|%s|%.8f|%.8f|%s|%u|%s",
            state->city, state->latitude, state->longitude, calculation_methods[state->method],
            state->asr, state->angle_adjustment ? "angle" : "none");
        if (extra <= 0 || (size_t)extra >= sizeof(wire) - (size_t)length)
            return -1;
        length += extra;
    }
#endif
    return replace_record(dir, "settings.tmp", ADHAN_SETTINGS_FILE, wire, (size_t)length);
}
#endif
