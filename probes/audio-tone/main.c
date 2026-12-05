/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <sys/types.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "audio_api.h"
#include "../common/notify.h"

#define RATE 48000
#define FRAMES_PER_BLOCK 256
#define TONE_FRAMES RATE
#define RAMP_FRAMES 480
/* 1 kHz sine, peak 512 of 32767 (~1.56%, -36 dBFS), no global gain changes. */
static const int16_t wave[48] = {
    0,67,133,196,256,312,362,406,443,473,495,508,
    512,508,495,473,443,406,362,312,256,196,133,67,
    0,-67,-133,-196,-256,-312,-362,-406,-443,-473,-495,-508,
    -512,-508,-495,-473,-443,-406,-362,-312,-256,-196,-133,-67
};

int main(void) {
    int16_t samples[FRAMES_PER_BLOCK * 2];
    int32_t init_rc, handle = -1, output_rc = 0, close_rc = 0;
    unsigned submitted_frames = 0;
    char report[256];
    pid_t pid = getpid();
    probe_notify("Athan audio probe: one quiet 1-second tone");
    init_rc = sceAudioOutInit();
    if (init_rc == 0) {
        handle = sceAudioOutOpen(ATHAN_AUDIO_USER_SYSTEM, ATHAN_AUDIO_PORT_MAIN,
                                0, FRAMES_PER_BLOCK, RATE, ATHAN_AUDIO_S16_STEREO);
        if (handle > 0) {
            for (unsigned offset = 0; offset < TONE_FRAMES; offset += FRAMES_PER_BLOCK) {
                for (unsigned i = 0; i < FRAMES_PER_BLOCK; ++i) {
                    unsigned frame = offset + i;
                    int amplitude = frame < TONE_FRAMES ? wave[frame % 48] : 0;
                    if (frame < RAMP_FRAMES) amplitude = amplitude * (int)frame / RAMP_FRAMES;
                    else if (frame < TONE_FRAMES && TONE_FRAMES - frame < RAMP_FRAMES)
                        amplitude = amplitude * (int)(TONE_FRAMES - frame) / RAMP_FRAMES;
                    samples[i * 2] = samples[i * 2 + 1] = (int16_t)amplitude;
                }
                output_rc = sceAudioOutOutput(handle, samples);
                if (output_rc < 0) break;
                submitted_frames += FRAMES_PER_BLOCK;
            }
            if (output_rc >= 0) {
                memset(samples, 0, sizeof(samples));
                output_rc = sceAudioOutOutput(handle, samples);
            }
            close_rc = sceAudioOutClose(handle);
        }
    }
    int success = init_rc == 0 && handle > 0 && output_rc >= 0 && close_rc == 0;
    probe_notify(success ? "Athan audio probe COMPLETE - audio closed" : "Athan audio probe FAILED - see diagnostics");
    snprintf(report, sizeof(report),
             "ATHAN_AUDIO pid=%ld init=%d handle=%d output=%d close=%d frames=%u\n",
             (long)pid, init_rc, handle, output_rc, close_rc, submitted_frames);
    (void)write(STDOUT_FILENO, report, strlen(report));
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    return success ? 0 : 1;
}
