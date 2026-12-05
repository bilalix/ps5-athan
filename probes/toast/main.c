/* SPDX-License-Identifier: GPL-3.0-or-later
 * Uses the toast schema demonstrated by the pinned SDK notify sample.
 */
#include <stdbool.h>
#include <stdio.h>
#include <time.h>
#include <unistd.h>

int sceNotificationSend(int user_id, bool is_logged, const char *payload);

static int send_toast(const char *label, const char *platform_views, int variant) {
    const time_t now = time(NULL);
    struct tm *utc = gmtime(&now);
    char timestamp[32];
    char toast[768];
    if (!utc || !strftime(timestamp, sizeof(timestamp), "%Y-%m-%dT%H:%M:%SZ", utc))
        return -1;
    int size = snprintf(toast, sizeof(toast),
        "{\"rawData\":{\"viewTemplateType\":\"InteractiveToastTemplateB\","
        "\"channelType\":\"Downloads\",\"useCaseId\":\"IDC\","
        "\"toastOverwriteType\":\"No\",\"isImmediate\":true,\"priority\":100,"
        "\"viewData\":{\"icon\":{\"type\":\"Predefined\","
        "\"parameters\":{\"icon\":\"download\"}},"
        "\"message\":{\"body\":\"%s\"}}%s},"
        "\"createdDateTime\":\"%s\",\"localNotificationId\":\"%lld\"}",
        label, platform_views, timestamp, (long long)(now % 1000000000) * 10 + variant);
    if (size < 0 || (size_t)size >= sizeof(toast))
        return -1;
    return sceNotificationSend(0xFE, true, toast);
}

int main(void) {
#ifdef ATHAN_SINGLE_TOAST
    int rc = send_toast("Athan single " ATHAN_SINGLE_TOAST, "", 1);
    printf("ATHAN_TOAST rc=%d\n", rc);
    return rc == 0 ? 0 : 1;
#else
    int baseline = send_toast("Athan test A", "", 1);
    sleep(4);
    int fallback = send_toast("Athan test B",
        ",\"platformViews\":{\"previewDisabled\":{\"viewData\":{"
        "\"icon\":{\"type\":\"Predefined\",\"parameters\":{\"icon\":\"download\"}},"
        "\"message\":{\"body\":\"Athan test B (preview disabled)\"}}}}", 2);
    printf("ATHAN_TOAST_BATCH a=%d b=%d\n", baseline, fallback);
    return baseline == 0 && fallback == 0 ? 0 : 1;
#endif
}
