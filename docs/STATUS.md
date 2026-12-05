# Project status

Last updated: 2026-12-04 (Europe/London).

## Current phase

M0a bootstrap complete; M0b feasibility in progress. User-authorized hello-world and bounded Lies of P heartbeat tests have console evidence. The user subsequently authorized transfer diagnosis and termination checks. Full application design and implementation remain provisional.

## Established evidence

| Capability | Result and scope |
|---|---|
| Local toolchain | Ubuntu 24.04.5 amd64/WSL2; pinned SDK builds with project-local Clang/LLD 18.1.3; no system package changes |
| Hello-world | User saw notification, console responsive; initial specimen's exit status was not independently observed |
| C02 short-run process survival | PASS for one approximately three-minute run across user-reported Lies of P launch/play/exit, after sender disconnect; PID independently PRESENT twice |
| C02 termination | PASS for this run: COMPLETE/stopped notifications/responsiveness confirmed by user; later bounded process snapshot reported PID 106 ABSENT; no exit code or exact exit time |
| C04 notifications | Limited PASS: user saw English notifications before/during/after that game sequence |
| Loader responsiveness | Empty-request check and subsequent full observer sends succeeded; earlier send stall not reproduced, root cause unknown |
| Native app-context experiment | PPSA97941 collision-checked, staged with 4/4 hash readbacks and automatically registered. User confirmed app opens, tone audible and normal menu closure; PS5/normal audio fine. Foreground PASS only |
| C06 audio | Bare-ELF audio remains unresolved; native foreground playback now works. Earlier payload evidence: first tone inaudible; later MAIN/BGM ports report route 0 even after per-handle gain; active-user open and focus association fail. Diagnostic PIDs 148/149 independently ABSENT. No samples played by those diagnostics. Two later user-requested original-tone repeats were also inaudible; PS5 responsive |

Sources, artifacts and limitations: [toolchain guide](deployment/toolchain.md), [C01 notification](compatibility/C01_RETRY_01.md), [C02 run](compatibility/C02_HEARTBEAT_01.md), [exit/transfer follow-up](compatibility/C02_EXIT_RECOVERY.md), [audio candidate](compatibility/C06_AUDIO_PLAN.md), [first TV audio result](compatibility/C06_TV_AUDIO_01.md), [routing diagnosis](compatibility/C06_ROUTING_DIAGNOSTICS.md), [successful native app test](compatibility/NATIVE_AUDIO_APP_TEST_01.md).

## Baseline and privacy

User reports firmware 13.60, kstuff-ng 1.03 and WebKit autoloader 0.8.4. Service APIs now report ShadowMountPlus 1.7beta12 and Prospero Manager 1.1; binary/source hashes of installed services remain unknown. Installed elfldr v0.28 is assumed at user request, not binary-verified. Local SDK commit 6dfb63e80473652badecb1bbe56897a884fd0733 and loader reference 569a642092ede64a5fc15f5f859d810bc20fe6e3 are pinned. See [console setup](compatibility/CONSOLE_SETUP.md).

Console address and raw outputs remain in ignored .local/private/. The private GitHub repository uses main as its default branch. The experimental branch holds the bootstrap and probe checkpoint. Keep basic privacy checks plus staged-diff review before any future authorized commit/push.

## Open gates and next action

The user authorized testing the new native app. Collision checks passed; the exact four-file package was uploaded under /data/homebrew/PPSA97941 via the running manager, each file read back and hash-verified, and metadata published last. ShadowMount automatically registered it. The user confirmed it opened and the tone was audible, then closed normally through the PS5 menu with console/normal audio fine. No numeric screen diagnostics or independent exit code were captured. The test folder/title remains present; no cleanup/unregistration was performed.

The user heard no tone and saw TONE WINDOW EXPIRED on returning to the probe. The worker reached its clock check after the allowed window and skipped AudioOut. Gameplay audio routing was not tested by this run. The timing build now displays the worker wake time in milliseconds. Local build and 46 existing tests passed. After Prospero Manager restarted, the timing executable was staged and verified by readback. The delayed foreground tone was audible. During Lies of P the user heard no tone and saw no notification. This build emits no notification at the tone deadline. Wake time, post-return status and app restart behavior remain unknown.

