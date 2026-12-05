/* SPDX-License-Identifier: GPL-3.0-or-later */
#include <sys/types.h>
#include <stdint.h>
#include <stdio.h>
#include <string.h>
#include <unistd.h>
#include "audio_diagnostic_api.h"
#include "../common/notify.h"

#define RATE 48000u
#define BLOCK 256u
#define RAMP 480u
#define NOT_CALLED (-2147483647)
static const int16_t wave[48] = {
    0,67,133,196,256,312,362,406,443,473,495,508,
    512,508,495,473,443,406,362,312,256,196,133,67,
    0,-67,-133,-196,-256,-312,-362,-406,-443,-473,-495,-508,
    -512,-508,-495,-473,-443,-406,-362,-312,-256,-196,-133,-67
};
struct case_result {
    int32_t handle, state0_rc, state1_rc, gain_rc, output_rc, close_rc;
    struct athan_audio_port_state before, after;
    unsigned frames;
};
static struct case_result empty_result(void) {
    struct case_result r;
    memset(&r, 0, sizeof(r));
    r.handle = r.state0_rc = r.state1_rc = r.gain_rc = r.output_rc = r.close_rc = NOT_CALLED;
    return r;
}
static void play_quiet_tone(struct case_result *r) {
    int16_t samples[BLOCK * 2];
    for (unsigned offset = 0; offset < RATE; offset += BLOCK) {
        for (unsigned i = 0; i < BLOCK; ++i) {
            unsigned frame = offset + i;
            int amplitude = frame < RATE ? wave[frame % 48] : 0;
            if (frame < RAMP) amplitude = amplitude * (int)frame / (int)RAMP;
            else if (frame < RATE && RATE - frame < RAMP) amplitude = amplitude * (int)(RATE - frame) / (int)RAMP;
            samples[i * 2] = samples[i * 2 + 1] = (int16_t)amplitude;
        }
        r->output_rc = sceAudioOutOutput(r->handle, samples);
        if (r->output_rc < 0) return;
        r->frames += BLOCK;
    }
    memset(samples, 0, sizeof(samples));
    r->output_rc = sceAudioOutOutput(r->handle, samples);
}
static struct case_result run_case(int32_t user, int32_t type, const char *label) {
    struct case_result r = empty_result();
    int32_t gains[8];
    r.handle = sceAudioOutOpen(user, type, 0, BLOCK, RATE, ATHAN_AUDIO_S16_STEREO);
    if (r.handle < 1) return r;
    r.state0_rc = sceAudioOutGetPortState(r.handle, &r.before);
    if (r.state0_rc == 0) {
        for (int i = 0; i < 8; ++i) gains[i] = ATHAN_AUDIO_UNITY_GAIN;
        r.gain_rc = sceAudioOutSetVolume(r.handle, ATHAN_AUDIO_STEREO_MASK, gains);
        r.state1_rc = sceAudioOutGetPortState(r.handle, &r.after);
        if (r.gain_rc >= 0 && r.state1_rc == 0 && r.after.output != 0) {
            char message[128];
            snprintf(message, sizeof(message), "Athan %s: one quiet tone", label);
            probe_notify(message);
            play_quiet_tone(&r);
        }
    }
    r.close_rc = sceAudioOutClose(r.handle);
    return r;
}
static int append_result(char *report, size_t size, size_t *used, const char *label, const struct case_result *r) {
    int n = snprintf(report + *used, size - *used,
        " %s_h=%d %s_s0=%d %s_r0=%u %s_v0=%d %s_g=%d %s_s1=%d %s_r1=%u %s_v1=%d %s_ch=%u %s_out=%d %s_close=%d %s_frames=%u",
        label, r->handle, label, r->state0_rc, label, (unsigned)r->before.output,
        label, (int)r->before.volume, label, r->gain_rc, label, r->state1_rc,
        label, (unsigned)r->after.output, label, (int)r->after.volume,
        label, (unsigned)r->after.channel, label, r->output_rc, label, r->close_rc, label, r->frames);
    if (n < 0 || (size_t)n >= size - *used) return -1;
    *used += (size_t)n;
    return 0;
}
int main(void) {
    char report[1536];
    int32_t user = -1;
    struct case_result results[3] = {empty_result(), empty_result(), empty_result()};
    probe_notify("Athan audio diagnostic: checking 3 routes");
    int32_t init_rc = sceAudioOutInit();
    int32_t user_init_rc = NOT_CALLED, lookup_rc = NOT_CALLED;
    if (init_rc == 0) {
        user_init_rc = sceUserServiceInitialize(NULL);
        lookup_rc = sceUserServiceGetForegroundUser(&user);
        results[0] = run_case(ATHAN_AUDIO_USER_SYSTEM, ATHAN_AUDIO_PORT_MAIN, "MAIN");
        if (results[0].close_rc == 0 || results[0].handle < 1) {
            results[1] = run_case(ATHAN_AUDIO_USER_SYSTEM, ATHAN_AUDIO_PORT_BGM, "BGM");
            if ((results[1].close_rc == 0 || results[1].handle < 1) && lookup_rc == 0 && user >= 0) {
                results[2] = run_case(user, ATHAN_AUDIO_PORT_MAIN, "USER");
            }
        }
    }
    unsigned played = (results[0].frames > 0) + (results[1].frames > 0) + (results[2].frames > 0);
    char message[128];
    snprintf(message, sizeof(message), "Athan audio diagnostic COMPLETE - %u tone attempts", played);
    probe_notify(message);
    int n = snprintf(report, sizeof(report), "ATHAN_AUDIO_DIAG pid=%ld init=%d uinit=%d lookup=%d", (long)getpid(), init_rc, user_init_rc, lookup_rc);
    if (n < 0 || (size_t)n >= sizeof(report)) return 1;
    size_t used = (size_t)n;
    const char *labels[3] = {"main", "bgm", "user"};
    for (int i = 0; i < 3; ++i) if (append_result(report, sizeof(report), &used, labels[i], &results[i]) != 0) return 2;
    if (used + 1 >= sizeof(report)) return 3;
    report[used++] = '\n';
    /* User IDs, process names, credentials and addresses are never printed. */
    (void)write(STDOUT_FILENO, report, used);
    close(STDIN_FILENO);
    close(STDOUT_FILENO);
    close(STDERR_FILENO);
    return 0;
}
