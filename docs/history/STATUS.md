# Project status

Last updated: 2026-12-07 (Europe/London).

## Current phase

The experimental Adhan service is installed and tested on PS5. Offline city search, prayer schedules, dashboard bell controls and both Mihrab themes are in place. The user confirmed the dark ring is gone in light mode. Next verify a fresh installation of the bundled city database separately from in-place updates. Autostart remains deferred.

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

The [PS5 browser launcher](compatibility/ADHAN_PS5_BROWSER_01.md) is installed. The user confirmed the PS5 page opened and the controller could edit inputs. The native Adhan screen appears before the browser. Next investigate a browser-only Media shortcut that can start or find the service when selected.

Removed both [browser test](compatibility/ADHAN_BROWSER_SHORTCUT_01.md) folders on 2026-12-07. Adhan remains installed. Check for a repeat notice on the next ShadowMount Plus start.

The [menu overlay launcher](compatibility/ADHAN_PS5_BROWSER_01.md#menu-overlay-test) is installed. The user confirmed the prayer settings page appeared over the faded PS5 menu. The scheduler build is unchanged. Next verify a launch with the service deliberately stopped.

The [automatic prayer times preview](decisions/AUTOMATIC_PRAYER_TIMES.md) now offers an optional angle-based summer twilight rule. All five prayer times matched the independent reference within three minutes on two London test dates. Next port the calculator and settings to the native PS5 scheduler and check the same fixtures there.

The [native automatic preview](compatibility/ADHAN_AUTOMATIC_PREVIEW_01.md) passed on the PS5. Both public reference days matched to the minute and the isolated service saved and read back an automatic city configuration. Next prepare the installed Adhan upgrade with settings backup and rollback, then test automatic scheduling from the Media tile.

The automatic build is installed in the existing Adhan Media tile. Both executables passed hash readback and the user confirmed the automatic settings control was visible on both browsers. Original settings and reminder history were restored after the gameplay trial aborted before delivery. The subsequent restart did not answer on port 18080. Next observe the tile launch, verify reachability, and finish the automatic gameplay reminder test.

The Media tile relaunched successfully. In active gameplay the service calculated and showed a temporary automatic Isha at 18:08 UTC as the next reminder, but it did not report delivery during the polling window. The original records were restored and Adhan was stopped. Next capture the scheduler status and ledger before cleanup on an authorized timed diagnostic.

The user reported that no popup appeared in gameplay. A host test using the native C scheduler and generated timezone data with a simulated clock selected automatic Isha at the calculated minute and did not repeat it. The hardware failure remains unexplained. The next console diagnostic needs the live scheduler status and saved reminder record before cleanup.

The 2026-12-06 diagnostic took a fresh private snapshot before changing settings. The existing ledger covered all five prayers for the current UTC civil date, so the retry used a synthetic location and a timezone already on the following civil date. The PS5 recorded the new revision without claiming the prayer. Its recorded apply time was 139 seconds later than the development host's setup time, and the next reminder was not on the expected civil date. The test stopped and restored both original files with verified readback. The first restart attempt found Adhan absent while ELF Loader was reachable. A deliberate Media launch restored reachability. Next schedule using the measured offset and confirm the future due time against the PS5's recorded apply time.

2026-12-06. The clock-adjusted gameplay diagnostic passed. On the existing Media build, Adhan calculated Dhuhr using a temporary synthetic location, showed it due 107 seconds after the console accepted the settings, persisted its claim, and reported a successful send. The user confirmed the popup and audible blip in active gameplay. The measured clock difference was again 139 seconds. Restored and verified the two fresh pre-test records and stopped Adhan. No console binaries changed, commit or push. Next verify one automatic reminder starting from the Media tile after a full reboot, then evaluate optional startup and duplicate-instance behavior.

## Next reboot test

The user reports that a full power cycle requires their usual homebrew startup first. The reboot test starts after that setup is ready and ELF Loader is available. Open Adhan from Media, then confirm one automatic prayer reminder during active gameplay. Automatic startup before homebrew initialization is outside this test. Any optional auto-start should run as part of the existing homebrew startup and be tested separately.

On 2026-12-06 the PS5 recorded the test settings about 139 seconds (2 minutes 19 seconds) ahead of the development PC on two checks. This is a measured difference for that session. For future timed tests, measure again and confirm that the due time is still in the future on the PS5 when the settings take effect.

## Post-reboot Media test

2026-12-06. Post-reboot Media test passed. The user confirmed a full PS5 restart followed by their usual homebrew setup, opened Adhan from Media and entered active gameplay. The installed service read the original manual settings and scheduled one temporary automatic Dhuhr using a synthetic location. Dhuhr was due 82 seconds after settings took effect on the console. The service persisted the claim and reported a successful send. The user confirmed the popup and audible blip. The PC-to-console check again showed the PS5 ahead by about 138 seconds. Restored and read back both pre-test files, then confirmed Adhan was stopped. No binary change, commit or push. Next evaluate optional startup after homebrew initialization and verify that opening the Media tile reuses the same service.

The release design now calls for a default-checked **Start Adhan with homebrew** option on supported setups. The post-reboot Media launch passed. Next verify automated startup registration, one running service after opening the tile, and disabling auto-start. See [the startup decision](DECISIONS.md#d014--start-adhan-with-homebrew-by-default).

## Payload Manager Autoload trial

2026-12-06. Prepared an ignored, hash-verified copy of the exact Adhan service used in the successful Media test for a temporary Payload Manager Autoload trial. The console answered the documented read-only info request as Payload Manager 0.6.6, API level 1. Its public API documents installed-payload status, update and launch, and has no startup registration endpoint. Use the supported Autoload UI for the compatibility trial. Next add only the Adhan test entry, start Payload Manager after reboot without opening Adhan, and compare the service process before and after opening Media. Remove the test Autoload entry afterward. No console files or startup settings changed.

## Active work — Adhan reminder status

Auto-start and the default checkbox are deferred at the user's request. The settings page now distinguishes disabled reminders, no upcoming reminder, a stopped service and a lost connection. It clears stale delivery messages and prevents overlapping status checks. The host suite and native service build passed. Next use the updated page on a PS5 build and verify schedule updates, stop and connection recovery in the PS5 browser.

## Adhan status page on PS5

2026-12-06. Installed the updated status-page service in the existing Adhan Media tile. The replacement service SHA-256 was 0495b673e7ba0ab3f706bf6eb18337f7b3a0f71e454da936da6be89715af92ab. Verified the private backup and confirmed the launcher and other package assets already matched. Replaced only the service and verified readback. The settings and reminder records matched the backup at installation. The regular service served the revised page and provided an upcoming reminder from the existing schedule. In the PS5 browser the user saved the same fields, confirmed the next reminder remained visible, and confirmed that Stop Adhan showed the stopped state. An unexpected connection loss and recovery remains untested on the PS5. Auto-start remains deferred. No commit or push.

## Wide layout for automatic settings

Wide browser windows show the calculation controls beside the five prayer rows. Smaller windows stack the groups. The Media package cross-built successfully. Next check screen fit and controller focus in the PS5 browser after an authorized update.

The wide layout now opens in dark mode by default. The page offers a light theme and remembers the selection in browser storage when available. Chrome verified switching and persistence. The updated package awaits a PS5 browser check.

## Wide layout and dark theme on PS5

2026-12-06. Installed the wide-layout, default-dark Adhan build at the user's request. Confirmed Prospero Manager was reachable and the Adhan listener was down. Backed up the existing service and both data records privately. Replaced only the service executable in PPSA97943. Verified the new service SHA-256 eb31105f5f860512fce8e6d69e02e4105c6d601e65d3c2a22307818a1228b37d on readback. The other package files were already identical and both data records still matched the backup. Next open the Media tile and check the default theme, automatic layout and controller focus on the TV. No commit or push.

## English and Arabic settings

The page offers an English/Arabic selector, right-to-left Arabic layout and a per-browser language preference. The host suite, Chrome interaction check and Media package build passed. Next validate Arabic rendering and controller navigation on the PS5 after an authorized update.

## Bilingual service installation on PS5

2026-12-06. Installed the bilingual Adhan service in the existing Media tile at the user's request. Stopped the running Adhan service and confirmed the listener closed, then made a private backup of the service and both data records. Replaced only the service executable. Readback matched SHA-256 6ea74b49ff0750dd3cd739f62e9212f204c027a14c53c26cd6a0f805753733db. The saved settings and reminder history still matched the backup. Next open the Media tile and verify the language menu, Arabic layout and controller focus on the TV. No commit or push.

The page now uses larger Arabic text and a timezone dropdown with built-in choices and custom entry. Preset cities display their assigned timezone. The host suite, Chrome interaction checks and PS5 build passed. Next verify the dropdown and Arabic text with the PS5 controller after an authorized update.

## Arabic-default service on PS5

2026-12-06. The user chose Arabic as the default and authorized installation. Updated tools/prayer-preview.html to start in Arabic and right-to-left for browsers without a saved choice. Local checks verified that Arabic is the default and an explicit English preference is preserved. All 58 host tests passed and the Media package cross-built. Stopped the previous service, took a verified private backup and replaced only the Adhan service in PPSA97943. Readback matched SHA-256 47741dd897f9bf8be8236ab00ca22abba29fa0350754295620fd149ec185b546. Both persistent records still matched the backup. The build includes the larger Arabic text and timezone dropdown. Next open the Media tile to verify the Arabic layout and dropdown with the PS5 controller. No commit or push.

The settings page now uses larger English text, a compact header and next-reminder strip, a separate prayer-times panel, and a centered footer for storage status. The timezone menu shows common zones and the saved choice. It offers search by city or timezone, with optional typed entry and selected Arabic city aliases. Checks passed locally. Next verify controller navigation, viewport fit and search on the PS5 after an authorized installation.

## Settings layout and timezone search on PS5

2026-12-06. At the user's request, installed the tested compact settings layout and timezone search in the existing Adhan Media tile. Verified a private backup of the old service and both saved records before replacing only the service executable. Readback matched SHA-256 95e3abe5ec2f752fde6db6d1d765f263837c8c0fc2a95d6fa3c5a1cec77a41e9. Both saved records still matched the backup. Next open the tile and check title visibility, dropdown navigation and timezone search with the PS5 controller. No commit or push.

## City-first setup

Installed the city-first build in the existing Adhan tile. Fresh settings open a city search and a read-only schedule preview. Existing settings open the reminder summary and can be edited through Change settings. Local host and Chrome checks passed. The console service readback and persistent files were verified. Next check the returning-user summary with the PS5 controller. A fresh-console setup test needs separate settings storage so it can preserve existing data.

## Arabic timezone labels, reminder bells, and reset

Installed and readback-verified on the PS5. Arabic timezone labels use offline CLDR city names while retaining the IANA values used by the scheduler. Reminder bells show enabled and disabled states on the summary and are editable in settings. Reset setup clears saved location, times and choices only after confirmation and returns to city setup. The reminder ledger is retained to prevent duplicate alerts. Next check controller focus, the labels and the reset flow on the TV. The console configuration was preserved during installation.

## First-run setup follow-up

The user confirmed reset works on the PS5 and reported blocked city results and an unclear manual path. The installed follow-up adds Casablanca, searches city and country in both languages, places results above the search field, and separates custom coordinates from manual entry. Empty manual setup saves are blocked. Next verify the PS5 on-screen keyboard and controller focus in city search.

Test notification now sends Arabic or English text according to the browser UI language. Reminder bells have a clearer rim, clapper and slash. Local verification and PS5 readback passed. Next confirm Arabic shaping and the revised bell appearance on the TV.

## City results below the search field

2026-12-07. The user confirmed the PS5 keyboard opens above the focused city search and covered results placed above the field. Moved results and search feedback below the input in tools/prayer-preview.html and updated the project specification. All 58 host tests passed. Chrome confirmed that results appear below the focused field, searching keeps focus and Casablanca still previews. Cross-built and installed only the service; readback matched SHA-256 80d23f076ffbc6a673c631b9098da8aa25ddc4d1d9f7bce397e25a9c6fff34d1. Both console data records matched the private backup. Next verify that the PS5 on-screen keyboard leaves the lower results visible. No Git commit or push.

## Side-by-side city search and bell buttons

2026-12-07. At the user's request, adjusted tools/prayer-preview.html so on wide screens the city search and results each use about half the available width, with results physically on the right in both languages. Narrow screens stack. Editable bells have a button border and focus highlight. Updated the specification. All 58 host tests passed. Chrome checked both languages and viewport widths, city selection, bell border, focus and toggling. Cross-built and installed only the service, verified SHA-256 221520f8af9f1bcb95e7bd6b72ef5f3d40129f1cb395ba095b9848b3e214a614 on readback, and compared both saved records with the private backup. Next check the PS5 keyboard and controller on the TV. No Git commit or push.

## Mirrored Arabic city search

2026-12-07. The user confirmed the side-by-side layout was better and requested that Arabic mirror it. Updated tools/prayer-preview.html and the specification. Wide Arabic shows search on the right with results on the left. English keeps search on the left. Narrow layouts still stack. The 58 host tests passed, Chrome verified both directions and narrow layout, and the PS5 build succeeded. Installed and readback-verified SHA-256 dae3055ca275e95cdb3129104a7c4f49dc951c2241d42046b86a30db6334078f. Both console data files matched the private backup. TV keyboard placement remains to be checked. No Git commit or push.

## Expanded offline city catalog

2026-12-07. Expanded the offline city catalog from 7 to 921 presets across 244 countries and territories. Retained the existing preset IDs and coordinates. Selected national capitals and populous places from a GeoNames snapshot, with Arabic names where available and CLDR territory labels. Both services now use tools/adhan-cities.json, with tools/build-adhan-cities.py generating the C header. Initial and filtered city lists stay short, and the settings menu retains the saved selection. All 58 host tests passed. Chrome verified the default list limit, Arabic country search, exact city priority and editing with a saved city. A native test read all 921 options and previewed Tokyo, Toronto, Istanbul, Nairobi and Sydney without saving. The first full-catalog service was 528,960 bytes and exceeded the existing 512 KiB package limit. Omitted release debug information and successfully rebuilt within the limit. Installed only the service and verified readback SHA-256 419c01ff2ed6fdea77696ad574e131bfca57eb2a07e1f9dcd3958c6a06d469cf. Both saved records matched the private backup. Next verify first load and city searching with the PS5 controller. No Git commit or push.

## 2026-12-07 - 50,000 presets installed
[Console readback passed](compatibility/ADHAN_CITIES_01.md). Adhan was stopped for replacement. Next reopen from Media and check Cambridge UK search and preview. Arabic aliases are incomplete, and identically named towns in one country may share a label.

## 2026-12-07 - City namesakes
Region labels installed and verified by readback. Reopen Adhan and search Cambridge to check four distinct US states on TV. Some regions use local names in Arabic mode.

## 2026-12-07 - Settings city preview
[Updated service installed](compatibility/ADHAN_CITIES_01.md). Reopen Adhan and verify the search buttons and unsaved preview on TV.

## 2026-12-07 - Dashboard installed
[Service replacement verified](compatibility/ADHAN_CITIES_01.md). Next reopen Adhan from Media and verify the countdown, five cards and modal city selection with the TV keyboard.

## 2026-12-07 - Larger dashboard text
[Larger text installed](compatibility/ADHAN_CITIES_01.md). Reopen Adhan and check readability from the usual viewing distance.

## 2026-12-07 - Arabic spelling and typo matching
[Search update installed](compatibility/ADHAN_CITIES_01.md). Next reopen Adhan and check that the shorter Arabic spelling for Cambridge shows all seven locations in the TV picker.

## 2026-12-07 - Dashboard bells and Back
[Service update verified](compatibility/ADHAN_CITIES_01.md). Reopen Adhan and check dashboard bell focus, persistence and physical Circle navigation.

## 2026-12-07 - Mihrab theme
[Mihrab installed](compatibility/ADHAN_CITIES_01.md). Reopen from Media and check the pattern on TV in dark mode.

## 2026-12-07 - Light Mihrab
[Light Mihrab installed](compatibility/ADHAN_CITIES_01.md). Next reopen Adhan and check the light pattern and gold text from normal TV viewing distance.

## 2026-12-07 - Next reminder glow
[Opaque gradient installed](compatibility/ADHAN_CITIES_01.md). Check for a dark ring behind the next reminder in light mode on TV.

## 2026-12-07 - Dashboard checkpoint
[Light mode verified on TV](compatibility/ADHAN_CITIES_01.md). See Current phase for the next verification step.
