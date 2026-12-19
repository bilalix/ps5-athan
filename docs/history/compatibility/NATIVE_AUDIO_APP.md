# Native app-context audio probe — local build and review

Date: 2026-12-04 (Europe/London). Status: local build record below; subsequently staged/launched with user authorization and audible foreground playback confirmed. See [console test 01](NATIVE_AUDIO_APP_TEST_01.md). This is a new feasibility experiment, not an audio fix or an approved production helper.

## Concrete artifact

| Item | Value |
|---|---|
| Display name | Athan Audio Probe |
| Provisional development title ID | PPSA97941 — collision checks passed before subsequent test 01 |
| Category | Media, using the template's category 65536/badge 2 contract |
| Local folder | build/native-app/PPSA97941/ |
| Local transport ZIP | build/native-app/PPSA97941.zip |
| ZIP SHA-256 | 72fc406c34b94b28bb504a55f2358144414d16d07966e6c7ff8f2737caae1600 |
| Main eboot.bin | 18270 bytes; SHA-256 88a66dd34db16a2599271674f819db60d5021a90f8daa56e1464bd683491a004 |
| Generated runtime | sce_module/libc.prx, 1284674 bytes; SHA-256 e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036 |
| Other packaged files | sce_sys/param.json and an original procedural 512x512 icon0.png |
| Build identity | [native-audio-app-build.json](native-audio-app-build.json) |

No selection sound, background audio file, recordings, updater, network listener, remote service, shell/game injection or elevation helper is packaged. The four-file title folder is a native app artifact, not a raw payload for TCP 9021 and not a retail PKG. The provisional ID does not claim a globally assigned identity and must not overwrite an existing title.

## What it does

The app uses the pinned template's CPU VideoOut renderer and native entry point. Once its screen has been visible for roughly three seconds (monotonic timing), it makes one audio attempt per launch. A boolean is set before API calls, so subsequent redraws, clock reversals or resumption of that process do not replay it. A clock-query failure suppresses the attempt and displays a fault.

The probe initializes AudioOut and obtains the initial app user using a source-verified UserService declaration. It tries MAIN for that user, then system-user MAIN only if user lookup/open fails. It reads port state, sets unity gain only on the newly opened stereo handle, and reads state again. If initialization, state/gain or route checks do not permit output, it skips samples and displays the results. It does not change identities, capabilities or another process's state.

If routed, it submits the same 1 kHz signed-16-bit stereo waveform at 48 kHz and peak 512/32767 (about 1.56%, -36 dBFS), with 10 ms fades, padding and an additional silent grain. Tone duration is about one second. It reports init/user-open/handle/state/routes/gain/output/close and frame count on screen. Actual account IDs and console addresses are not displayed. API success is explicitly not described as audible success.

The audio handle closes before the result remains on screen. The renderer stays alive for normal PS5-menu closure, following the upstream template, whose source warns that return/exit crashes its tested launch context. This lifetime is different from the earlier finite ELF heartbeat. Do not add an automatic exit/kill as an assumed cleanup fix; validate the native title's actual lifecycle separately. Blocking native API calls are not protected by a verified watchdog. Normal app closure on firmware 13.60 remains untested.

## Pinned build contract and local changes

[Template revision 00fa9f1688a7b331a8d8244ef423f4484370391a](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/tree/00fa9f1688a7b331a8d8244ef423f4484370391a) was cloned into ignored .local/src/native-app-template and its tracked source was kept unchanged. Reviewed Makefile, dependency bootstrap, compiler wrapper, app/runtime entry points, runtime reproducer, Ninja/host tools, metadata/assets validator, packaging and deployment notes before building.

The native title pipeline uses an independently pinned SDK v0.42 archive, SHA-256 8cfbc7cd5811e719eb4f0c47eea668d3dc7b40bc8ab11c4a5031d40c23ec02da, and zlib 1.3.2 source, SHA-256 bb329a0a2cd0274d05519d61c667c062e06990d72e125ee2dfa8de64f0119d16. These stay in that template's ignored cache and do not replace the existing payload SDK at 6dfb63e80473652badecb1bbe56897a884fd0733. Clang/LLD remain the local Ubuntu 18.1.3 tools. Ninja 1.11.1-2 was locally extracted after checking package SHA-256 6a17f76a0f75586f1292f6c61a9b07fd0dec963baf6a102b17673f601c6b323a. System packages/profiles unchanged, ccache disabled, two build jobs.

