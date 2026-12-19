# Decision log

## D001 — Durable project documentation

Date: 2026-12-04. Status: accepted (user request).

Use a root AGENTS.md for agent instructions, README.md as the entry point, PROJECT_SPEC.md for intended behavior, docs/STATUS.md for the current handoff, this file for decisions, and docs/DEVELOPMENT_LOG.md for dated session history. Use the conventional AGENTS.md filename so coding agents discover it.

Rationale: the user wants future sessions to recover project context from documentation without repeated explanation. Consequence: substantive work includes updating the log and status; behavioral changes also update the spec. No documentation-only change establishes runtime compatibility.

## D002 — Feasibility before application construction

Date: 2026-12-04. Status: accepted planning sequence (user accepted review recommendation).

Separate M0a toolchain bootstrap, M0b four minimal console experiments, and M0c remaining feasibility/design. See FIRST_MILESTONE.md. Process lifetime and audio during gameplay determine the viable architecture. Full implementation remains subject to design approval; deployment requires authorization.

Alternatives: building the complete web/configuration/prayer stack first would leave the main platform dependency unresolved. Remaining decisions include exact SDK, process/audio backend, pairing channel and controlled service shutdown.

## Proposed policies awaiting validation

The specification now describes a service-stop endpoint candidate and explicit configuration-edit scheduling behavior. These are proposals, not accepted SDK capabilities or implemented contracts. Validate platform support and review them before application implementation.

Pairing candidate: a short-lived code delivered through a validated console notification, exchanged under rate limits for a session credential. Randomness, notification visibility and reopening pairing require validation. Keep mutations closed if no safe bootstrap channel is available; see PROJECT_SPEC section 8. This remains proposed.

## D003 — Private GitHub repository and Ubuntu Git

Date: 2026-12-04. Status: accepted (user request and private-visibility selection).

Use bilalix/ps5-athan as a private GitHub repository and Ubuntu Git for the WSL filesystem. The user authorized committing and pushing the documentation work. Existing GitHub CLI authentication and credential configuration work; no account recreation is needed. WSL works through approved execution outside the restricted sandbox, so do not change system-wide security settings to address this observed failure. See DEVELOPMENT_WORKFLOW.md.

## D004 — M0a project-local pinned C toolchain

Date: 2026-12-04. Status: selected and locally validated within the authorized bootstrap work.

Use SDK commit 6dfb63e80473652badecb1bbe56897a884fd0733, Ubuntu LLVM 18.1.3 packages version 1:18.1.3-1ubuntu1, and source reference elfldr commit 569a642092ede64a5fc15f5f859d810bc20fe6e3. Check package hashes before extraction; build and install under ignored .local/, with outputs under ignored build/. Use the SDK's real Makefiles/compiler wrappers and its unmodified hello-world sample.

Rationale: Clang/LLD/llvm-config were absent, noninteractive sudo was unavailable, and a local setup avoids system changes. Inspected SDK source includes a 13.60 case but this is not physical-console evidence. The loader reference is not an installed-version claim. Do not run libcxx.sh or fetch C++ dependencies for this C-only milestone. Fresh isolated bootstrap and repeated local sample builds passed. Host runtime dependencies and build paths remain environmental inputs; this is not a hermetic build.

Alternatives: a floating binary SDK release or arbitrary desktop compiler command would obscure inputs; system-wide package installation was unnecessary. Application architecture, audio backend, console execution and public distribution/license selection remain undecided. See deployment/toolchain.md and THIRD_PARTY_NOTICES.md.

## D005 — Counted, bounded sender and independent exit evidence

Date: 2026-12-04. Status: implemented and tested under the user's transfer-diagnosis authorization.

Use counted 16 KiB sends with a 15-second total send deadline and explicit stage/queued-byte metadata, retaining a 5-second connect and 12-second receive bound. Do not retry automatically. Seven original sender regressions passed, and an eighth now covers safe audio-result parsing. Source framing matched the upstream loader; root cause of the earlier stall is unknown, not proven fixed by a longer timeout.

