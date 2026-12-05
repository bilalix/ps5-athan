/* SPDX-License-Identifier: GPL-3.0-or-later
 * Same 1 kHz, peak-512 waveform as the payload baseline, now in an app context.
 * No network, file writes, process manipulation, global volume or retry loop.
 */
#include <stdint.h>
#include <string.h>
#include "audio_probe.h"
#include "../audio-diagnostic/audio_diagnostic_api.h"
int32_t sceUserServiceGetInitialUser(int32_t *user);
#define NOT_CALLED (-2147483647)
#define RATE 48000u
#define BLOCK 256u
#define RAMP 480u
static const int16_t wave[48] = {
    0,67,133,196,256,312,362,406,443,473,495,508,
    512,508,495,473,443,406,362,312,256,196,133,67,
    0,-67,-133,-196,-256,-312,-362,-406,-443,-473,-495,-508,
    -512,-508,-495,-473,-443,-406,-362,-312,-256,-196,-133,-67
};
struct native_audio_result native_audio_run(void) {
    struct native_audio_result r;
    struct athan_audio_port_state before = {0}, after = {0};
    int32_t user = -1, gain[8];
    int16_t samples[BLOCK * 2];
    memset(&r, 0, sizeof(r));
    r.init_rc = r.user_init_rc = r.user_rc = r.user_open_rc = r.handle = NOT_CALLED;
    r.state0_rc = r.gain_rc = r.state1_rc = r.output_rc = r.close_rc = NOT_CALLED;
    r.init_rc = sceAudioOutInit();
    if (r.init_rc != 0) return r;
    r.user_init_rc = sceUserServiceInitialize(NULL);
    r.user_rc = sceUserServiceGetInitialUser(&user);
    if (r.user_rc == 0 && user >= 0) {
        r.user_open_rc = sceAudioOutOpen(user, ATHAN_AUDIO_PORT_MAIN, 0, BLOCK, RATE, ATHAN_AUDIO_S16_STEREO);
        r.handle = r.user_open_rc;
        r.active_user = r.handle > 0;
    }
    if (r.handle < 1) {
        r.handle = sceAudioOutOpen(ATHAN_AUDIO_USER_SYSTEM, ATHAN_AUDIO_PORT_MAIN, 0, BLOCK, RATE, ATHAN_AUDIO_S16_STEREO);
    }
    if (r.handle < 1) return r;
    r.state0_rc = sceAudioOutGetPortState(r.handle, &before);
    r.route_before = before.output;
    for (int i = 0; i < 8; ++i) gain[i] = ATHAN_AUDIO_UNITY_GAIN;
    r.gain_rc = sceAudioOutSetVolume(r.handle, ATHAN_AUDIO_STEREO_MASK, gain);
    r.state1_rc = sceAudioOutGetPortState(r.handle, &after);
    r.route_after = after.output;
    if (r.state0_rc == 0 && r.state1_rc == 0 && r.gain_rc >= 0 && r.route_after != 0) {
        r.tone_attempted = 1;
        for (unsigned offset = 0; offset < RATE; offset += BLOCK) {
            for (unsigned i = 0; i < BLOCK; ++i) {
                unsigned frame = offset + i;
                int sample = frame < RATE ? wave[frame % 48] : 0;
                if (frame < RAMP) sample = sample * (int)frame / (int)RAMP;
                else if (frame < RATE && RATE - frame < RAMP) sample = sample * (int)(RATE - frame) / (int)RAMP;
                samples[2 * i] = samples[2 * i + 1] = (int16_t)sample;
            }
            r.output_rc = sceAudioOutOutput(r.handle, samples);
            if (r.output_rc < 0) break;
            r.frames += BLOCK;
        }
        if (r.output_rc >= 0) {
            memset(samples, 0, sizeof(samples));
            r.output_rc = sceAudioOutOutput(r.handle, samples);
        }
    }
    r.close_rc = sceAudioOutClose(r.handle);
    /* Actual account ID is deliberately not returned or rendered. */
    return r;
}
