/* SPDX-License-Identifier: GPL-3.0-or-later */
#pragma once

#include "../service/settings.h"
#include "timezone.h"

enum { LATE_LIMIT = 120 };
struct reminder_ledger {
    unsigned revision;
    long long effective;
    long long claimed[PRAYERS];
};

int ledger_load(struct reminder_ledger *ledger);
int ledger_save(int dir, const struct reminder_ledger *ledger);
int claim_due(struct reminder_ledger *candidate, const struct settings *settings,
                     const struct prayer_zone *zone, long long now);
int next_reminder(const struct reminder_ledger *ledger, const struct settings *settings,
                         const struct prayer_zone *zone, long long now, long long *next);
