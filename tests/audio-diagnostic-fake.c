/* Host fake for the actual route/gain diagnostic; never opens real audio. */
#include <assert.h>
#include <stdint.h>
#include <stdlib.h>
#include <string.h>
#include <sys/types.h>
#include <unistd.h>
#include "../probes/audio-diagnostic/audio_diagnostic_api.h"
#include "../probes/common/notify.h"
int diagnostic_main(void);
static int mode, opens, closes, gains, queries, outputs, port_outputs, port_case;
static unsigned port_frames;
static int gained;
int32_t sceAudioOutInit(void) { return mode == 1 ? -1 : 0; }
int32_t sceUserServiceInitialize(void *arg) { assert(arg == NULL); return 0; }
int32_t sceUserServiceGetForegroundUser(int32_t *user) { *user = 314159; return mode == 9 ? -3 : 0; }
int32_t sceAudioOutOpen(int32_t user, int32_t type, int32_t index, uint32_t len, uint32_t rate, uint32_t format) {
    port_case = opens++;
    assert(port_case < 3 && index == 0 && len == 256 && rate == 48000 && format == 1);
    assert(user == (port_case == 2 ? 314159 : 255));
    assert(type == (port_case == 1 ? 1 : 0));
    port_outputs = 0; port_frames = 0; gained = 0;
    return mode == 2 ? -1 : 7 + port_case;
}
int32_t sceAudioOutGetPortState(int32_t handle, struct athan_audio_port_state *state) {
    assert(handle == 7 + port_case);
    queries++;
    if (mode == 6) return -9;
    memset(state, 0, sizeof(*state));
    state->output = (mode == 7 || (mode == 8 && port_case != 1) || (mode == 10 && !gained)) ? 0 : 1;
    state->channel = 2;
    state->volume = gained ? 0 : -600;
    return 0;
}
int32_t sceAudioOutSetVolume(int32_t handle, int32_t mask, int32_t *volume) {
    assert(handle == 7 + port_case && mask == 3);
    for (int i = 0; i < 8; ++i) assert(volume[i] == 32768);
    gains++;
    gained = 1;
    return mode == 5 ? -5 : 0;
}
int32_t sceAudioOutOutput(int32_t handle, const void *buffer) {
    const int16_t *samples = buffer;
    assert(handle == 7 + port_case && gained);
    outputs++; port_outputs++;
    if (mode == 3 && port_outputs == 2) return -5;
    for (unsigned i = 0; i < 256; ++i) {
        int sample = samples[i * 2];
        assert(sample >= -512 && sample <= 512 && sample == samples[i * 2 + 1]);
        if (port_frames + i >= 48000 || port_frames + i == 0 || port_frames + i == 47999) assert(sample == 0);
    }
    port_frames += 256;
    return 256;
}
int32_t sceAudioOutClose(int32_t handle) { assert(handle == 7 + port_case); closes++; return mode == 4 ? -1 : 0; }
int sceKernelSendNotificationRequest(int a, athan_notify_request *r, size_t len, int b) {
    (void)a; (void)b; assert(len == sizeof(*r)); return 0;
}
int probe_test_close(int fd) { assert(fd >= 0 && fd <= 2); return 0; }
pid_t probe_test_getpid(void) { return 777; }
ssize_t probe_test_write(int fd, const void *buffer, size_t len) {
    const char *text = buffer;
    assert(fd == 1 && len < 1536 && len > 20);
    assert(memcmp(text, "ATHAN_AUDIO_DIAG ", 17) == 0);
    assert(strstr(text, "314159") == NULL);
    assert(text[len - 1] == '\n');
    return (ssize_t)len;
}
int main(int argc, char **argv) {
    (void)probe_notify;
    assert(argc == 2);
    mode = atoi(argv[1]);
    assert(diagnostic_main() == 0);
    int cases = mode == 1 ? 0 : mode == 4 ? 1 : mode == 9 ? 2 : 3;
    assert(opens == cases);
    assert(closes == (mode == 2 ? 0 : cases));
    assert(gains == ((mode == 2 || mode == 6) ? 0 : cases));
    if (mode == 0 || mode == 10) assert(outputs == 189 * 3);
    if (mode == 8) assert(outputs == 189);
    if (mode == 9) assert(outputs == 189 * 2);
    if (mode == 4) assert(outputs == 189);
    if (mode == 3) assert(outputs == 2 * 3);
    if (mode == 1 || mode == 2 || mode == 5 || mode == 6 || mode == 7) assert(outputs == 0);
    return 0;
}
