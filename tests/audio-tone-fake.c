/* Host-only fake backend: validates the real probe without PS5 APIs/audio. */
#include <assert.h>
#include <stdint.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include "../probes/common/notify.h"
int audio_probe_main(void);
static int mode, opens, outputs, closes, notices;
static unsigned frames;
int32_t sceAudioOutInit(void) { return mode == 1 ? -1 : 0; }
int32_t sceAudioOutOpen(int32_t user, int32_t type, int32_t index, uint32_t len, uint32_t rate, uint32_t format) {
    opens++;
    assert(user == 0xFF && type == 0 && index == 0);
    assert(len == 256 && rate == 48000 && format == 1);
    return mode == 2 ? -1 : 7;
}
int32_t sceAudioOutOutput(int32_t handle, const void *buffer) {
    const int16_t *samples = buffer;
    assert(handle == 7);
    outputs++;
    if (mode == 3 && outputs == 2) return -5;
    for (unsigned i = 0; i < 256; i++) {
        int sample = samples[i * 2];
        assert(sample >= -512 && sample <= 512);
        assert(sample == samples[i * 2 + 1]);
        if (frames + i >= 48000 || frames + i == 0 || frames + i == 47999) assert(sample == 0);
    }
    frames += 256;
    return 0;
}
int32_t sceAudioOutClose(int32_t handle) {
    assert(handle == 7);
    closes++;
    return mode == 4 ? -1 : 0;
}
int sceKernelSendNotificationRequest(int a, athan_notify_request *request, size_t size, int b) {
    (void)a; (void)b;
    assert(size == sizeof(*request));
    assert(memchr(request->message, 0, sizeof(request->message)) != NULL);
    notices++;
    return 0;
}
int probe_test_close(int fd) { assert(fd >= 0 && fd <= 2); return 0; }
ssize_t probe_test_write(int fd, const void *buffer, size_t size) {
    assert(fd == 1 && size < 256 && memcmp(buffer, "ATHAN_AUDIO ", 12) == 0);
    return (ssize_t)size;
}
pid_t probe_test_getpid(void) { return 777; }
int main(int argc, char **argv) {
    (void)probe_notify;
    assert(argc == 2);
    mode = atoi(argv[1]);
    int rc = audio_probe_main();
    assert(notices == 2);
    assert(opens == (mode == 1 ? 0 : 1));
    assert(closes == ((mode == 1 || mode == 2) ? 0 : 1));
    assert((rc == 0) == (mode == 0));
    if (mode == 0 || mode == 4) assert(outputs == 189 && frames == 48384);
    if (mode == 1 || mode == 2) assert(outputs == 0);
    if (mode == 3) assert(outputs == 2 && frames == 256);
    return 0;
}