Treat KERN_PROC_PID ESRCH as a missing-PID indication, then use a bounded process snapshot to exclude a visible matching zombie record before reporting ABSENT. An actual console snapshot found heartbeat PID 106 absent. This supplies termination evidence but not exit status, exact time or full resource accounting. See compatibility/C02_EXIT_RECOVERY.md.

## D006 — Minimal native audio candidate for feasibility

Date: 2026-12-04. Status: locally built and host-validated candidate, not a final application backend or console-validated capability.

Use the native Init/Open/Output/Close interface documented by the pinned SDL audio source, with a minimal attributed adapter instead of installing/linking all SDL. Prepare a 48 kHz stereo 1 kHz sine, one second at peak 512/32767, 10 ms fades, one silent drain block and close. No global volume or route-control calls. Five sanitized host tests validate the actual sample-generation/cleanup code. Concrete artifact and limits are in compatibility/C06_AUDIO_PLAN.md. Console playback, game mixing and cancellation remain separate pending experiments.

## D007 — Do not treat audio API success as routed playback

Date: 2026-12-04. Status: evidence-backed feasibility constraint; launch-model options remain proposed.

The requested silent-audio fix investigation added explicit per-owned-handle unity gain, state queries, MAIN/BGM ownership comparison and a routing-only focus association. Actual console results still show output 0, active-user open 0x80260011 and association 0x809b00ff. No diagnostic samples were played and both PIDs were independently absent. Tests/code are useful diagnostics, not an audible-playback fix.

Keep Athan audio as an open requirement. Do not mark success, amplify blindly, inject into shell/game processes or downgrade scope based on these tests. Investigate an app-owned/registered helper only if the user accepts that feasibility branch; keep its game coexistence unproven until tested. See compatibility/C06_ROUTING_DIAGNOSTICS.md and decisions/AUDIO_LAUNCH_MODEL.md.

## D008 — Native title experiment, separate local build contract

Date: 2026-12-04. Status: user-authorized local feasibility build, not a production architecture decision or deployment approval.

Use native-app-boilerplate 00fa9f1688a7b331a8d8244ef423f4484370391a, its verified SDK v0.42 archive/zlib 1.3.2 and generated runtime in an isolated ignored cache. Preserve the existing payload SDK. Build a provisional media title PPSA97941 with an original icon, no selection audio and no elevation/update helpers. Inspect active-user audio routing in this different process context, with one unchanged quiet waveform attempt and visible diagnostics. Do not grant capabilities by assumption from the media category.

Retain the upstream renderer's menu-mediated closure because its source warns against return/exit; audio handle closure remains explicit. Do not claim the finite sound means a finite process. Collision/mount/upload/firmware checks are mandatory before deployment, and 13.60 remains untested. The output is a complete title folder/ZIP, not a raw loader ELF or retail package. Repeated local artifacts match and 46 host checks pass. See compatibility/NATIVE_AUDIO_APP.md.

## D009 — Registered app foreground audio is validated; background remains a gate

Date: 2026-12-04. Status: console-observed feasibility result after user-authorized staging/test.

PPSA97941 passed installed-title/source collision checks, its four files were hash-verified on readback, ShadowMount registered it, and the user confirmed audible tone plus normal menu closure and continued normal PS5/audio behavior. Prospero Manager API reports 1.1 and ShadowMount reports 1.7beta12. The local app artifact is unchanged from the reviewed build. See compatibility/NATIVE_AUDIO_APP_TEST_01.md.

This supports further app-context audio research, not a production helper design. Prepare a single delayed-tone test with audio timing independent of render callbacks before assessing game coexistence; a paused renderer is not enough evidence of audio permission failure. Do not use foreground sound to claim background Athan completion. No unchanged silent ELF retries or scope reduction are needed.

## D010 — System notification blip for the initial ELF version

Accepted by the user on 2026-12-05. Use an audible system toast as the initial reminder if it passes the gameplay test. Defer custom audio and the dedicated title path. A visible toast or successful API return alone is insufficient evidence of sound.

