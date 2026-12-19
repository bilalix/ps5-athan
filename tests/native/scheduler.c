#include "prayer/scheduler.h"
#include "prayer/calculator.h"
#include <assert.h>

int main(void) {
    const struct prayer_zone *utc = find_zone("UTC");
    const struct prayer_zone *london = find_zone("Europe/London");
    assert(utc && london && !find_zone("invalid"));
    /* 2026-03-29 skips 01:30. 2026-10-25 repeats it. Choose the first. */
    assert(due_at(london, 1774742400 / SECONDS_PER_DAY, "01:30") == 0);
    assert(due_at(london, 1792886400 / SECONDS_PER_DAY, "01:30") == 1792888200);
    struct settings config = {.enabled = 1, .times = {"05:10"}};
    const long long midnight = 1767225600LL;
    const long long due = midnight + 310 * 60;
    struct reminder_ledger ledger = {.effective = midnight};
    long long next;
    assert(next_reminder(&ledger, &config, utc, midnight, &next) == 0 && next == due);
    assert(claim_due(&ledger, &config, utc, due - 1) == -1);
    assert(claim_due(&ledger, &config, utc, due) == 0);
    assert(claim_due(&ledger, &config, utc, due + 1) == -1);
    assert(next_reminder(&ledger, &config, utc, due, &next) == 0 && next == due + SECONDS_PER_DAY);
    assert(claim_due(&ledger, &config, utc, next + LATE_LIMIT + 1) == -1);
    assert(claim_due(&ledger, &config, utc, next) == -1);
    config.enabled = 0;
    assert(next_reminder(&ledger, &config, utc, due, &next) == -1);
    return 0;
}