Forty-six host tests and package/hash/privacy validation pass. The frozen build manifest records the pre-deployment state; [NATIVE_AUDIO_APP_TEST_01.md](compatibility/NATIVE_AUDIO_APP_TEST_01.md) records current deployment/hardware observations. Detailed library/endpoint/config responses remain ignored and private. No installed games, system volume, scan-root settings or unrelated titles were changed. No commit or push.

Storage/timezone/clock validation, explicit cancellation, resource/soak criteria, single-instance ownership, long licensed audio and route coverage remain open. Do not ask the user to repeat the resolved audible foreground playback/normal closure observations or replay unchanged silent payloads. The earlier transport stall's cause remains unknown despite subsequent successes.

Current priority (2026-12-05). The user chose an ELF reminder with a system blip. The one-shot toast ELF is built. Sent once while the user reported Lies of P on screen. Notification API returned 0. The user did not observe the expected right-side popup and blip during gameplay. The same toast was sent on the home screen and returned 0. The user confirmed a right-side popup and an audible blip. See [gameplay attempt](compatibility/ELF_TOAST_GAMEPLAY_01.md).

2026-12-05: User confirmed the home-screen toast appeared on the right and played a blip. The same probe did not produce the expected result during Lies of P. The cause remains unverified. No further console actions were taken.

2026-12-05, 12:17:13 London time. User checked notification settings and confirmed active gameplay. No specific settings change was reported. Sent the same one-shot ELF once (attempt toast-gameplay-02). API returned ATHAN_TOAST rc=0. User confirmed no popup or blip. The home-screen control passed, but both Lies of P attempts missed the expected audible alert. The next diagnostic is whether the timed test entry was retained in notification history. The existing left-side ELF notification remains the observed in-game visual fallback. No code changes or push.

2026-12-05 notification history check. User saw one matching entry marked four minutes old and believed it was the home-screen test. The shared toast text and relative timestamp do not establish which send was retained. No separate gameplay entry was identified. The in-game blip remains unverified. If history attribution is needed, label each future probe distinctly. No code change, console send, or push.

