# Console setup: user-reported baseline

Recorded: 2026-12-04 (Europe/London). Evidence: USER-CONFIRMED from the project conversation; no device inspection or upstream verification performed for these details. A subsequent [hello-world retry](C01_RETRY_01.md) produced a user-observed notification and responsive PS5; C01 is PARTIAL pending independent exit evidence. Remaining probe criteria are untested.

| Item | Reported value | Evidence limits |
|---|---|---|
| Firmware | 13.60 | Previously reported; not read from console |
| kstuff | kstuff-ng 1.03 | User-reported version; binary hash/source release not recorded |
| WebKit autoloader | 0.8.4 | User-reported version; exact project/source release not identified |
| First startup step | Load NanoDNS | Spelling as reported; exact component, version and role not established |
| Mount component | Shadow Mount Plus 1.7 beta 12 | User-reported version; source/binary not inspected |
| ELF loader | elfldr.elf v0.28, assumed at user request | ASSUMED / UNVERIFIED: not identified from a page, binary or running console; believed to load automatically |
| Loader port | TCP 9021 | Earlier user-reported context; not checked on device |
| First audio test route | TV / HDMI | User preference; output behavior untested |
| Recovery used by user | Force shutdown, restart PS5, then repeat startup flow | Reported fallback for freezes; not a validated recovery result for these probes or a guarantee of safe recovery |

## Reported startup sequence

1. Start PS5 and load NanoDNS.
2. Load kstuff-ng 1.03.
3. Wait a little; no exact duration reported.
4. Load Shadow Mount Plus 1.7 beta 12.
5. ELF loader is believed to be loaded automatically somewhere in this sequence; its timing and identity are not confirmed.

Keep the user's description intact. Do not infer that the WebKit autoloader version identifies an elfldr version, or equate the installed loader with our pinned upstream source reference. Do not replace working console components merely to match local references.

## Remaining preparation

For planning, use elfldr.elf v0.28 as an explicit user-requested assumption. Do not label it verified or equate it to the pinned loader source reference. A release/page link or binary hash can resolve the evidence gap later. The console LAN address was supplied privately and is stored only in ignored .local/private/console.json; never copy it into tracked records, logs or GitHub.

Before any target interaction, use the privately supplied address only after confirming it is still current, confirm the normal startup sequence is complete and the console is ready, and obtain explicit authorization to send the identified minimal hello-world ELF. Do not store the address in tracked files. The user confirmed readiness and authorized the initial hello-world test, then reported elfldr had not been enabled after the connection refusal. After enabling it, the user requested one retry. The transfer completed and the user observed the notification and a responsive console; see [C01 retry](C01_RETRY_01.md). No network scan or automatic resend occurred.

Audio follow-up: user confirmed home-menu/HDMI-TV context and normal audible PS5 audio at the same volume, but no tone from the first audio probe. COMPLETE appeared and PS5 remained responsive; the probe PID was independently absent afterward. See [C06 TV result](C06_TV_AUDIO_01.md). These reports supersede the earlier untested-route preference only for this attempt; headset/game mixing remain untested.

Observed service updates: during native-app deployment, ShadowMount API reported 1.7beta12/API v1 and Prospero Manager status reported 1.1; these are device API version strings, not binary hash verification. The new [native sound-test app](NATIVE_AUDIO_APP_TEST_01.md) was collision-checked/staged/registered and the user confirmed audible foreground tone, normal closure and continued normal console/audio behavior. Game coexistence remains untested.
