/* SPDX-License-Identifier: GPL-3.0-or-later
 * Uses the two-step KERN_PROC sysctl query shown in the pinned SDK ps sample.
 * Only reports the supplied PID; never signals or terminates a process.
 */
#include <sys/types.h>
#include <sys/proc.h>
#include <sys/user.h>
#include <sys/sysctl.h>
#include <errno.h>
#include <stddef.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <unistd.h>
#ifndef HEARTBEAT_PID
#error HEARTBEAT_PID must identify the running heartbeat probe
#endif
_Static_assert(HEARTBEAT_PID > 1, "Target PID must be greater than one");

static int query_processes(int kind, int target, size_t limit, const char **state) {
    int mib[4] = {CTL_KERN, KERN_PROC, kind, target};
    size_t size = 0;
    int error = 0;
    unsigned char *buffer;
    const size_t minimum = offsetof(struct kinfo_proc, ki_stat) + sizeof(((struct kinfo_proc *)0)->ki_stat);
    if (sysctl(mib, 4, NULL, &size, NULL, 0) != 0) return errno;
    if (size > limit) return EOVERFLOW;
    *state = "ABSENT";
    if (size == 0) return 0;
    if ((buffer = calloc(1, size)) == NULL) return ENOMEM;
    if (sysctl(mib, 4, buffer, &size, NULL, 0) != 0) {
        error = errno;
    } else {
        for (size_t offset = 0; offset < size;) {
            const struct kinfo_proc *info;
            if (size - offset < minimum) { error = EPROTO; break; }
            info = (const struct kinfo_proc *)(buffer + offset);
            if (info->ki_structsize < (int)minimum || (size_t)info->ki_structsize > size - offset) {
                error = EPROTO;
                break;
            }
            if (info->ki_pid == HEARTBEAT_PID) {
                *state = info->ki_stat == SZOMB ? "ZOMBIE" : "PRESENT";
                break;
            }
            offset += (size_t)info->ki_structsize;
        }
    }
    free(buffer);
    return error;
}

int main(void) {
    char report[192];
    const char *state = "UNKNOWN";
    int error = query_processes(KERN_PROC_PID, HEARTBEAT_PID, 262144, &state);
    /* A missing PID may return ESRCH rather than an empty result. Independently
       scan the bounded process snapshot to include any visible zombie record.
       Unrelated process records are never printed or persisted. */
    if (error == ESRCH || (!error && strcmp(state, "ABSENT") == 0)) {
        error = query_processes(KERN_PROC_PROC, 0, 1048576, &state);
    }
    if (error) {
        snprintf(report, sizeof(report), "ATHAN_C02_OBSERVER pid=%d state=ERROR errno=%d\n", HEARTBEAT_PID, error);
    } else {
        snprintf(report, sizeof(report), "ATHAN_C02_OBSERVER pid=%d state=%s\n", HEARTBEAT_PID, state);
    }
    (void)write(STDOUT_FILENO, report, strlen(report));
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    return error ? 1 : 0;
}
