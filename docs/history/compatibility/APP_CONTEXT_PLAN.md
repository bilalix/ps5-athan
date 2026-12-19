# Standalone app-context audio feasibility plan

Date: 2026-12-04. Status: local build authorized and completed; see [native app artifact and launch plan](NATIVE_AUDIO_APP.md). No app installed or launched. Current audio remains unresolved.

## What context is missing

Normal games playing sound establishes the TV/system path, already confirmed by the user. It does not provide a supported container for our custom code. A payload manager or home-screen icon also does not itself prove that an ELF executes as an independently registered application with a usable audio route. Do not inject our code into an installed game or ask the user to substitute a commercial game for a homebrew test host.

The user supplied a management-tool inventory; its details remain only in ignored .local/private/installed-homebrew.json. Exact installed project identities/versions are mostly unknown. A sound-capable, independently running homebrew app has not been identified; that means the evidence is missing, not that the user lacks apps or must find/install another one. No full console app catalog or account data was queried.

## Source findings

- Likely Prospero Manager source: [notmaj0r/ProsperoMgr README](https://github.com/notmaj0r/ProsperoMgr/blob/231363b2439eab1b3561f276bacecce2b147d6b9/README.md) describes a single ELF with an HTTP interface, including game/app launching. Matching the user's installed name does not verify its installed revision or give our payload a new audio context.
- Likely Payload Manager source: [itsPLK/ps5-payload-manager README](https://github.com/itsPLK/ps5-payload-manager/blob/bd94739daf344362c8b41b27bd40ad7cbb7e03e6/README.md) describes a web dashboard, pldmgr.elf and a home-screen shortcut. It is not evidence that its payloads gain an application-owned audio route.
- Candidate standalone title template: [BlackBearRevived/ps5-native-app-boilerplate](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/tree/00fa9f1688a7b331a8d8244ef423f4484370391a) describes a native title-folder build and source-generated runtime/FSELF. Its README reports hardware verification on 6.02 and 12.70, not the user's 13.60. These are upstream claims, not our compatibility results. Those build scripts, dependency pins and runtime were subsequently reviewed for the authorized local build; see the native app record.
- Historical john-tornblom/ps5-payload-hbldr README at 63c16fa03661ed403018959427b021cdb20d58d0 redirects to websrv and contains old WIP/3.21/4.50 notes; it is not selected as a validated 13.60 route.

The earlier planning pass inspected only source text/metadata. The later authorized local build cloned the pinned template into ignored tools, fetched checksum-pinned dependencies and produced the native title artifact documented in NATIVE_AUDIO_APP.md. No console app was installed, and existing game files, accounts, saved data and audio settings were untouched.

## Proposed next experiment

1. Inspect and pin the candidate title build contract and license/dependency requirements; prefer a minimal sound test rather than a full UI application.
2. Build locally as a separate feasibility artifact in this project, retaining the proven waveform/low sample level and diagnostic/cleanup behavior. Do not assume a title folder or registration automatically solves routing.
3. Choose a unique development app identity and verify it does not collide with installed apps before any deployment. Keep any detailed installed-title inventory private.
4. Present the actual package and supported installation/launch path, then obtain applicable deployment authorization. Do not install or overwrite a title merely because a manager is present.
5. Test sound in the app's foreground context, then separately test its lifetime/routing during a game. Foreground-only sound is not completion of background Athan audio. If either fails, retain the evidence and revisit the design.

The user does not need to find another homebrew player to continue source planning. Existing managers may help install/launch a later artifact, but that workflow and firmware compatibility must be established first. Full application architecture and a helper component remain provisional; no notification-only scope reduction is approved.

Local-build outcome: the candidate source/build/runtime was reviewed and the user-authorized media-app test now builds as PPSA97941 with source/runtime/archive checks and 46 host tests passing. See [NATIVE_AUDIO_APP.md](NATIVE_AUDIO_APP.md). This supersedes earlier planning-only statements about this new artifact, not the unresolved physical-console audio result. Collision/mount/upload/firmware checks and deployment authorization remain outstanding.

Console result: the user subsequently authorized deployment/testing, and [native app test 01](NATIVE_AUDIO_APP_TEST_01.md) produced audible foreground sound with normal user-observed closure. This validates that one experiment, not the production helper architecture or gameplay coexistence. The user need not find a different existing homebrew audio host.