On 2026-12-05 the baseline toast passed two separate active gameplay trials in Lies of P. Use this format for the scheduled-reminder design. See [single-toast results](compatibility/ELF_TOAST_GAMEPLAY_01.md#single-toast-repeatability).

The [one-shot scheduled toast probe](decisions/SCHEDULED_TOAST_PROBE.md) was approved for local implementation. Its delay, grace window and cancellation boundary are probe parameters. Console validation remains open.

## D011 — Manual prayer settings page

Approved for a local prototype on 2026-12-05. The [five-prayer settings page](decisions/MANUAL_PRAYER_SETTINGS.md) uses a loopback-only HTTP server and includes a test notification independent of the prayer schedule. Automatic calculation and adhkar remain future rule sources. Pairing and console storage verification are open.

## D012 — Media tile entry point

The user approved investigating a [PS5 Athan Media tile](decisions/MEDIA_LAUNCHER.md) that starts or finds the reminder service and provides the settings address. The first check is a bounded launcher-to-service handoff. Direct browser launch and production lifecycle remain to be validated.

## D013 — Saved prayer times and browser pairing

The user accepted a [simple trusted-LAN settings page](decisions/PS5_SETTINGS_STORAGE.md) without pairing for the first version. Prior paired-preview evidence remains available. The production storage path and restart behavior need hardware verification.

## D014 — Start Adhan with homebrew by default

Accepted user-facing behavior on 2026-12-06. On a supported setup, show a **Start Adhan with homebrew** checkbox on first setup, checked by default. When the user saves setup with it checked, Adhan configures its own startup entry. The user can uncheck it during setup or disable it later in settings. This saves users from editing their startup list by hand.

The service should start once their normal homebrew setup is ready. Opening the Media tile should reuse the running service. On setups where automatic startup has not been verified, users can start Adhan from Media. The [post-reboot Media test](compatibility/ADHAN_AUTOMATIC_PREVIEW_01.md#post-reboot-media-test) verified manual launch after homebrew startup. Automated registration, compatibility and behavior on repeat launch still need testing.

2026-12-06. The user deferred this startup preference and Autoload testing to a later milestone. The design is retained. Current work is on Adhan's reminder and settings experience.

## D015 — City-first setup and console installations

Accepted on 2026-12-07. Fresh setup leads with city search, a five-time preview and an explicit start action. All five reminders default to enabled, and the user can change them before saving. Returning users open a summary with a separate settings action. Custom coordinates and manual times remain available. A small offline city list covers the first release test. More cities can be added when their coordinates and timezone are verified.

The user gave standing authorization to install completed Adhan updates on their PS5. Verify the installed artifact and preserve a private backup of settings and the reminder record before replacing it. The standing authorization is for the user's console.

## 2026-12-07 - External city catalog
Accepted the 50,000 preset goal. Keep the original 921 in the service for compatibility and package 49,079 additional rows separately to respect the 512 KiB service limit. Read and index the checked data once at startup, costing about 7 MB of resident memory. Limit each extended search to nine rows for eight visible matches and an overflow hint. The service checksum binds both files, so ship updates together. The installer targets fresh installs and retains its existing collision protection.

## 2026-12-07 - Dashboard and separate settings
The user chose a compact dashboard with a separate city dialog to reduce crowding. Use the scheduler clock for nextSeconds because the console and PC clocks can differ. Show the next enabled reminder, which may skip muted prayers. Dashboard bell edits open settings for Save or Cancel. Keep the original first-run search.

## 2026-12-07 - Arabic spelling and typo matching
Precompute up to five normalized city names per extended record, keeping country and region filters separate. Use one insertion, deletion or substitution only for single words of at least five characters with the same initial. This limits unrelated matches and runtime work. Use the same behavior for the browser presets. Keep multiword filters literal.

## 2026-12-07 - Dashboard bells and Back
Supersedes the dashboard bell behavior above at the user’s request. Serialize immediate dashboard writes against returned revisions, restore the last confirmed state on failure and preserve focus. Use browser history and Back key events for settings. System interception of Circle remains unverified.

## 2026-12-07 - Mihrab theme
User chose Mihrab for the first release of the new palette. Render an inline eight-point star pattern at 5% opacity behind content for offline use. Additional palettes and selectable backgrounds are deferred.

## 2026-12-07 - Light Mihrab
Share the star motif across modes. Separate the gold for time emphasis from the action accent so light mode can use deep gold on ivory and emerald controls. See the [colour reference](../design/MIHRAB_PALETTE.md).
