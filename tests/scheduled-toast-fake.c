/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <assert.h>
#define main probe_main
#define clock_gettime fake_clock
#define nanosleep fake_sleep
#define lstat fake_lstat
#include "../probes/toast/scheduled.c"
#undef main
static struct timespec wake[2];
static int reads, sends, sleeps, notify_rc, clock_rc, sleep_rc, marker_exists;
int fake_lstat(const char *path, struct stat *st) {
    assert(path);
    if (marker_exists) {
        st->st_mode = S_IFREG;
        return 0;
    }
    errno = ENOENT;
    return -1;
}
int fake_clock(clockid_t id, struct timespec *now) {
    assert(id == CLOCK_MONOTONIC && reads < 2);
    *now = wake[reads++];
    return clock_rc;
}
int fake_sleep(const struct timespec *delay, struct timespec *left) {
    (void)left;
    assert(delay->tv_sec == 0 && delay->tv_nsec == 1);
    sleeps++;
    errno = EINVAL;
    return sleep_rc;
}
int sceNotificationSend(int user, bool logged, const char *payload) {
    assert(user == 0xfe && logged && payload);
    sends++;
    return notify_rc;
}
static void check(struct timespec now, int expected_rc, int expected_sends,
                  int expected_sleeps) {
    FILE *log = tmpfile();
    assert(log);
    reads = sends = sleeps = 0;
    wake[0] = now;
    wake[1] = (struct timespec){60, 0};
    assert(run_reminder(log, (struct timespec){0, 0}, "Test", "test.cancel") == expected_rc);
    assert(sends == expected_sends && sleeps == expected_sleeps);
    assert(fclose(log) == 0);
}
int main(void) {
    check((struct timespec){59, 999999999}, 0, 1, 1);
    check((struct timespec){60, 0}, 0, 1, 0);
    check((struct timespec){65, 0}, 0, 1, 0);
    check((struct timespec){65, 1}, 0, 0, 0);
    marker_exists = 1;
    check((struct timespec){60, 0}, 0, 0, 0);
    marker_exists = 0;
    clock_rc = -1;
    check((struct timespec){60, 0}, 1, 0, 0);
    clock_rc = 0;
    sleep_rc = -1;
    check((struct timespec){59, 999999999}, 1, 0, 1);
    notify_rc = -1;
    check((struct timespec){60, 0}, 1, 1, 0);
    return 0;
}
