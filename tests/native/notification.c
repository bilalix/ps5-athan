/* Host-only stand-in for the console notification API. */
#include <stdbool.h>
int sceNotificationSend(int user, bool logged, const char *payload) {
    (void)user;
    (void)logged;
    return payload && payload[0] ? 0 : -1;
}
