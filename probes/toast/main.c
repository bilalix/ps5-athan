/* SPDX-License-Identifier: GPL-3.0-or-later
 * Uses the toast schema demonstrated by the pinned SDK notify sample.
 */
#include <unistd.h>

#include "../common/toast.h"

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
