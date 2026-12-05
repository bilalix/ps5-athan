/* SPDX-License-Identifier: GPL-3.0-or-later
 * Routing-only test: no samples submitted. Declarations follow PS5_DevTools
 * audio2.c e225e022565ae43afacfecdd272037f1752d2803. Association is applied
 * only to this probe's newly opened handle; no process memory/credentials.
 */
#include <sys/types.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "../audio-diagnostic/audio_diagnostic_api.h"
#include "../common/notify.h"
int32_t sceAudioOutGetFocusEnablePid(int32_t *pid);
int32_t sceAudioOutAttachToApplicationByPid(int32_t handle, int32_t pid);
#define NOT_CALLED (-2147483647)
int main(void) {
    struct athan_audio_port_state before = {0}, after = {0};
    int32_t focus = -1, handle = NOT_CALLED, gain_rc = NOT_CALLED;
    int32_t state0_rc = NOT_CALLED, state1_rc = NOT_CALLED;
    int32_t attach_rc = NOT_CALLED, close_rc = NOT_CALLED, focus_rc = NOT_CALLED;
    char report[512];
    probe_notify("Athan routing check - no sound played");
    int32_t init_rc = sceAudioOutInit();
    if (init_rc == 0) {
        focus_rc = sceAudioOutGetFocusEnablePid(&focus);
        handle = sceAudioOutOpen(ATHAN_AUDIO_USER_SYSTEM, ATHAN_AUDIO_PORT_MAIN, 0, 256, 48000, ATHAN_AUDIO_S16_STEREO);
        if (handle > 0) {
            int32_t gains[8];
            for (int i = 0; i < 8; ++i) gains[i] = ATHAN_AUDIO_UNITY_GAIN;
            gain_rc = sceAudioOutSetVolume(handle, ATHAN_AUDIO_STEREO_MASK, gains);
            state0_rc = sceAudioOutGetPortState(handle, &before);
            if (gain_rc >= 0 && state0_rc == 0 && focus_rc == 0 && focus > 0) {
                attach_rc = sceAudioOutAttachToApplicationByPid(handle, focus);
                state1_rc = sceAudioOutGetPortState(handle, &after);
            }
            close_rc = sceAudioOutClose(handle);
        }
    }
    probe_notify("Athan routing check COMPLETE - port closed");
    int n = snprintf(report, sizeof(report),
        "ATHAN_AUDIO_FOCUS pid=%ld init=%d focusrc=%d available=%d handle=%d gain=%d s0=%d r0=%u attach=%d s1=%d r1=%u close=%d\n",
        (long)getpid(), init_rc, focus_rc, focus_rc == 0 && focus > 0,
        handle, gain_rc, state0_rc, (unsigned)before.output,
        attach_rc, state1_rc, (unsigned)after.output, close_rc);
    if (n < 0 || (size_t)n >= sizeof(report)) return 1;
    (void)write(STDOUT_FILENO, report, (size_t)n);
    close(STDIN_FILENO); close(STDOUT_FILENO); close(STDERR_FILENO);
    return 0;
}
