/* SPDX-License-Identifier: GPL-3.0-or-later
 * Notification ABI taken from ps5-payload-dev/sdk samples/hello_world/main.c,
 * commit 6dfb63e80473652badecb1bbe56897a884fd0733.
 * Original sample Copyright (C) 2023 John Tornblom. See THIRD_PARTY_NOTICES.md.
 */
#ifndef ATHAN_PROBE_NOTIFY_H
#define ATHAN_PROBE_NOTIFY_H
#include <stddef.h>
#include <stdio.h>
#include <string.h>
typedef struct {
    char reserved[45];
    char message[3075];
} athan_notify_request;
int sceKernelSendNotificationRequest(int, athan_notify_request *, size_t, int);
static int probe_notify(const char *message) {
    athan_notify_request request;
    memset(&request, 0, sizeof(request));
    snprintf(request.message, sizeof(request.message), "%s", message);
    return sceKernelSendNotificationRequest(0, &request, sizeof(request), 0);
}
#endif
