/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include <stdbool.h>
#include <stddef.h>

struct prayer_zone;
enum { SECONDS_PER_DAY = 86400 };

const struct prayer_zone *find_zone(const char *name);
int offset_at(const struct prayer_zone *zone, long long utc);
long long due_at(const struct prayer_zone *zone, long long day, const char *time_text);
bool scheduler_clock_ok(long long now);
long long last_supported_day(void);
