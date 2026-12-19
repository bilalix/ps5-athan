/* SPDX-License-Identifier: GPL-3.0-or-later */
#include "city_search.h"
#include "catalog-info.h"
#include <fcntl.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/stat.h>
#include <unistd.h>

#ifndef ADHAN_CITY_PATH
#define ADHAN_CITY_PATH "/data/homebrew/PPSA97943/cities.tsv"
#endif
/* Keep one bounded copy for the lifetime of the service. Only the search
 * column and row starts are indexed. Disk reads never occur while typing. */
struct city_row { char *line, *key; };
static struct city_row *catalog;

bool load_catalog(void) {
    int fd = open(ADHAN_CITY_PATH, O_RDONLY | O_NOFOLLOW);
    if (fd < 0)
        return false;
    struct stat st;
    bool ok = fstat(fd, &st) == 0 && S_ISREG(st.st_mode) && st.st_size == CITY_BYTES;
    char *data = ok ? malloc(CITY_BYTES + 1) : NULL;
    size_t used = 0;
    while (data && used < CITY_BYTES) {
        ssize_t n = read(fd, data + used, CITY_BYTES - used);
        if (n <= 0)
            break;
        used += (size_t)n;
    }
    close(fd);
    uint32_t hash = 2166136261u;
    for (size_t i = 0; i < used; ++i)
        hash = (hash ^ (unsigned char)data[i]) * 16777619u;
    if (used != CITY_BYTES || hash != CITY_HASH) {
        free(data);
        return false;
    }
    data[used] = 0;
    struct city_row *rows = malloc(CITY_COUNT * sizeof(*rows));
    char *next = data;
    for (size_t i = 0; rows && i < CITY_COUNT; ++i) {
        char *end = strchr(next, '\n');
        if (!end || end - next >= 512)
            goto invalid;
        *end = 0;
        char *key = strrchr(next, '\t');
        if (!key)
            goto invalid;
        rows[i] = (struct city_row){next, key + 1};
        next = end + 1;
    }
    if (rows && next == data + used) {
        catalog = rows;
        return true;
    }
invalid:
    free(rows);
    free(data);
    return false;
}

const char *catalog_find(const char *id) {
    size_t len = strlen(id);
    if (!catalog || len > 15 || id[0] != 'g')
        return NULL;
    for (size_t i = 0; i < CITY_COUNT; ++i) {
        const char *line = catalog[i].line;
        if (!strncmp(line, id, len) && line[len] == '\t')
            return line;
    }
    return NULL;
}

bool catalog_location(const char *id, struct settings *out) {
    const char *line = catalog_find(id);
    if (!line)
        return false;
    char copy[512];
    strcpy(copy, line);
    char *fields[4], *p = copy;
    for (int i = 0; i < 4; ++i) {
        fields[i] = p;
        p = strchr(p, '\t');
        if (!p)
            return false;
        *p++ = 0;
    }
    if (!valid_zone(fields[3]) || !coordinate(fields[1], 90, &out->latitude) ||
        !coordinate(fields[2], 180, &out->longitude))
        return false;
    strcpy(out->timezone, fields[3]);
    return true;
}

/* Compare whole UTF-8 characters, including the two-byte Arabic letters. */
static const char *city_step(const char *p, const char *end) {
    if (p < end)
        ++p;
    while (p < end && ((unsigned char)*p & 0xc0) == 0x80)
        ++p;
    return p;
}

static bool city_tail_equal(const char *a, const char *end_a, const char *b, const char *end_b) {
    size_t n = (size_t)(end_a - a);
    return n == (size_t)(end_b - b) && !memcmp(a, b, n);
}

static bool city_near(const char *a, const char *end_a, const char *b, const char *end_b) {
    const char *start = a;
    while (a < end_a && b < end_b) {
        const char *next_a = city_step(a, end_a), *next_b = city_step(b, end_b);
        if (!city_tail_equal(a, next_a, b, next_b)) {
            if (a == start)
                return false;
            return city_tail_equal(next_a, end_a, b, end_b) ||
                   city_tail_equal(a, end_a, next_b, end_b) ||
                   city_tail_equal(next_a, end_a, next_b, end_b);
        }
        a = next_a;
        b = next_b;
    }
    return a != start && city_step(a, end_a) == end_a && city_step(b, end_b) == end_b;
}

/* Names precede the last separator. Country and region are filter-only. */
static int city_rank(const char *key, const char *phrase, size_t len, bool literal, bool fuzzy) {
    int rank = literal ? 2 : 4;
    const char *end;
    for (const char *p = key; (end = strchr(p, '|')) != NULL; p = end + 1) {
        if (literal && (size_t)(end - p) >= len && !memcmp(p, phrase, len)) {
            if ((size_t)(end - p) == len)
                return 0;
            rank = 1;
        } else if (!literal && fuzzy && city_near(phrase, phrase + len, p, end)) {
            return 3;
        }
    }
    return rank;
}

/* Browser sends normalized UTF-8 as hex in a bounded ASCII header. */
bool catalog_search(char *hex, char *result) {
    const char *digits = "0123456789abcdef";
    char *terms[16] = {hex}, phrase[257];
    size_t characters = 0;
    size_t count = 1, size = strlen(hex);
    if (!size || size > 512 || size % 2)
        return false;
    for (size_t i = 0; i < size; i += 2) {
        const char *a = strchr(digits, hex[i]), *b = strchr(digits, hex[i+1]);
        if (!a || !b)
            return false;
        unsigned byte = (unsigned)((a - digits) * 16 + (b - digits));
        if (byte < 32)
            return false;
        phrase[i/2] = (char)byte;
        if ((byte & 0xc0) != 0x80)
            ++characters;
        if (byte == ' ') {
            if (count == 16)
                return false;
            terms[count++] = hex + i/2 + 1;
            byte = 0;
        }
        hex[i/2] = (char)byte;
    }
    hex[size/2] = 0;
    bool fuzzy = count == 1 && characters >= 5;
    const char *hits[4][9];
    size_t counts[4] = {0};
    for (size_t i = 0; i < CITY_COUNT; ++i) {
        const char *key = catalog[i].key;
        size_t j = 0;
        while (j < count && strstr(key, terms[j]))
            ++j;
        if (j != count && (!fuzzy || counts[3] == 9))
            continue;
        int rank = city_rank(key, phrase, size/2, j == count, fuzzy);
        if (rank < 4 && counts[rank] < 9)
            hits[rank][counts[rank]++] = catalog[i].line;
    }
    size_t total = 0;
    for (int rank = 0; rank < 4; ++rank)
        for (size_t j = 0; j < counts[rank] && total < 9; ++j, ++total) {
            size_t n = strlen(hits[rank][j]);
            memcpy(result, hits[rank][j], n);
            result += n;
            *result++ = '\n';
        }
    *result = 0;
    return true;
}

bool catalog_ready(void) {
    return catalog != NULL;
}
