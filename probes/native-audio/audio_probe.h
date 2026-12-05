/* SPDX-License-Identifier: GPL-3.0-or-later */
#ifndef ATHAN_NATIVE_AUDIO_PROBE_H
#define ATHAN_NATIVE_AUDIO_PROBE_H
#include <stdint.h>
#ifdef __cplusplus
extern "C" {
#endif
struct native_audio_result {
    int32_t init_rc, user_init_rc, user_rc, user_open_rc, handle;
    int32_t state0_rc, gain_rc, state1_rc, output_rc, close_rc;
    uint32_t route_before, route_after, frames;
    int active_user, tone_attempted;
};
struct native_audio_result native_audio_run(void);
#ifdef __cplusplus
}
#endif
#endif
