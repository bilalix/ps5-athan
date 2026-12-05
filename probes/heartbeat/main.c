/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <errno.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>
#include "../common/notify.h"

#define DURATION_SECONDS 180
#define STEP_SECONDS 30

static int wait_until(time_t deadline) {
    for (;;) {
        struct timespec now;
        struct timespec pause = {1, 0};
        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) return -1;
        if (now.tv_sec >= deadline) return 0;
        if (nanosleep(&pause, NULL) != 0 && errno != EINTR) return -1;
    }
}

int main(void) {
    struct timespec started;
    char message[160];
    char report[128];
    pid_t pid = getpid();
    int notification_failures = 0;
    if (clock_gettime(CLOCK_MONOTONIC, &started) != 0) {
        probe_notify("Athan probe: clock failed; stopping");
        return 1;
    }
    snprintf(report, sizeof(report),
             "ATHAN_C02 START pid=%ld duration=%d\n", (long)pid, DURATION_SECONDS);
    /* Only one bounded output line; all standard streams close before waiting.
       Later notifications do not depend on a connected sender. */
    (void)write(STDOUT_FILENO, report, strlen(report));
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    snprintf(message, sizeof(message), "Athan probe START - 3 minutes (PID %ld)", (long)pid);
    if (probe_notify(message) != 0) notification_failures++;
    for (int elapsed = STEP_SECONDS; elapsed <= DURATION_SECONDS; elapsed += STEP_SECONDS) {
        if (wait_until(started.tv_sec + elapsed) != 0) {
            probe_notify("Athan probe: timer failed; stopping");
            return 2;
        }
        if (elapsed == DURATION_SECONDS) {
            snprintf(message, sizeof(message), "Athan probe COMPLETE - returning (notification errors %d)", notification_failures);
        } else {
            snprintf(message, sizeof(message), "Athan probe heartbeat %d / %d seconds", elapsed, DURATION_SECONDS);
        }
        if (probe_notify(message) != 0) notification_failures++;
    }
    return notification_failures ? 3 : 0;
}
