/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include <stdbool.h>
#include <stddef.h>

#ifndef ADHAN_SETTINGS_PATH
#define ADHAN_SETTINGS_PATH "/data/adhan-settings"
#endif
#define ADHAN_SETTINGS_FILE "settings.v1"

enum { PRAYERS = 5, SETTINGS_MAX = 256 };
extern const char *const prayer_names[PRAYERS];
extern const char *const calculation_methods[3];
struct settings {
    unsigned revision;
    char timezone[65];
    unsigned enabled;
    char times[PRAYERS][6];
    bool automatic, angle_adjustment;
    unsigned method, asr;
    double latitude, longitude;
    char city[16];
};

bool valid_zone(const char *zone);
bool coordinate(const char *text, double limit, double *value);
bool parse_settings(char *wire, struct settings *out, const struct settings *active);
int settings_load(int dir, struct settings *state);
int replace_record(int dir, const char *temporary, const char *target,
                          const char *wire, size_t length);
int settings_save(int dir, const struct settings *state);
