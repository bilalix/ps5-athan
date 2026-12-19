/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include "timezone.h"
#include "../service/settings.h"

void prayer_day(const struct prayer_zone *zone, long long day, const struct settings *settings,
                       long long times[PRAYERS]);