2026-12-05. Built the [labeled A/B toast batch](compatibility/ELF_TOAST_GAMEPLAY_01.md#labeled-ab-batch). Next send once during confirmed active Lies of P gameplay, then record popup and sound by label and inspect history for missing toasts.

Sent once at 12:21:52 Europe/London during user-confirmed active Lies of P gameplay. All 114448 bytes were sent and both API calls returned 0. The combined result arrived in 4.284 seconds. The user confirmed both toasts popped up and played a blip during gameplay. Repeatability remains open after two earlier silent runs. Next confirm the simpler baseline in a separately timed single-toast run before relying on it.

2026-12-05. Both labeled single-toast probes are built and ready. Wait for active Lies of P gameplay with ELF Loader enabled before sending Athan single 1. Run Athan single 2 after a separate game relaunch.

Trial 1 at 12:26:25 Europe/London. Sent Athan single 1 once during active Lies of P gameplay after relaunch. The 114080-byte ELF returned ATHAN_TOAST rc=0. The user confirmed a popup and audible blip. Trial 2 awaits another relaunch.

Loading-screen send at 12:27:09 Europe/London. Athan single 2 returned ATHAN_TOAST rc=0. The user clarified the game was still loading, so this send is excluded from the active gameplay comparison. No popup or sound observation was reported. Built Athan single 3 with SHA-256 d96f5b7d950d0f4ce0520c955058d1944a170e1ea8435b4693e116d6b2b71c3a for the second active trial.

Trial 2 at 12:28:45 Europe/London. Sent Athan single 3 once after the user confirmed character movement in the second Lies of P session. The 114080-byte ELF returned ATHAN_TOAST rc=0. The user confirmed a popup and audible blip. Two separate active gameplay trials passed on this setup. The earlier silent runs remain unexplained. Next prepare a scheduled-reminder design using the baseline toast for review. No commit or push.

The experimental branch is the checkpoint for feasibility source, tests and redacted evidence. The [one-shot scheduled toast](decisions/SCHEDULED_TOAST_PROBE.md) passed eight fake-clock cases and [console trials at home and in active gameplay](compatibility/SCHEDULED_TOAST_HOME_01.md). The revised ELF also passed [cancellation](compatibility/SCHEDULED_TOAST_HOME_01.md#cancellation) and [delivery after transitioning from home into Lies of P](compatibility/SCHEDULED_TOAST_HOME_01.md#home-to-game-transition). Next prepare the scheduling design for configurable reminder times, duplicate prevention and restart behavior. The probe has only been validated for a bounded one-shot test on this stack.

The [manual prayer settings prototype](decisions/MANUAL_PRAYER_SETTINGS.md) runs on development loopback with five prayer times, per-prayer toggles, saved settings and a simulated Test notification button. The host suite covers settings saves, stale edits, restart, duplicate prevention, expiry and daylight-saving conversion. Next review the page on the development computer, then validate the console HTTP, pairing and storage mechanisms before LAN testing.

The [bounded PS5 HTTP notification preview](compatibility/HTTP_TOAST_PREVIEW.md) passed on port 18080 after port 8080 was found in use. The user entered the one-time code and confirmed the browser response, real PS5 popup and blip. A later read-only check found the listener process absent. Next design the persistent PS5 settings service, including owned storage and reusable pairing, then connect it to the five-prayer editor.

The old [Athan Audio Probe](compatibility/NATIVE_AUDIO_APP_TEST_01.md#removal) was removed at the user's request. Verified that both its four-file source folder and the PPSA97941 registration are absent. The [Media tile probe](compatibility/MEDIA_LAUNCHER_01.md) is installed as PPSA97942. It started the one-shot HTTP service, delivered a browser-triggered popup and blip during Demon's Souls, and found the same service PID after the tile was fully closed and reopened. The original TV code still worked. Next design persistent settings storage and reusable pairing for the five-prayer editor.

The [one-ELF Adhan installer](compatibility/ADHAN_INSTALLER_01.md) passed console setup. PPSA97943 appeared in Media automatically, all five files matched, and opening the icon started the test service. A fresh home-screen trial produced the browser Sent message, popup and audible blip. An earlier silent request and startup error remain unexplained. Next design persistent prayer settings and reusable browser pairing.

The earlier [PS5 Athan Launch Probe](compatibility/MEDIA_LAUNCHER_01.md#removal), PPSA97942, was removed at the user's request. Verified all five console files were deleted and the Media registration was absent.

The [revised Adhan icon](compatibility/ADHAN_INSTALLER_01.md#revised-icon) is packaged in the local installer and visible in Media. After the user restarted the PS5, ShadowMount re-registered the retained Adhan source. Both the icon hash and the user's TV observation matched the revised design.

The [PS5 settings storage probe](compatibility/ADHAN_STORAGE_01.md) passed. A fresh ELF process read sample settings after an atomic replacement. Next connect the five-prayer page to the verified storage approach and implement reusable pairing under the [settings design](decisions/PS5_SETTINGS_STORAGE.md).

The [agreed first-version scope](decisions/PS5_SETTINGS_STORAGE.md) drops browser pairing. The local paired preview remains an experiment. Next serve the five-prayer page from the PS5, save settings in app-owned storage, and verify they survive a service restart.

The [native settings page test](compatibility/ADHAN_SETTINGS_PREVIEW_01.md) passed on the PS5. The user saved a prayer time, heard the test blip, restarted the service, and confirmed their settings were still there. Next integrate the saved manual times with the scheduler and publish the settings service through the Media launch path.

The [bounded native scheduler](compatibility/ADHAN_SCHEDULE_PREVIEW_01.md) delivered one automatic popup and blip on the PS5 and persisted the reminder claim. A controlled restart inside two minutes reported no repeat and preserved the claim. The original settings were restored. The updated Media tile now launches this test and shows the saved schedule without a TV code. Next replace the three-minute test limit with a controlled long-running service and verify gameplay coexistence and clean shutdown.

The [long-running Adhan service](compatibility/ADHAN_LONG_SERVICE_01.md) is installed. It stayed reachable after more than four minutes and delivered an automatic popup and blip during Demon's Souls. The original settings were restored and the stop control closed the listener. Next verify extended runtime and the effect of rest mode before depending on unattended reminders.
