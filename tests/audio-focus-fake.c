/* Host routing-only mock; verifies association/cleanup and no audio output. */
#include <assert.h>
#include <stdint.h>
#include <stddef.h>
#include <string.h>
#include <stdlib.h>
#include <sys/types.h>
#include "../probes/audio-diagnostic/audio_diagnostic_api.h"
#include "../probes/common/notify.h"
int focus_probe_main(void);
static int mode, opens, attaches, closes;
int32_t sceAudioOutInit(void) { return mode == 1 ? -1 : 0; }
int32_t sceAudioOutGetFocusEnablePid(int32_t *pid) { *pid = mode == 2 ? 0 : 999; return mode == 3 ? -1 : 0; }
int32_t sceAudioOutOpen(int32_t u, int32_t t, int32_t i, uint32_t f, uint32_t r, uint32_t p) {
    assert(u == 255 && t == 0 && i == 0 && f == 256 && r == 48000 && p == 1);
    opens++; return mode == 4 ? -1 : 7;
}
int32_t sceAudioOutSetVolume(int32_t h, int32_t m, int32_t *v) {
    assert(h == 7 && m == 3);
    for (int i = 0; i < 8; ++i) assert(v[i] == 32768);
    return mode == 5 ? -1 : 0;
}
int32_t sceAudioOutGetPortState(int32_t h, struct athan_audio_port_state *s) {
    assert(h == 7); memset(s, 0, sizeof(*s)); return mode == 6 ? -1 : 0;
}
int32_t sceAudioOutAttachToApplicationByPid(int32_t h, int32_t pid) {
    assert(h == 7 && pid == 999); attaches++; return mode == 7 ? -1 : 0;
}
int32_t sceAudioOutClose(int32_t h) { assert(h == 7); closes++; return 0; }
int32_t sceAudioOutOutput(int32_t h, const void *p) { (void)h; (void)p; assert(0 && "Routing-only probe played audio"); return -1; }
int sceKernelSendNotificationRequest(int a, athan_notify_request *r, size_t n, int b) { (void)a;(void)b;assert(n==sizeof(*r));return 0; }
int probe_test_close(int fd) { assert(fd >= 0 && fd <= 2); return 0; }
pid_t probe_test_getpid(void) { return 777; }
ssize_t probe_test_write(int fd, const void *buf, size_t n) {
    assert(fd == 1 && n < 512 && strncmp(buf,"ATHAN_AUDIO_FOCUS ",18)==0);
    assert(strstr(buf,"999")==NULL); return (ssize_t)n;
}
int main(int argc, char **argv) {
    (void)probe_notify;
    assert(argc == 2); mode = atoi(argv[1]); assert(focus_probe_main() == 0);
    assert(opens == (mode == 1 ? 0 : 1));
    assert(closes == ((mode == 1 || mode == 4) ? 0 : 1));
    assert(attaches == ((mode == 0 || mode == 7) ? 1 : 0));
    return 0;
}
