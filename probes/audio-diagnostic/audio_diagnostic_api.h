/* SPDX-License-Identifier: GPL-3.0-or-later
 * Interface facts cross-checked against OpenOrbis headers at
 * 0a1aaf9dd4a92695538bdeb09fb056d06dd11725 and PS5_DevTools audio2.c at
 * e225e022565ae43afacfecdd272037f1752d2803. No implementation copied.
 * PS4 declarations alone are not proof of PS5 ABI compatibility.
 */
#ifndef ATHAN_AUDIO_DIAGNOSTIC_API_H
#define ATHAN_AUDIO_DIAGNOSTIC_API_H
#include <stddef.h>
#include "../audio-tone/audio_api.h"
#define ATHAN_AUDIO_PORT_BGM 1
#define ATHAN_AUDIO_STEREO_MASK 3
#define ATHAN_AUDIO_UNITY_GAIN 32768
struct athan_audio_port_state {
    uint16_t output;
    uint8_t channel;
    uint8_t reserved;
    int16_t volume;
    uint16_t unknown;
    uint64_t flags;
    uint64_t reserved2[2];
};
_Static_assert(sizeof(struct athan_audio_port_state) == 32, "Port-state ABI size");
_Static_assert(offsetof(struct athan_audio_port_state, flags) == 8, "Port-state ABI alignment");
int32_t sceAudioOutGetPortState(int32_t handle, struct athan_audio_port_state *state);
int32_t sceAudioOutSetVolume(int32_t handle, int32_t mask, int32_t *volume);
int32_t sceUserServiceInitialize(void *);
int32_t sceUserServiceGetForegroundUser(int32_t *user_id);
#endif
