/* Host-only stand-in for the console notification API. */
#include <stdbool.h>
#include <stdio.h>
int sceNotificationSend(int user, bool logged, const char *payload) {
    (void)user;
    (void)logged;
    if (payload)
        fprintf(stderr, "TOAST %s\n", payload);
    return payload && payload[0] ? 0 : -1;
}
