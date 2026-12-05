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

enum { PRAYERS = 5, SETTINGS_MAX = 160 };
static const char *const prayer_names[PRAYERS] = {"fajr", "dhuhr", "asr", "maghrib", "isha"};
struct settings {
    unsigned revision;
    char timezone[65];
    unsigned enabled;
    char times[PRAYERS][6];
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

static bool parse_settings(char *wire, struct settings *out) {
    char *fields[3 + PRAYERS];
    for (size_t i = 0; i < sizeof(fields) / sizeof(fields[0]); ++i) {
        fields[i] = wire;
        char *end = strchr(wire, '|');
        if (i == 2 + PRAYERS) {
            if (end)
                return false;
        } else {
            if (!end)
                return false;
            *end = '\0';
            wire = end + 1;
        }
    }
    if (!*fields[0] || strspn(fields[0], "0123456789") != strlen(fields[0]) ||
        !*fields[2] || strspn(fields[2], "0123456789") != strlen(fields[2]) ||
        !valid_zone(fields[1]))
        return false;
    errno = 0;
    unsigned long revision = strtoul(fields[0], NULL, 10);
    unsigned long enabled = strtoul(fields[2], NULL, 10);
    if (errno != 0 || revision >= UINT_MAX || enabled >= 1U << PRAYERS)
        return false;
    struct settings candidate = {.revision = (unsigned)revision, .enabled = (unsigned)enabled};
    strcpy(candidate.timezone, fields[1]);
    for (size_t i = 0; i < PRAYERS; ++i) {
        const char *time = fields[3 + i];
        if (!*time && !(enabled & (1U << i)))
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
    return replace_record(dir, "settings.tmp", ADHAN_SETTINGS_FILE, wire, (size_t)length);
}
#endif
