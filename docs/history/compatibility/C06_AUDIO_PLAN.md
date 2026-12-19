# C06 — Quiet native audio probe ready for review

Date: 2026-12-04 (Europe/London). Status: cross-built/host-checked candidate subsequently sent once with user authorization. APIs succeeded but the user heard no tone; see [first TV test](C06_TV_AUDIO_01.md). TV/HDMI was selected and normal PS5 audio audible. C06 audibility remains unmet; game mixing and cancellation remain untested.

## Source basis

Reviewed the PS5 SDL audio backend at [ee4c47dc0d617b3bc8f35108f9956baf228a1322](https://github.com/ps5-payload-dev/SDL/tree/ee4c47dc0d617b3bc8f35108f9956baf228a1322/src/audio/ps5). It opens a native MAIN output through sceAudioOutInit/Open/Output/Close, using 48 kHz mono/stereo PCM. The backend explicitly treats sceAudioOutOutput as blocking. Header declarations/constants informed the minimal adapter, with the upstream zlib notice preserved and alterations marked. No SDL library was installed or linked. The SDK supplies libSceAudioOut stubs but no typed audio header was found in its include tree.

Reference revision is recorded separately in tools/audio-reference.lock; application backend selection remains provisional. Source existence and a successful link do not prove audio permissions, routing or mixing on this console.

## Concrete candidate

Build with `make audio-tone`:

- Artifact: build/probes/audio-tone/audio-tone.elf, 115024 bytes.
- SHA-256: dd9c36be69172a1f63a21e0268abe9788e5918bf25fbecb7234c70fe182bb658.
- Manifest: [c06-audio-build.json](c06-audio-build.json).
- Native imports include libSceAudioOut.sprx plus the SDK's kernel/libc/network defaults.
- Requests one 48 kHz signed-16-bit stereo MAIN stream with 256-frame blocks.
- Generates a 1 kHz sine for 48000 sample frames, peak 512/32767 (about 1.56%, -36 dBFS), with 10 ms fades. Last partial block is zero-padded; one extra silent block is output, then the owned handle closes.
- 188 tone/padded blocks plus one silent block: 48384 submitted frames on success, about 1.008 seconds if output is paced as the upstream implementation expects. No external recording or decoder.
- Bounded stack buffers; no file writes, extra listener, global/system volume change or route-control call.
- Reports init/open/output/close results, PID and the 48128 tone/padded frames (the final 256-frame silent block is additional) through one allowlisted diagnostics line. Separate start/completion notifications aid observation. Failed open never closes an invalid handle; output failure breaks and closes the owned handle.

API calls may block; this is a finite stream, not a validated watchdog or externally cancellable audio service. Do not claim C12 stop control from the stream naturally ending. A backend failure cannot guarantee no system side effects until actually tested. App-sample amplitude does not determine the TV's physical loudness; retain an ordinary comfortable low TV setting rather than changing global volume from the probe.

## Host verification

Two clean final ELF builds match. Five tests compile the actual probe source with a fake audio/notification backend under GCC address/undefined-behavior sanitizers. They verify stereo equality, peak bound, fade endpoints, exact frame/block count, zero padding/drain, no output after init/open failure, cleanup after output failure, and close-failure reporting. These validate sample generation/control flow, not real PS5 behavior. An initial host compile exposed reliance on pid_t being indirectly defined; adding sys/types.h fixed it. The final cross-build still passes -Wall -Wextra -Werror.

## Next console experiment

With applicable user authorization and TV/HDMI ready, send this identified candidate once, receive its final allowlisted diagnostics and ask whether one quiet tone was audible, it stopped, and the PS5/game audio remained normal. Start outside gameplay to establish the route; a separately recorded during-game test is needed to prove coexistence. Do not infer successful mixing from successful initialization. Follow with a PID observation if execution returns; avoid automatic replay or repeated volume escalation if inaudible. Headset, mute behavior, long licensed sample and explicit cancellation are later independent checks.

## First console result

The one authorized home-menu send returned init=0, positive handle, output=256 and close=0; user saw COMPLETE but heard no tone, with PS5 responsive. Observer subsequently found PID 146 ABSENT. No replay or gain change occurred. The planned audibility criterion did not pass; next investigate source-based port/gain/context behavior. See [C06_TV_AUDIO_01.md](C06_TV_AUDIO_01.md).