Native sources live in probes/native-audio/. tools/stage-native-audio.py copies explicit sources, renderer files and a minimal metadata/icon set to probe_inputs inside the ignored template; it does not alter upstream tracked files. tools/native-app.lock records pins and provisional identity. make native-audio builds locally with APP_LAPY_HELPER=0 and no optional PacBrew libraries, update/self-update helpers, extra runtime modules or deploy target.

The template's converter produced an OS-specific 0xFE10 x86-64 executable inside a development FSELF (magic 0x1D3D154F). Its inspector reported valid container integrity. Native imports include AudioOut, UserService, SystemService, VideoOut and platform runtime modules. The generated compatibility runtime was reproduced and matched the exact upstream recorded digest. Media categorization does not grant audio/background capabilities; those must be measured.

The final copied ZIP normalizes entry timestamps and retains the template's 0777 archive-mode profile. Repeated builds matched all four file hashes and the final ZIP hash. tools/validate-native-app.py checks current source/input hashes, exact file set, title metadata, FSELF magic, runtime digest, icon dimensions, ZIP CRC/permissions/content and absence of the private console address. It deliberately reports collision/installation/firmware/audio tests as unverified.

## Host checks and limitations

All 46 host tests pass: prior 34 sender/audio/routing tests plus 10 actual native-core scenarios and 2 UI one-shot/clock-fault scenarios. C/C++ host fakes run with address/undefined-behavior sanitizers. Tests verify sample amplitude/stereo/fades/frame count, user/system fallback, no samples after state/gain/route failure, handle cleanup, no redraw replay, no start after clock fault and screen text bounds against the mocked renderer interface. The first UI-test compile failed because the harness lacked the project include root; corrected the test command and all checks passed. This was not a console test.

At the local-build stage no native title had been displayed on the PS5. Subsequent test 01 established user-observed app opening and audible sound; numeric route values and broader visual/rendering behavior were not independently collected. The template reports hardware validation on 6.02 and 12.70, not this 13.60 stack. No claim of working foreground audio, background/gameplay coexistence, runtime closure or resource budgets is made. No console files, settings or games changed during this local-build session.

## Original installation and launch plan — subsequently executed for test 01

1. Verify the artifact with make native-audio or python3 tools/validate-native-app.py. Do not send eboot.bin as an ELF-loader payload; the complete folder and runtime are required.
2. Before deployment, privately check whether PPSA97941 already exists as an installed title, homebrew folder or same-ID image. If it does, stop and choose a fresh provisional ID/rebuild; do not overwrite. The collision flag remains false until observed.
3. Confirm the installed ShadowMountPlus version's native-folder support and exact scan path. The template documents staging complete folders under /data/homebrew/<TITLE_ID>/ with a compatible mount service; this has not been verified on the user's 1.7 beta 12/13.60 combination. Its deployment helper uploads files but does not register/launch titles.
4. Identify the actual enabled upload service and port privately; do not assume FTP 2121 or reuse a loader/web port. Keep endpoints/credentials out of tracked scripts, manifests and logs. Obtain authorization for this new title deployment after reviewing the concrete artifact and path.
5. Stage only this new four-file folder (or extract the transport ZIP with the supported file service) and preserve the source-documented permission requirements. Confirm complete hashes/metadata before mounting/launching. Do not upload only the executable, run a destructive undeploy helper or manually edit the shell database.
6. Wait for the mount/registration service to report Athan Audio Probe ready. Prospero Manager's inspected source distinguishes web bookmarks from true app launches and can launch registered titles; installed revision/behavior is unverified. Launch the new title manually from its native tile/app entry, not as a web bookmark or another ELF.
7. At a comfortable existing TV volume, observe the screen, one attempted quiet tone or the explicit no-route message, diagnostics and responsiveness. Record firmware/loader/app artifact identity and observed result. Close through the normal PS5 menu. Do not infer successful playback solely from a route or API return.
8. Only if foreground sound is actually heard, plan a separately authorized game-launch/audio-coexistence experiment. A media-category foreground app is not automatically a background audio helper, and this does not authorize full application implementation or remove the original audio objective.

The original local-build session performed no collision query, upload, registration or launch. Those gates were subsequently passed in user-authorized test 01; see the following result. No game modification, Git commit or push occurred, and no production helper architecture was approved.

## Subsequent deployment result

The user authorized the app test after this local build. PPSA97941 passed collision checks, was staged with all four files hash-verified and was automatically registered by ShadowMountPlus. User observed audible tone, normal menu closure and a responsive PS5 with normal audio. See [NATIVE_AUDIO_APP_TEST_01.md](NATIVE_AUDIO_APP_TEST_01.md). Earlier not-executed/unverified statements in the local-build record are historical; the frozen build manifest intentionally remains build-time provenance. Background/gameplay audio is still untested.
