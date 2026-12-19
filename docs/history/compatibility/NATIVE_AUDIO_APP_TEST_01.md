# Native app-context sound test 01 — audible foreground playback

Date: 2026-12-04 (Europe/London). Result: foreground app launch/audio PASS by user observation; normal menu closure and continued console/normal audio confirmed by user. Background/gameplay coexistence is NOT TESTED. This is a feasibility result, not the completed Athan service.

## Authorization and exact artifact

The user explicitly requested testing the already-built standalone app and started Prospero Manager when asked. This authorized the collision preflight, staging the new title and manual user launch/closure. It did not authorize changing installed games, overwriting another title or publishing anything.

- Title: Athan Audio Probe, PPSA97941, media category.
- ZIP SHA-256: 72fc406c34b94b28bb504a55f2358144414d16d07966e6c7ff8f2737caae1600.
- Main eboot.bin SHA-256: 88a66dd34db16a2599271674f819db60d5021a90f8daa56e1464bd683491a004.
- Runtime SHA-256: e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036.
- Source/build identity: [build manifest](native-audio-app-build.json), [local build record](NATIVE_AUDIO_APP.md). Its installed=false/console_tested=false fields describe build-time provenance; this test record supplies the later deployment evidence rather than rewriting that frozen snapshot.
- No source or waveform changes were made between the reviewed local build and this test.

## Observed service versions and source contracts

Prospero Manager was initially unavailable on its source-documented port. The user started it; its status API then reported version 1.1 and privileged=true. ShadowMountPlus version API reported 1.7beta12/API v1. Earlier firmware 13.60 and kstuff-ng 1.03 remain user-reported, not independently read from the console. elfldr v0.28 remains assumed. No console model or binary hashes were obtained.

Inspected the matching manager [v1.1 tag source](https://github.com/notmaj0r/ProsperoMgr/tree/9dd11c5efc7f36bb85b3319348434e071ac99b21) instead of applying a newer API contract. Its native file API creates directories, uploads a complete synced sibling before rename, sets direct-upload permissions, and refuses an existing destination unless overwrite is requested. Used no overwrite flag. Matched [ShadowMountPlus 1.7beta12](https://github.com/drakmor/ShadowMountPlus/tree/cef1579a496240f14d0aad28397b02f283a25b7a) scan/config/API source. API version strings identify observed behavior, not cryptographic equivalence to those source tags.

## Preflight and staging performed

Read installed title IDs, the /data/homebrew directory and ShadowMount game snapshot; PPSA97941 was absent in all relevant collision checks, including named same-ID images. Full library responses/configuration stayed only in ignored private local files. No library/account list was printed or pushed.

ShadowMount settings returned an empty custom scan-path list. The initial literal membership check was false because the list had no overrides; the exact-tag source confirmed its built-in roots include /data/homebrew via DEFAULT_BACKPORT_SCAN_PATH. This was not a reason to change scan settings. No manual-path addition or scan-root edit was performed. A local shell quoting error during schema inspection was corrected by reading the saved JSON locally; it caused no console mutation.

Created only:

```text
/data/homebrew/PPSA97941/
  sce_sys/icon0.png
  sce_sys/param.json
  sce_module/libc.prx
  eboot.bin
```

Used the existing manager's HTTP-native file API, not an assumed FTP service. Set the new title's directories/files to the reviewed permission profile. Uploaded icon/runtime/executable first and param.json last, so no incomplete metadata was deliberately published. Downloaded each completed file back and matched its byte length and SHA-256 to the local manifest. Four of four files verified. No existing title was overwritten. The private staging script uses an exclusive attempt record and fresh collision checks; no automatic retry or cleanup deletion occurred.

ShadowMount's target-only games/info query subsequently reported PPSA97941 named Athan Audio Probe, installed=true, managed=true, source_available=true, mounted=false before launch. Automatic registration succeeded; no direct shell-database edits, global config changes, unrelated payload sends or forced scan were needed.

## User-observed result

After instructions to launch the new native app, wait about three seconds and listen, the user selected: App opens and tone is audible.

After instructions to close through the PS5 menu, the user selected: Closes normally; PS5 and audio are fine.

These observations establish one successful foreground audio test and normal user-observed closure on the reported stack. No route values, API return-code screenshot, exact launch/exit timestamp, process ID, audio recording or independent post-close process listing was captured; do not invent them. The code gates playback on state/gain/route and emits the same quiet one-second waveform, but numeric screen results were not reported by the user. Successful sound is physical user evidence, not merely inferred from API acceptance.

## Interpretation and next experiment

The app-context path produced audible sound where repeated bare-ELF attempts were inaudible. Native title registration/context and initial-user opening differ from the payload path, so this supports the app-context approach without isolating a single platform permission as the proven cause. It does not show that the helper will retain audio focus or runtime while a game is active.

Next design a controlled game-coexistence variant with a single delayed quiet tone. Its timing/audio work must not depend solely on drawing frames: loss of foreground video activity could otherwise stop the render callback and confound an audio-capability test. Use inspected worker/timer interfaces, bounded behavior and clear post-test state. Prepare/review the changed artifact before a separately authorized gameplay test. Do not resend the current app repeatedly to infer background behavior, silently increase volume, adopt a production helper architecture, or downgrade the original Athan audio objective.

The app folder remains installed/staged as a test artifact. It was not removed after user closure. Any removal/unregistration is a separate explicit action; do not run broad undeploy/uninstall routines. Sensitive connection settings, full library/configuration and raw API records remain under ignored .local/private/. No commit, GitHub push, game modification or system-volume change occurred.

## Removal

2026-12-05. The user requested removal of the obsolete Athan Audio Probe. Verified the exact title PPSA97941, its unmounted state, the source path and the four staged files. ShadowMount's title-specific source deletion completed with four of four files processed. The installed list still showed the title, so requested uninstall for PPSA97941 separately. Afterward the source directory was absent, ShadowMount returned 404 for that title, and Prospero Manager's installed list no longer contained it.
