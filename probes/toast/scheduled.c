/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <errno.h>
#include <fcntl.h>
#include <sys/stat.h>
#include <unistd.h>
#include "../common/toast.h"

enum { DELAY_SECONDS = 60, GRACE_SECONDS = 5 };
static int run_reminder(FILE *log, struct timespec start, const char *label,
                        const char *cancel_path) {
    const long long due = DELAY_SECONDS * 1000000000LL;
    const long long latest = due + GRACE_SECONDS * 1000000000LL;
    for (;;) {
        struct timespec now;
        if (clock_gettime(CLOCK_MONOTONIC, &now) != 0) {
            fprintf(log, "outcome=clock_error\n");
            return 1;
        }
        long long elapsed = (long long)(now.tv_sec - start.tv_sec) * 1000000000
            + now.tv_nsec - start.tv_nsec;
        struct stat marker;
        if (lstat(cancel_path, &marker) == 0) {
            if (!S_ISREG(marker.st_mode)) {
                fprintf(log, "outcome=cancel_error\n");
                return 1;
            }
            fprintf(log, "outcome=cancelled elapsed_ns=%lld\n", elapsed);
            return 0;
        }
        if (errno != ENOENT) {
            fprintf(log, "outcome=cancel_error\n");
            return 1;
        }
        if (elapsed > latest) {
            fprintf(log, "outcome=missed elapsed_ns=%lld\n", elapsed);
            return 0;
        }
        if (elapsed >= due) {
            /* The cancellation check above claims the send when due. */
            int rc = send_toast(label, "", 3);
            fprintf(log, "outcome=attempted elapsed_ns=%lld rc=%d\n", elapsed, rc);
            return rc != 0;
        }
        long long remaining = due - elapsed;
        struct timespec pause = remaining >= 1000000000LL
            ? (struct timespec){1, 0} : (struct timespec){0, remaining};
        if (nanosleep(&pause, NULL) != 0 && errno != EINTR) {
            fprintf(log, "outcome=wait_error\n");
            return 1;
        }
    }
}

int main(void) {
    long pid = (long)getpid();
    long long run = (long long)time(NULL);
    if (run < 0) {
        puts("ATHAN_SCHEDULE ERROR clock");
        return 1;
    }
    char path[128];
    char cancel_path[128];
    char label[80];
    snprintf(path, sizeof(path), "/data/athan-scheduled-%ld-%lld.txt", pid, run);
    snprintf(cancel_path, sizeof(cancel_path), "/data/athan-scheduled-%ld-%lld.cancel", pid, run);
    snprintf(label, sizeof(label), "Athan scheduled %ld-%lld", pid, run);
    int log_fd = open(path, O_WRONLY | O_CREAT | O_EXCL, 0600);
    if (log_fd < 0) {
        puts("ATHAN_SCHEDULE ERROR log");
        return 1;
    }
    FILE *log = fdopen(log_fd, "w");
    if (!log) {
        close(log_fd);
        puts("ATHAN_SCHEDULE ERROR log");
        return 1;
    }
    struct timespec start;
    if (clock_gettime(CLOCK_MONOTONIC, &start) != 0) {
        fprintf(log, "outcome=clock_error\n");
        puts("ATHAN_SCHEDULE ERROR clock");
        fclose(log);
        return 1;
    }
    printf("ATHAN_SCHEDULE ARMED pid=%ld run=%lld delay=%d\n", pid, run, DELAY_SECONDS);
    fflush(stdout);
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    int rc = run_reminder(log, start, label, cancel_path);
    return fclose(log) != 0 ? 1 : rc;
}
