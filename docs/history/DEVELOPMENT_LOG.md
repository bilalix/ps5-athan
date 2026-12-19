# Development log

Entries are chronological project records, not Git commit history. Use Europe/London dates. Record only work actually performed; maintain each entry's verification results as checks finish.

## 2026-12-04 — Documentation foundation and specification cleanup

Purpose: implement the requested spec review recommendations, add persistent agent guidance and establish detailed project history for future sessions.

Changes:

- Added README.md with a documentation map and current project phase.
- Added AGENTS.md with context recovery, evidence, scope, implementation and mandatory documentation rules.
- Added docs/FIRST_MILESTONE.md with toolchain prerequisites, four minimal feasibility experiments and evidence/exit criteria.
- Added docs/STATUS.md and docs/DECISIONS.md to preserve the handoff and accepted workflow decisions.
- Updated PROJECT_SPEC.md to reflect the existing WSL folder and `.git` directory, remove completed directory-creation/copy instructions and replace repetitive next-session scaffolding with links to maintained project records.
- Split toolchain bootstrap from feasibility milestones; specified proposed configuration-edit behavior and a controlled service-stop API candidate.

Checks and results: read the complete original specification and inventoried project files. Confirmed the project folder and `.git` directory exist. PowerShell Git status failed with an unsupported UNC working-directory error; WSL execution returned access denied. Ancestor instruction lookup outside the workspace was also denied. Documentation content/link checks are recorded below after verification.

Limitations: no toolchain installed or verified, no code compiled, no tests run and no console contacted. Runtime behavior remains proposed. No commit, push or deployment performed.

Next action: obtain a permitted Linux execution path, inspect the environment and working tree, and prepare the pinned toolchain/probe design described in docs/FIRST_MILESTONE.md.

Verification completed: all local Markdown links across the seven documentation files resolve. Searched the specification for obsolete directory-creation/copy instructions and confirmed their removal. Checked the revised milestone sequence and proposed scheduler/shutdown clauses. Corrected README path formatting and added a concrete pairing candidate with validation gates. Git status remains unverified for the reasons above.

## 2026-12-04 — GitHub setup and WSL access diagnosis

Purpose: handle GitHub setup and commit/push the documentation on the user's behalf; diagnose the earlier WSL denial. The user chose a private repository.

Checks and findings: Ubuntu execution succeeded through the approved unsandboxed tool path. Git status, history and main branch are now verified; the repository contains an existing initial commit. Ancestor instruction lookup found no additional instructions. GitHub CLI is already installed and authenticated as bilalix over HTTPS; the GitHub credential helper is configured. No remote was configured, and GitHub did not resolve bilalix/ps5-athan. The earlier WSL failure is specific to the restricted execution context; no Ubuntu repair or system security changes were performed.

Changes: added docs/DEVELOPMENT_WORKFLOW.md with safe authentication checks, the verified WSL command, authorization boundaries and commit/push procedure; linked it from README.md; updated status and decision records. Preparing a private remote and explicit documentation commit.

Validation: console and application tests are not applicable to this documentation/Git setup. Remote creation, staged-diff checks and synchronization results will be recorded when completed. Never record authentication tokens.

Completion: created https://github.com/bilalix/ps5-athan and verified PRIVATE visibility. Committed eight documentation files as 363ca751bef26e2b58f6d16738e40f668aa5e4a5 and pushed main; origin/main is configured as upstream. Local HEAD and remote main matched, and the working tree was clean. Local Markdown links and the staged whitespace check passed; Markdown uses UTF-8/LF. A follow-up status/log write initially failed because a PowerShell provider path was passed to a filesystem API; corrected it by resolving the existing files to their absolute filesystem paths. These completion records are included in a follow-up documentation commit. No credentials were changed or stored in the repository. Next step: toolchain inventory and probe design.

## 2026-12-04 — M0a toolchain bootstrap and minimal local ELF

Purpose: user authorized the proposed Ubuntu inventory, source inspection/pinning and minimal ELF cross-build. Console deployment was excluded.

Findings: Ubuntu 24.04.5 LTS amd64/WSL2, GCC 13.3.0, Make 4.3, Python 3.12.3; 926 GiB available before setup. No Clang/LLD/llvm-config or SDK in checked conventional paths/environment variables. Noninteractive sudo was unavailable. The upstream SDK README and actual Makefiles were inspected; llvm-config is required by the latter. SDK startup initializes kernel access/patching before main, so target execution still needs exact-stack validation.

Changes: pinned SDK 6dfb63e80473652badecb1bbe56897a884fd0733 and loader reference 569a642092ede64a5fc15f5f859d810bc20fe6e3. Downloaded/extracted eleven LLVM packages locally at 1:18.1.3-1ubuntu1 with recorded SHA-256 hashes. Built SDK locally; no system package changes. Added .gitignore, Makefile, tools/toolchain.lock, tools/llvm-packages.sha256, tools/env.sh, tools/bootstrap-toolchain.sh, tools/build-sample.sh and tools/record-build.py. Added deployment/toolchain.md and m0a-build.json under docs/, plus THIRD_PARTY_NOTICES.md. Updated README, spec, agent scope, milestone, decisions and status to reflect observed progress. No deployment target is provided.

Checks and results: all eleven package checksum checks passed. Shell syntax passed. Bootstrap successfully cleaned/built/installed the SDK. It also passed in a fresh isolated directory using the verified package cache; during script review the initial no-checkout clone handling was corrected before this fresh-run validation. Two clean unmodified sample builds at the same path matched SHA-256 c048b9aef37d0ed96e2b084eb754135c9f3e97113a390f9f0c33efd9d7f8b955. Source/Makefile copies match upstream byte-for-byte. ELF inspection: 112608 bytes, ELF64 little-endian x86-64 DYN/PIE, entry 0x64, imports libkernel_web.sprx/libSceLibcInternal.sprx/libSceNet.sprx. Build manifests record the existing project base commit and dirty state rather than inventing a committed source revision. SDK warnings include unimplemented libc helpers, vfork declaration and libufs pointer signedness; sample -Wall -Werror build passed. Generated binaries and tool directories are ignored. Final documentation consistency/link and whitespace checks are performed before handoff.

Limitations: fresh bootstrap reused downloaded package cache and host runtime libraries; not a fresh OS/container test. Local ELF hash is not guaranteed across paths/hosts because debug information embeds locations. No C++ stack built. No application logic, console contact, deployment, commit or push in this work session. All C01–C12 remain NOT TESTED. License obligations must be resolved before artifact distribution.

Next action: review the documented probe design; collect exact installed loader/kstuff identities and recovery procedure before requesting console execution. Prepare a finite-duration heartbeat probe and inspect the audio interface. Full application design remains provisional.

Final verification: shell syntax, make help, git diff --check, ignored artifact checks, build-input/ELF hashes and all local Markdown file links passed. The stale-current-status search returned no matches (rg exit 1 denotes no matches). Added docs/deployment/host-runtime.txt with installed shared-library versions. Current work is intentionally uncommitted under the project's commit-on-request convention.

## 2026-12-04 — User-reported console baseline

Purpose: preserve the user's console setup answers before hardware-test preparation.

Changes: added docs/compatibility/CONSOLE_SETUP.md; linked it from README and updated the specification, status and toolchain guide. Recorded kstuff-ng 1.03, WebKit autoloader 0.8.4, Shadow Mount Plus 1.7 beta 12, reported NanoDNS-first startup sequence, believed automatic loader startup, forced-shutdown/restart recovery fallback and TV/HDMI audio preference. These are user reports, not source/device verification. The loader identity/version and NanoDNS details remain unknown; no equivalence to the pinned upstream loader is asserted.

Checks: inspected the working tree before editing and preserved existing M0a work. Local documentation link and whitespace checks are performed before handoff. No console contacted, scanned or deployed to; all C01–C12 remain NOT TESTED. No commit or push performed.

Next action: request the autoloader page/release link if available to identify the bundled loader, then obtain console readiness, private LAN address and explicit authorization before sending the minimal hello-world ELF. The user's description of startup components does not itself authorize a payload send.

## 2026-12-04 — Private connection settings and assumed loader

Purpose: user supplied the console address, requested assuming elfldr.elf v0.28 and explicitly prohibited sensitive information being pushed to GitHub.

Changes: stored the address only in ignored .local/private/console.json, with the earlier user-reported loader port; no literal address appears in tracked documentation. Updated console setup, status and specification to distinguish the v0.28 assumption from a verified installed build. Added explicit pre-commit/push privacy checks to AGENTS.md. Preserved pending M0a work.

Checks: verify the private settings file is ignored and absent from the index; restrict its Linux file permissions; check tracked/pending project text and historical commit content for private IPv4 addresses and common credential patterns without printing matched content. Validation results are recorded after checks. No console connection, payload send, commit or push performed. Supplying an address and assumed version is not recorded as explicit deployment authorization.

Next action: confirm the console is ready and obtain authorization for the identified minimal hello-world ELF before any payload send. Actual loader version remains unverified.

Verification result: private settings are ignored and absent from the Git index; directory mode set to 700 and settings/audit-file modes to 600. Basic private-IPv4 and common GitHub-token/private-key pattern checks passed across tracked/pending files and historical Git blobs without printing matches. Git whitespace check passed. Pattern checks are an aid and do not replace staged-diff review. No GitHub push or console interaction occurred.

## 2026-12-04 — Authorized C01 test blocked before transfer

Purpose: user confirmed console readiness and authorized sending the minimal hello-world ELF. Inspected working tree, verified the existing artifact SHA-256, reviewed SDK sender and exact upstream v0.28 README/socket handling. The v0.28 tag resolves to pinned loader-reference commit 569a642092ede64a5fc15f5f859d810bc20fe6e3; actual installed version remains assumed.

Action/result: at 20:39:48 Europe/London, a single bounded socket connection to the private console endpoint on port 9021 returned ConnectionRefusedError / errno 111 in about 0.006 seconds. No ELF bytes were sent and no automatic retry occurred. C01 is blocked on endpoint readiness, with execution and exit NOT TESTED. No claim of hardware compatibility or notification success is made.

Changes: added docs/compatibility/C01_INITIAL_ATTEMPT.md with safe artifact/stack/sender details and observed outcome; updated current status, spec, console setup and milestone. One-shot sender and connection metadata are only in ignored .local/private/. The sender guards the expected hash and an exclusive attempt marker. No address printed, scan, loader replacement, commit or push performed.

Next action: user clarification requested on whether the autoloader reports elfldr loaded and its listed port. Resolve endpoint readiness before a deliberate retry; no restart is indicated by the connection-refused result alone. Privacy and whitespace checks follow documentation updates.

## 2026-12-04 — C01 retry: notification observed

Purpose: user reported forgetting to enable elfldr, enabled it, and explicitly requested another attempt. Rechecked the unchanged artifact hash and preserved the initial failed connection record.

Action/result: one deliberate retry at 20:41:33 Europe/London connected to the private endpoint and completed sendall for the 112608-byte hello-world ELF (SHA-256 c048b9aef37d0ed96e2b084eb754135c9f3e97113a390f9f0c33efd9d7f8b955). No response/EOF arrived before the bounded receive wait timed out; sender duration 18.935 seconds. No automatic resend occurred. User then confirmed: Notification appeared; PS5 responsive. This establishes notification smoke-test success on the reported stack, not independent clean exit or gameplay/background audio compatibility.

Changes: added docs/compatibility/C01_RETRY_01.md and updated README, specification, current status, first milestone, console baseline and toolchain evidence. Connection details, sender, response and retry marker remain ignored and local. No address printed, network scan, loader replacement, commit or GitHub push performed.

Limitations: installed loader version still assumed; console model, active game state, process-exit status and repeatability unrecorded. C01 PARTIAL; C02–C12 remain untested against their full criteria. The receive timeout is not itself proof of success or failure of runtime cleanup.

Next action: prepare and review a separate bounded heartbeat/lifecycle probe with completion and exit evidence before a further authorized console send. Full application implementation remains behind the design checkpoint. Final privacy/link/whitespace checks follow these documentation updates.

Final verification: local Markdown links, Git whitespace check, and basic private-address/common-credential checks across candidate files and history passed. No additional console send was made.

## 2026-12-04 — C02 heartbeat implementation and live test

Purpose: user approved the next finite heartbeat/gameplay test, later selecting Lies of P. Inspected SDK timing, notifications, process enumeration and runtime exit behavior before implementation.

Changes: added attributed GPL probe notification helper, 180-second heartbeat probe, read-only targeted PID observer, cross-build/manifest scripts and explicit privacy-conscious one-shot sender. Added make heartbeat and make observer PID=<pid>; no automatic deployment Makefile target. Built the heartbeat twice with matching SHA-256 03e2bd961425fd777b67669c7d54b2a182020a09f36b767d1c6c6fa17ebeca4e, 114712 bytes, with -Wall -Wextra -Werror. Sources close standard descriptors before waiting, emit at most seven notifications and use monotonic timing; no app audio/listener/file writes. Updated scope instructions and third-party notices. Added C02 evidence and build-manifest snapshots.

Live observations: heartbeat sender started at 20:47:52 Europe/London, received PID 106 startup and disconnected. Read-only observer at 20:48:01 returned ENOMEM (errno 12): my initial fixed-size buffer did not fit the kernel response. Corrected to the SDK sample's two-step query with a 256 KiB allocation cap and validated record size/PID. Rebuilt observer with hash 0cef1223be8a3affc1ac2c3c80abddb1374dfc47c44a14200b6ac45ec413e8b0; at 20:48:41 it reported PID 106 PRESENT. Preserved the initial error/manifest; no compatibility conclusion was drawn from that failed query.

Pending: later/process-exit observation and user report of active-game notifications, home transition and responsiveness. Do not mark C02 complete from startup/PRESENT alone. All sensitive settings and raw responses remain ignored/local; no commit or push.

C02 continuation: corrected observer again reported PID 106 PRESENT at 20:49:54. User reported seeing notifications before starting Lies of P, while playing and after closing the game. After the nominal three-minute window, the observer send at 20:51:20 connected but sendall timed out (5-second send timeout; total measured 8.13 seconds); zero response bytes and no observer protocol output. A partial ELF transfer is possible; no retry was made and no process-exit conclusion is drawn. Requested completion-toast, responsiveness and stopped-heartbeat confirmation from the user. Updated current status/evidence as PARTIAL rather than claiming termination.

Checks completed so far: two clean heartbeat builds matched; heartbeat and observer compiled under -Wall -Wextra -Werror. Shell and Python syntax passed. Local documentation file links, Git whitespace and basic privacy patterns passed before the final outcome update. No tracked console address, credential or raw response; no commit/push.

Final handoff checks passed: Markdown file links, Git whitespace, Python/shell syntax, current heartbeat/observer manifest source hashes and basic private-address/common-credential scans. User completion/responsiveness clarification is still pending; no further console send was made after the post-deadline transfer timeout.

## 2026-12-04 — C02 completion confirmed by user

Purpose: user answered yes when asked whether COMPLETE appeared, heartbeats stopped and the PS5 remained responsive.

Changes: updated docs/compatibility/C02_HEARTBEAT_01.md and docs/STATUS.md to close the pending user-observation questions. Together with the prior reported notifications before/during/after Lies of P, this is positive single-run gameplay survival and C04 notification evidence. C02 stays PARTIAL: the final observer transfer failed, so independent termination/exit status, controlled cancellation and longer-duration reliability are not established.

Checks: inspected current instructions, evidence and working tree; preserved existing local work. Documentation-only update, with privacy/whitespace checks before handoff. No further console connection, payload send, commit or push.

Next action: investigate the observer/loader transfer timeout and obtain independent termination evidence before expanding console tests; then inspect the native audio path. Do not ask the user to repeat the resolved completion/responsiveness answers.

## 2026-12-04 — Transfer follow-up, independent exit and audio preparation

Purpose: user approved proceeding with timeout diagnosis and termination verification before audio testing. Preserved existing work; did not restart the console or replace its loader.

Diagnosis/console evidence: inspected elfldr v0.28 receive framing and local route (addresses redacted). One empty connection at 21:04:47 returned the expected loader error in 0.035 seconds without a payload. Improved sender to count 16 KiB writes with a 15-second total send bound and stage/monotonic metadata. At 21:06:16 the unchanged observer transferred fully and returned errno 3 (ESRCH/no such process). Verified the SDK errno definition and FreeBSD source semantics; my observer had incorrectly treated missing-PID ESRCH as a generic error. Corrected it and added a capped, bounds-checked process-snapshot fallback without logging unrelated processes. At 21:07:38 the updated 137040-byte observer (SHA-256 c06710a2a6376422351fb15cb8310b4c27c935d6d0744ee7fcdc6ff432ab0f38) returned ABSENT for PID 106. This provides independent termination evidence for the single heartbeat run. The original stall did not recur, but its cause is not established. Host wall timestamps showed inconsistencies; use attempt order/monotonic durations, not console-clock inferences.

Local audio work: inspected SDK stubs and exact SDL PS5 audio source revision ee4c47dc0d617b3bc8f35108f9956baf228a1322. Added a minimal license-attributed API adapter, one-second 1 kHz/48 kHz/stereo tone at about 1.56% peak with fades/drain/close, build script, reference lock and make audio-tone. No SDL install/link, recording, global-volume control or console playback. Final candidate is 115024 bytes, SHA-256 dd9c36be69172a1f63a21e0268abe9788e5918bf25fbecb7234c70fe182bb658; two clean final builds match. Added safe parsing for the single final audio diagnostics line. Updated status, spec, README, milestone, toolchain guide, notices and decisions; added C02 exit-recovery/audio-plan evidence and manifest snapshots.

Validation: sender fake-socket regressions cover partial writes/timeouts, integrity, duplicate protection, framing and privacy. Five host tests compile the actual tone source against a fake backend under address/undefined-behavior sanitizers, checking amplitude/stereo/fades/frame counts/silence and init/open/output/close failures. The first host compile caught an implicit pid_t include dependency; added sys/types.h and rebuilt. All 13 final host tests pass. Final cross-builds pass -Wall -Wextra -Werror. Console evidence is limited to the exact observed PID results and prior user game/completion reports; host tests do not prove audio works on PS5.

Limitations/next action: C02 short-run survival and termination established for one reported stack/game sequence; no exit code/leak measurement/soak. Transfer root cause unresolved despite responsive loader and successful subsequent sends. Audio probe is ready for review but NOT SENT; next establish TV/HDMI tone playback under applicable authorization/readiness, then game mixing and cancellation separately. Privacy/link/whitespace checks follow this update. No commit, push, sensitive-address logging or automatic retry.

Final verification completed: all local Markdown file links, Git whitespace, shell syntax and basic private-address/common-credential checks passed. Current observer/audio manifests match source inputs and actual ELF hashes. All 13 host tests passed before final documentation-only edits. No audio send or GitHub push occurred.

## 2026-12-04 — C06 first TV audio probe: inaudible

Purpose: user confirmed PS5 home menu, elfldr enabled, TV volume on and authorized the prepared one-second tone.

Action/result: verified audio ELF SHA-256 dd9c36be69172a1f63a21e0268abe9788e5918bf25fbecb7234c70fe182bb658, then sent once at 21:16:42 Europe/London. All 115024 bytes queued; final diagnostics arrived after 1.366 seconds total: PID 146, init=0, handle=536870912, output=256, close=0, tone/padded frames=48128 (plus the silent drain block). User reported no audible tone, COMPLETE appeared and PS5 responsive. Follow-up confirmed normal PS5 audio is audible at the same TV volume and HDMI/TV selected. No replay, gain increase or system-volume change.

Exit check: built the same read-only observer for PID 146; at 21:17:18 it returned ABSENT after a complete 137040-byte transfer. Observer SHA-256 afde85cc8f0a3b1afd28e59739ff6b82318f44610b4bb607234766064ae74062. Probe handle closure/process termination have evidence, while audible playback did not pass and game mixing is untested.

Changes: added docs/compatibility/C06_TV_AUDIO_01.md and c06-audio-exit-build.json; updated status, audio plan, README, specification, milestone, console baseline and agent scope. No audio-source change, raw-output/address disclosure, commit or push. Candidate tests/build hashes from the prior session remain applicable because deployed audio source is unchanged. Privacy/link/whitespace and current observer/artifact checks follow this update.

Next action: source-backed investigation of per-stream/port gain, routing/arbitration and process context, with no assumption about the cause and no automatic louder/repeated playback. Normal HDMI/TV audibility is already confirmed; do not ask again. C06 audibility remains open after this failed attempt.

Final checks passed: local Markdown links, Git whitespace, basic private-address/common-credential scans, and audio/exit-observer source and artifact identity against evidence manifests. No further playback or GitHub push occurred.

## 2026-12-04 — Silent-audio fix investigation: routing remains blocked

Purpose: user requested fixing the silent stream. Reviewed current instructions/status/evidence and preserved pending work. Inspected primary source gain/state/ownership implementations and exact revisions; did not assume SDK stub symbols establish a working route.

Changes: added probes/audio-diagnostic/ and probes/audio-focus/, build scripts and source-reference lock, typed 32-byte state adapter with static assertions, safe diagnostic protocol parsing and sanitized host tests. The original one-second tone baseline is unchanged. Gain applies only to each new owned handle at unity; waveform peak remains 512. Playback is gated on successful state/gain and a nonzero output. Focus test submits no audio samples and only associates its own handle; no target-process memory/credentials are changed. Makefile adds make audio-diagnostic; focus uses its dedicated build script.

Console findings: at 21:26:01, one 117288-byte diagnostic (SHA-256 d08ec22b1ee309affb5d8156e989a9bcbd6092977d16b5a4e667015071c21192) reported PID 148. System-user MAIN and BGM opened, gain=0 and state calls=0, but output remained 0 before/after and raw volume remained -1. Both closed with 0; no samples submitted. Foreground-user lookup succeeded but MAIN open returned 0x80260011; no actual account ID printed. OpenOrbis calls this code SYSTEM_RESOURCE; exact PS5 semantics not assumed. At 21:29:25, routing-only PID 149 (115336 bytes, SHA-256 0cb0057dd094547f634b49d55c107e7a7217569facff1dd7e1a3368f4055dc2e) found an audio-focus application but owned-handle association returned 0x809b00ff and output stayed 0; close=0. At 21:29:49, read-only observers independently returned ABSENT for PIDs 148 and 149. No automatic retries or louder playback.

Validation: 34 final isolated tests pass: 10 sender, 5 original tone, 11 gain/routing and 8 focus-only. C fakes use address/undefined-behavior sanitizers and verify amplitude/route gating, failure cleanup, no next open after failed close, no audio output in focus-only test and no account/focus identifier in diagnostics. Routing ELF had two matching clean builds; cross-builds pass -Wall -Wextra -Werror. Actual hardware results remain distinct from host tests.

Documentation: added C06_ROUTING_DIAGNOSTICS.md, four artifact manifests and proposed decisions/AUDIO_LAUNCH_MODEL.md; updated status, README, specification, milestone, earlier audio record, notices, decisions and agent scope. The fix is NOT complete: no usable audible path is validated. User follow-up requested on COMPLETE/responsiveness/normal audio; separately asked whether to investigate a registered homebrew audio helper or retain single ELF for research. Do not change scope or implement a helper before resolving that preference and concrete launch plan. Primary source projects' reports and invasive approaches are documented but not executed/adopted.

Privacy/limits: console settings and raw responses remain ignored/local; no actual account ID, focus PID, console address, credential or raw process list is printed. No shell/game injection, global-volume/route control, reboot, loader replacement, commit or push. Final link/privacy/whitespace/artifact checks follow; next is the user's launch-model preference and a source-backed feasibility plan, not an assertion that audio works or is impossible.

Final verification: local Markdown links, Git whitespace, shell syntax, basic private-address/common-credential scans and four deployed diagnostic/observer source+ELF identities all passed. The 34 host tests passed before documentation-only edits. User follow-up/preference questions remain pending; no further console send or push occurred.

## 2026-12-04 — Exactly two user-requested tone repeats

Purpose: user requested sending the payload twice to listen again. Clarified that the original sample-submitting one-second tone would be used; route diagnostics had skipped samples. Inspected current instructions/status and working tree, preserving existing changes.

Actions/results: verified unchanged audio artifact dd9c36be69172a1f63a21e0268abe9788e5918bf25fbecb7234c70fe182bb658 (115024 bytes). First explicit send at 21:36:57 returned PID 152, init=0, handle=536870912, output=256, close=0, tone/padded frames=48128, total 1.365 seconds. Second explicit send at 21:37:17 returned the same API results with PID 153, total 1.482 seconds. All bytes queued in each send; second followed completion of the first with a listening gap. User confirmed neither heard; PS5 responsive. No further playback or independent observer payloads were sent under this two-send request.

Changes: added docs/compatibility/C06_LISTEN_REPEATS.md and updated current status, original/routing records and agent scope. The waveform, low sample amplitude, source and original gain policy were unchanged; no system volume changes. No new code test run was necessary for an unchanged artifact; its integrity/source checks were performed by the sender. Final documentation/privacy/whitespace checks follow.

Limits/next action: API success is not audible success. Repeats reinforce original inaudibility but do not report current routing or independently prove process termination. Keep audio unresolved and stop unchanged replays; proceed with a source-backed launch/context investigation and the existing helper proposal under the user's requested fix, without silently adopting a new application design or reducing audio scope. Sensitive settings/raw responses remain ignored/local; no commit or push.

## 2026-12-04 — Installed tools and app-context planning clarification

Purpose: user supplied installed homebrew management tools after being asked about launch options. They later supplied normal game examples and asked what suitable homebrew audio app meant. Explained that normal game audio is already established; the missing evidence is custom code executing in an app-owned audio context. A manager/shortcut is not itself proof of that context. The user need not find another player; a standalone test title can be investigated locally instead. No game modification proposed.

Work: inspected likely ProsperoMgr README at 231363b2439eab1b3561f276bacecce2b147d6b9 and Payload Manager README at bd94739daf344362c8b41b27bd40ad7cbb7e03e6; both describe ELF/web interfaces, not an audible route for our code. Could not identify the reported runner by name; left identity unknown rather than guessing. Inspected native-app-boilerplate README at 00fa9f1688a7b331a8d8244ef423f4484370391a as a candidate title builder. Upstream reports testing on 6.02/12.70; no 13.60 proof. Historical hbldr README redirects to websrv with old WIP notes; not selected. No upstream build scripts executed or templates installed.

Changes: private tools inventory stored only under ignored .local/private/installed-homebrew.json, without copying the user's broader game library into tracked records. Added docs/compatibility/APP_CONTEXT_PLAN.md; updated current status and launch-model proposal. Full application/helper design remains provisional. Local working tree was inspected and unrelated/pending work preserved.

Validation/limits: source text and metadata only, no console connection, payload send, account/catalog enumeration, app build/install, game-file change, commit or GitHub push. Existing audio blocker remains unresolved. Final privacy/link/whitespace checks follow. Next: inspect candidate title build/runtime/dependency contract and prepare a minimal local artifact/launch plan; later deployment requires applicable authorization and collision checking for its app identity.

Final checks passed: new/updated Markdown file links, Git whitespace, private-inventory ignore status and permissions, and basic private-address/common-credential scans. No additional console action or push occurred.

## 2026-12-04 — Standalone native audio title built locally

Purpose: user approved inspecting the native-app template and preparing a standalone sound test locally; installation/game changes explicitly excluded. Read current project records and inspected the dirty working tree, preserving all prior work.

Source/dependency review: pinned native-app-boilerplate 00fa9f1688a7b331a8d8244ef423f4484370391a in ignored .local/src/native-app-template. Reviewed build/Makefile, dependency bootstrap, target wrapper, native CRT/runtime generator, renderer, asset/metadata validation, packaging and deployment documents. Template tracks tested runtime behavior on 6.02/12.70, not 13.60, and warns against return/exit from its renderer launch context. Separate SDK v0.42/zlib 1.3.2 archives were fetched only after review and hash-verified; they do not replace our payload SDK. Extracted checksum-pinned Ninja 1.11.1-2 locally; no system package/profile change, elevation helper or proprietary runtime download.

Implementation: added probes/native-audio/{audio_probe.h,audio_probe.c,main.cpp}, native app lock/build/staging/manifest/validation tools and make native-audio. Staging copies explicit native inputs and pinned GPL renderer files without altering upstream tracked source. Metadata uses provisional PPSA97941/media, new icon, no selection audio. The app waits about three seconds after its rendered startup, attempts one unchanged peak-512/1 kHz stereo tone only if route/state/gain checks pass, closes its audio handle and displays diagnostics. It does not expose the user ID, write app files, open network services or replay on redraw/clock reversal. The results screen stays open for normal PS5-menu closure, following the reviewed template; no unverified exit/kill path introduced.

Build result: complete four-file folder build/native-app/PPSA97941 plus deterministic ZIP. Main eboot.bin 18270 bytes, SHA-256 88a66dd34db16a2599271674f819db60d5021a90f8daa56e1464bd683491a004. Runtime 1284674 bytes matches e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036. Final ZIP hash 72fc406c34b94b28bb504a55f2358144414d16d07966e6c7ff8f2737caae1600. Repeated builds matched app files and deterministic ZIP. Upstream FSELF inspector reported valid containers; native executable type 0xFE10, expected AudioOut/UserService/VideoOut/runtime imports. Manifest records base commit/dirty state, source pins, inputs and compiler/Ninja identities without inventing a committed revision.

Checks: added 10 sanitized real-audio-core cases and 2 mocked-UI one-shot/clock-fault cases. Initial UI test compile failed due to a missing project include path in the harness; fixed the test command, no console implication. All 46 host tests pass. Package validator passes exact file set/title fields/FSELF magic/runtime/input/file hashes/icon dimensions/ZIP CRC and mode/content checks, and confirms the private console address is absent from packaged files. Native template tracked source remains unchanged; Git whitespace/basic privacy checks pass. Initial ZIP inherited filesystem timestamps; final packaging normalizes timestamps and preserves the template's archive permission profile for repeatable output. No code warning/error remains in the final native build log.

Documentation: added NATIVE_AUDIO_APP.md and native-audio-app-build.json; updated status, README, app-context and launch-model plans, spec, decisions, notices and agent scope. The new document has concrete staging/launch/closure steps and preflight gates, clearly separated from actions performed.

Limits/next action: no PS5 connection, collision query, upload, title registration/launch, game modification, commit or push. App ID is provisional and unverified; mount/upload support on the user's exact stack must be checked privately before a separately authorized deployment. Native title foreground sound, normal closure and gameplay coexistence are untested. This is a ready local experiment, not an audio fix or approved production helper. Final link/privacy/whitespace/manifest checks complete before handoff.

Final handoff verification passed: package/current-input hashes, expected FSELF/runtime/icon/title metadata, ZIP CRC/modes/content, private-address exclusion, Git ignore/whitespace, shell syntax and all local Markdown links. Current planning records were reconciled with the completed local build. All 46 host tests passed before final documentation-only edits. No console contact, installation or push occurred.

## 2026-12-04 — Native sound app staged and audible foreground playback confirmed

Purpose: user explicitly requested testing the built standalone app. Read current records, inspected working tree and revalidated the artifact before any mutation. Prospero status was initially unavailable; asked the user to start it, then observed version 1.1/privileged=true. Independently queried ShadowMount version: 1.7beta12/API v1. Inspected matching source tags and actual API contracts, not newer defaults.

Preflight: checked installed-title list, /data/homebrew folder/named-image entries and ShadowMount games for PPSA97941; all collision checks passed. Kept full title/configuration responses private. Settings had no custom scan paths; literal membership was false because the list was empty. Exact-tag source showed built-in DEFAULT_BACKPORT_SCAN_PATH is /data/homebrew. No global scan config change was required. A local schema-inspection shell quoting error and an initial guessed config-file path lookup failed harmlessly; used saved JSON and source-resolved paths instead. No console mutation occurred in those checks.

Staging: created only /data/homebrew/PPSA97941 and its sce_sys/sce_module directories using Prospero v1.1 native HTTP file APIs. Uploaded original icon/runtime/executable and param.json last, with no overwrite flag. Applied the source-documented permissions to only these new paths. Downloaded each of 4 files and verified hash/length against build manifest. A target-only ShadowMount query then reported Athan Audio Probe installed=true, managed=true, source_available=true, mounted=false before launch. Automatic scanner registration worked; no direct app.db edit, scan-root mutation, forced rescan, unrelated payload or game modification.

Hardware result: user manually launched the app and reported App opens and tone is audible. User then closed via the PS5 menu and reported Closes normally; PS5 and audio are fine. This is a successful foreground-audio and user-observed closure test, not a numeric route report, exit-code measurement or gameplay/background-audio result. Exact launch/close timestamps and screen values were not collected. The app remains staged/registered after closure; no cleanup/unregistration performed.

Documentation: added NATIVE_AUDIO_APP_TEST_01.md; updated README/current status, build and app-context records, console baseline, proposal, spec, milestone, decisions and agent scope. Original frozen build manifest remains pre-deployment provenance; later test record carries current installation/observations. Connection settings, full library/config responses, staging metadata and raw HTTP records remain ignored/local. No credentials or console address printed, commit or GitHub push.

Validation/next action: package validation passed before deployment, all four remote file hashes matched, and the observed result is positive. Existing 46 host tests remain applicable because no code changed. Final link/privacy/whitespace checks follow documentation. Next prepare a separate bounded delayed-tone/game-transition variant whose worker/timing is independent of video rendering, then review/authorize that test. Foreground success does not approve a production helper architecture or complete the background Athan objective.

Final handoff checks passed: local Markdown links, Git whitespace, basic private-address/common-credential scans and unchanged local artifact/input/package validation. Local build-manifest flags remain historical and do not query deployment; test 01 records the actual installed state and user-observed sound/closure. No additional console operation or push occurred after closure confirmation.

## 2026-12-04 — Delayed audio test preparation

Purpose: user authorized proceeding with a delayed-tone game-transition test. Inspected current status, the native audio code and build contract, and verified the pinned SDK exposes pthread_create and runtime imports scePthreadCreate. The first search failed because rg is unavailable inside WSL; a grep fallback succeeded. No code or console changes were made, no test was run, and the requested experiment remains incomplete. Next: verify the app runtime's actual thread linkage and lifecycle, implement and host-test a bounded worker independent of rendering, then deploy and conduct the user-authorized game-transition test. Preserve existing installed test title and private details.

## 2026-12-04 — Delayed worker ABI investigation

Purpose: user authorized implementation and the game-transition experiment. Inspected the current app, staging/build process and pinned runtime. The SDK declares pthread_create and defines pthread_t as a pointer; the native runtime exposes scePthreadCreate/scePthreadDetach, but the pinned template does not provide a matching usage example. Reviewed external primary-source PS4 declarations as a candidate, not proof of PS5 firmware behavior. No worker implementation, build, console deployment or gameplay test was completed in this session; no audio result is implied. Next: establish the exact native ABI against pinned stubs and validate a standalone worker locally before replacing the working app. No commit or push.

## 2026-12-05 — Delayed-tone gameplay build staged

Implemented the authorized game-transition variant as an opt-in native build. A single worker waits 25 seconds independently of rendering and skips playback after a missed deadline. All 46 existing host regressions and package validation passed. The delayed worker itself requires console verification. The title was unmounted and its original executable matched the recorded foreground hash. Backed up that executable privately, then uploaded and verified only the updated executable. Delayed executable SHA-256 is acd84b2265cd19f678cd11944bf02a6a681625ad71d5bd466598b3a5b3f7dfd6. Awaiting the user's game-transition observation. No push.
2026-12-05 gameplay follow-up: user reported no audible tone and TONE WINDOW EXPIRED upon returning to Athan Audio Probe. The staged worker skips audio if its monotonic seconds difference exceeds 30 after the 25-second sleep. This supports a late wake or scheduling delay, consistent with suspension, but does not identify the cause or test audio routing during gameplay. Next compare timing in foreground and during a game transition. Documentation only.

2026-12-05 timing comparison: added a worker elapsed-time display in probes/native-audio/main.cpp and an exact 30-second cutoff. Delayed build and package validation passed, all 46 existing host tests passed, and git diff --check passed. Staging stopped at the pre-upload check with URLError. ShadowMountPlus responded, but Prospero Manager was unavailable. Next start Prospero Manager, close the probe, retry the verified executable update, and measure foreground and game-transition runs.

2026-12-05 staging follow-up: user restarted Prospero Manager. Local package validation passed. Verified the previous executable and unmounted title, then uploaded the timing executable and confirmed identical readback. Executable SHA-256 3fcf44553066d962152ed33224b85b604c401782332bc665b1639c19883cd171. Awaiting two console observations. No push.

2026-12-05 timing results: user heard the delayed tone in the foreground. During the Lies of P transition they heard no tone and saw no notification. This build does not emit a notification when the worker attempts playback. No wake time, post-return status, or indication of an app restart was reported, so the comparison does not distinguish worker suspension or termination from unavailable audio routing. Updated status. Next collect post-return timing and status before choosing an architecture. Documentation only. No push.

## 2026-12-05 — ELF toast feasibility probe

The user accepted a system blip for the initial reminder. Updated the specification, decisions and status. Built probes/toast/main.c with tools/build-toast.sh against the pinned SDK. ELF SHA-256 201f0eb6ad3aaebe0f53d959d210fc6392f963331372ad07164829f0cf53873d. The request contains no action or deep link. The sender accepts a bounded return-code line. No console send yet. Next coordinate a single toast while the user is in gameplay and verify sound by observation.

2026-12-05 gameplay toast attempt at 12:12:31 London time. User confirmed Lies of P was on screen and authorized the send. The 113800-byte ELF with the hash above transferred once and returned ATHAN_TOAST rc=0. This confirms API acceptance. Appearance, placement and sound await user observation. No push.

2026-12-05 gameplay toast follow-up. The user answered no to the expected right-side popup and blip. Updated the compatibility record and status. Verified the local evidence link. The next check is a single home-screen control with the same artifact to distinguish payload behavior from gameplay context. No further console send or push.

2026-12-05 home-screen toast control. User confirmed the home screen. Same ELF sent once and returned ATHAN_TOAST rc=0. Updated compatibility record and status. Next collect popup location and audibility. No code change or push.

2026-12-05: User confirmed the home-screen toast appeared on the right and played a blip. The same probe did not produce the expected result during Lies of P. The cause remains unverified. No further console actions were taken.

2026-12-05, 12:17:13 London time. User checked notification settings and confirmed active gameplay. No specific settings change was reported. Sent the same one-shot ELF once (attempt toast-gameplay-02). API returned ATHAN_TOAST rc=0. User confirmed no popup or blip. The home-screen control passed, but both Lies of P attempts missed the expected audible alert. The next diagnostic is whether the timed test entry was retained in notification history. The existing left-side ELF notification remains the observed in-game visual fallback. No code changes or push.

2026-12-05 notification history check. User saw one matching entry marked four minutes old and believed it was the home-screen test. The shared toast text and relative timestamp do not establish which send was retained. No separate gameplay entry was identified. The in-game blip remains unverified. If history attribution is needed, label each future probe distinctly. No code change, console send, or push.

## 2026-12-05 — Labeled toast comparison

The user requested a quick batched investigation. Updated probes/toast/main.c and tools/send-probe.py for two labeled Downloads toasts four seconds apart. B adds the SDK sample’s preview-disabled view. One combined reply reports both API results. Built with the pinned SDK and passed all 10 sender tests. Corrected a contradictory home-screen observation in the compatibility record. Next run the batch once during confirmed active gameplay and check notification history for any missing labels.

Sent once at 12:21:52 Europe/London during user-confirmed active Lies of P gameplay. All 114448 bytes were sent and both API calls returned 0. The combined result arrived in 4.284 seconds. The user confirmed both toasts popped up and played a blip during gameplay. A used the baseline view. Any benefit from the extra fallback in B remains unverified. No commit or push.

## 2026-12-05 — Single-toast repeatability

The user approved two single-toast trials in separate Lies of P sessions. Added numbered single-toast builds to probes/toast/main.c and tools/build-toast.sh. Both compiled with the pinned SDK and all 10 sender tests passed. Fixed mixed line endings that caused the initial whitespace check to fail. Console trials await active gameplay.

Trial 1 at 12:26:25 Europe/London. Sent Athan single 1 once during active Lies of P gameplay after relaunch. The 114080-byte ELF returned ATHAN_TOAST rc=0. The user confirmed a popup and audible blip. Trial 2 awaits another relaunch.

Loading-screen send at 12:27:09 Europe/London. Athan single 2 returned ATHAN_TOAST rc=0. The user clarified the game was still loading, so this send is excluded from the active gameplay comparison. No popup or sound observation was reported. Built Athan single 3 with SHA-256 d96f5b7d950d0f4ce0520c955058d1944a170e1ea8435b4693e116d6b2b71c3a for the second active trial.

Trial 2 at 12:28:45 Europe/London. Sent Athan single 3 once after the user confirmed character movement in the second Lies of P session. The 114080-byte ELF returned ATHAN_TOAST rc=0. The user confirmed a popup and audible blip. Two separate active gameplay trials passed on this setup. The earlier silent runs remain unexplained. Next prepare a scheduled-reminder design using the baseline toast for review. No commit or push.

## 2026-12-05 — Experimental branch checkpoint

The user requested a checkpoint on the existing experimental branch in the private GitHub repository. GitHub confirmed private visibility and main as the default branch. Reviewed the feasibility source, scripts, tests and evidence for publication, and generalized machine-specific checkout paths in README.md, PROJECT_SPEC.md and docs/DEVELOPMENT_WORKFLOW.md. The initial WSL search fell back to grep because ripgrep was unavailable there. The checkpoint contains source and text evidence. Local runtime settings, raw captures and binaries are ignored. Next prepare the scheduled-reminder design for review.

All 46 host tests passed. Reviewed the staged file list and screened the staged content for private addresses and credential patterns. Git confirmed the console settings and generated ELF are ignored. The staged whitespace check passed.

## 2026-12-05 — One-shot scheduled reminder design

The user requested the scheduled-reminder design after two successful baseline toast trials. Added docs/decisions/SCHEDULED_TOAST_PROBE.md and linked it from PROJECT_SPEC.md, docs/DECISIONS.md and docs/STATUS.md. The proposal sets a 60-second delay, a five-second delivery window, and a cancellation boundary before the send is claimed. Recorded separate home, gameplay and cancellation acceptance checks. Reviewed the immediate toast and heartbeat evidence. Design only. Clock, signal and diagnostic persistence behavior remain to be verified. Next review the design, then verify those mechanisms against the pinned SDK before building.

After approval, implemented the bounded reminder in probes/toast/scheduled.c, extracted the shared toast builder into probes/common/toast.h, and updated tools/build-toast.sh and tools/send-probe.py. Checked pinned SDK headers and samples. The initial link failed on dprintf. Switched to fdopen and fprintf, then built the scheduled and baseline ELF variants successfully. The scheduled ELF SHA-256 is 25c2e234d320f6c51e5dc80b07cb844fd5848d381784d155005f3612a3b4a583. All 46 existing host tests and eight focused fake-clock cases passed. Actual console logging, timing and signal behavior remain unverified. No console send, commit or push. Next authorize this artifact and verify the home-screen control and readback.

## 2026-12-05 — Scheduled toast home-screen control

Sent the unchanged scheduled ELF once while the user was on the home screen. The sender disconnected after the ARMED reply. The user confirmed one popup and one blip. The probe log read back successfully and reported an attempted send at 60.000112099 seconds with API return code 0. The read-only observer found PID 286 absent at 12:41:29. Added the compatibility record and updated status. Exact exit status, gameplay and cancellation remain unverified. Next coordinate one gameplay trial with the same build. No commit or push.

## 2026-12-05 — Scheduled toast during active gameplay

Sent the unchanged ELF after the user confirmed active Lies of P gameplay. The user confirmed one popup and one audible blip. The probe log reported a send at 60.000077379 seconds with API return code 0 and the read-only observer confirmed PID 312 absent. Updated the compatibility record and status. The countdown began during play, so the home-to-game transition remains untested. Next verify how to cancel only the armed run. No commit or push.

## 2026-12-05 — Scheduled toast cancellation

Replaced the signal in probes/toast/scheduled.c with a file scoped to the armed run, avoiding a PID reuse race. Updated the design and compatibility records. The pinned SDK build, 46 host tests and eight timing cases passed. The user authorized one send and cancellation. Prospero Manager accepted the marker and readback reported cancellation after 6.000683260 seconds. The observer found PID 314 absent. The user confirmed no popup or blip through the original deadline and grace window. Positive scheduled delivery with this cancellation build remains untested on hardware. No commit or push.

## 2026-12-05 — Home-to-game transition

Sent the same cancellation-capable build once from the home screen. The user launched Lies of P and confirmed one popup and blip in active play. The log recorded the send at 60.000154678 seconds with API return code 0. The read-only observer found PID 316 absent. Updated the compatibility record and status. This completes the planned one-shot checks on this stack. The result does not establish scheduling across restart or rest mode. Next prepare the configurable scheduling design. No commit or push.

## 2026-12-05 — One-shot milestone checkpoint

The user requested a commit and push on the private experimental branch. Preserved the existing fake-clock checks in the host suite so the checkpoint can reproduce them. Reviewed the staged source and evidence for private settings, addresses, credentials and generated artifacts. Next design configurable reminder scheduling and restart behavior.

All 47 host tests passed, including the eight scheduled-toast timing cases in one test. The staged whitespace and privacy checks passed.

## 2026-12-05 — Manual prayer settings design

The user asked to start the local HTTP settings page for prayer times. Added docs/decisions/MANUAL_PRAYER_SETTINGS.md and linked it from the spec, status and decision log. Reviewed the existing web and scheduler proposals. The design covers the five daily rows, save behavior, missed alerts and repeat prevention. Proposed loopback for the first host prototype and explicit policies for multiple overdue alerts and daylight-saving transitions. No service code was written or run. Next review the design and build the local prototype.

## 2026-12-05 — Local prayer settings prototype

The user approved local development and requested a Test notification button. Added tools/prayer-preview.py, tools/prayer-preview.html and tests/test_prayer_preview.py. The preview keeps manual times and the reminder record in ignored local storage. Test delivery is simulated and separate from scheduled delivery. All 53 host tests passed, including HTTP validation, restart and time conversion checks. An initial Windows-side connection check failed. WSL loopback and the notification test endpoint responded on subsequent checks. Windows Python needed the existing Ubuntu timezone data to run the preview. No PS5 deployment, commit or push. Next review the page on the development computer before console HTTP and pairing work.

## 2026-12-05 — PS5 HTTP notification preview

The user asked to try the notification button on the console. Added probes/toast/http-preview.c, a build mode and a sender startup response. The first build needed the SDK IPv4 structure header. The subsequent build passed, and the host smoke test checked page load, origin and code checks, one accepted request and process exit. All 53 host tests passed. The test page does not save prayer settings. Next run the console preview once and verify the TV code and toast.

The first console send timed out waiting for startup and the expected port did not respond. The user confirmed the console was responsive. Removed the extra runtime library and verified that the second authorized send reached the listener setup. It reported a grouped startup error. The third authorized revision added precise errors and fell back to port 18080 when 8080 was occupied. The page returned HTTP 200. The user confirmed the browser showed Sent and the PS5 displayed a popup and played a blip. Early observer checks found the process present; the follow-up at 13:13:26 found it absent. Updated the compatibility record and status. Next work on persistent settings and pairing. No commit or push.

## 2026-12-05 — Audio probe removal and Media tile design

The user approved investigating a Media tile and requested removal of the earlier Athan Audio Probe. Matched PPSA97941 to the known unmounted source and exact four-file inventory. ShadowMount's title-scoped delete job completed. The first installed list still contained the title, so requested a separate exact-ID uninstall. The final checks found both source and registration absent. Recorded the removal in docs/compatibility/NATIVE_AUDIO_APP_TEST_01.md and added docs/decisions/MEDIA_LAUNCHER.md, linked from the spec, status and decision log. The launcher handoff is still untested. Next verify a supported launch mechanism and build a bounded local launcher probe. No commit or push.

## 2026-12-05 — Media tile launcher build

Added probes/toast/media-launcher.cpp and tools/build-media-launcher.sh. Used the pinned template's loopback-loader example and bundled the existing HTTP test as a fixed-port service. The native package validated five files, including byte-for-byte service ELF identity, and contains no private console address. Provisional title ID PPSA97942. Launcher SHA-256 8204ede19a9d4f60db4f07c33bc048fea32c72d7f90afece47b642fab070a4c7. Bundled service SHA-256 a909b9ad2ef0553d4121991dec15e62d062c51dac5ab1eca466e0b1c39a4eb30. All 53 host tests passed. Next collision-check and, if authorized, stage the exact title and test the handoff on the console.

After installation approval, the first staging invocation stopped before console contact because it referenced the wrong local manifest name. Corrected it, passed collision checks, and verified five uploaded files. The first registration check returned 404 during discovery. The user launched the tile and confirmed the service ready screen and code. Read-only checks confirmed registration and an HTTP 200 test page. The user switched into Demon's Souls and confirmed the popup and blip during gameplay. A later page check received connection refused. Recorded details in docs/compatibility/MEDIA_LAUNCHER_01.md. Service exit status and reopening behavior remain unverified. No commit or push.

## 2026-12-05 — Media tile service discovery

Added a loopback-only status response to probes/toast/http-preview.c and discovery before launch in probes/toast/media-launcher.cpp. The local smoke test returned the same PID twice and rejected a second bind. Package validation and all 53 host tests passed. Backed up and updated only the two approved executable files in PPSA97942 and verified both by hash. The user confirmed the same PID after closing and reopening, and that the original code triggered a popup and blip. A follow-up GET confirmed the one-shot listener was no longer accepting connections. Next design persistent storage and reusable pairing. No commit or push.

## 2026-12-05 — Web preview and Media launcher checkpoint

The user requested a checkpoint on the private experimental branch. Included the local prayer settings preview, console notification test, Media launcher and service discovery, and the compatibility records for those tests and the old probe removal. Verified private repository visibility and reran all 53 host tests successfully. Reviewed the staged index and diff for private addresses, credentials, local settings, raw records and binaries. Next design persistent prayer settings and reusable browser pairing.

## 2026-12-05 — One-ELF Adhan installer

The user clarified that running one ELF should set up the Media icon and asked for local preparation only. Added probes/toast/install-media.c and tools/build-adhan-installer.sh. Updated the launcher packaging, protocol allowlist, specification and project records. Built Adhan.elf with the existing launcher and service and a separate provisional Adhan title ID. Host simulation verified all five files, safe repeat and collision behavior, and rollback on metadata publish failure. All 53 host tests and final checksum and whitespace checks passed. No console contact, commit or push. Next wait for authorization, check for a title collision and test automatic registration.

## 2026-12-05 — Media launch probe cleanup

The user requested removal of PS5 Athan Launch Probe before testing the new installer. Verified the exact PPSA97942 title and five-file inventory. An initial unmount returned HTTP 409, the source-path delete returned HTTP 403, and a subsequent Prospero Manager deletion stayed queued. The user confirmed the app was closed and reported that large copies were underway. Cancelled only our queued deletion and completed the title-specific ShadowMount delete after checking it was unmounted. Verified five files removed and the Media entry absent after the final uninstall. The new installer remains local. Next wait for authorization to test it. No commit or push.

## 2026-12-05 — One-ELF setup on the PS5

The first read-only check could not reach the manager. After the user confirmed readiness, the collision check passed. Sent Adhan.elf once, received result 0, verified all five file hashes and confirmed automatic registration as Adhan (PPSA97943). The user opened the tile and confirmed the service started. The first reentry showed no ready reply. A full close and reopen restored the service and the browser reported Sent, but the user saw no popup and heard no blip. Updated status and compatibility notes. Next check notification presentation in a fresh run. No commit or push.

In the fresh trial, the user returned to the PS5 home screen after opening Adhan and confirmed Sent, a popup and an audible blip from the browser test. No installer resend was needed. Updated status and the installer compatibility record. The earlier silent request and startup error remain unexplained. Next design persistent settings and reusable pairing.

## 2026-12-05 — Adhan Media icon

The user asked for an icon that represents the call to prayer. Added an original dawn mosque and minaret raster generator in tools/draw-adhan-icon.py and applied it only to the Adhan installer package. Inspected the rendered image and verified the rebuilt installer checksum and embedded PNG. The other four title files retained their tested hashes. No console contact, commit or push. Next refresh the installed icon when authorized and check the Media display.

## 2026-12-05 — Adhan installer checkpoint

The user requested a commit and push of the installer, console evidence, probe cleanup and revised icon to the private experimental branch. All 53 host tests passed and the local installer checksum matched. Reviewed the staged files and diff for private data and generated artifacts. The revised icon still needs a console refresh and visual confirmation. Next design persistent prayer settings and reusable browser pairing.

## 2026-12-05 — Installed icon refresh and settings design

Replaced the Adhan source icon only and verified its hash. The user still saw the waveform and ShadowMount served the old icon. The approved title-only refresh returned HTTP 409 with runtime_prepared. A normal scan was queued and deferred with the same reason. The installed entry remains in place. Added docs/decisions/PS5_SETTINGS_STORAGE.md and linked it from status and decisions. Next recheck the icon after normal runtime release and validate app-owned settings storage. No commit or push.

After the user restarted the PS5, refreshed the Adhan registration using its retained source. ShadowMount confirmed the title was installed and served the revised icon hash, and the user saw the mosque and minaret in Media. Updated the compatibility record and status. Next verify PS5 settings storage and readback after service restart. No commit or push.

## 2026-12-05 — PS5 settings storage probe

Added probes/toast/storage-probe.c, two build modes and bounded sender replies. Local simulation verified write, fresh read and existing-path refusal. All 53 host tests passed. On the PS5, the writer flushed and replaced the sample settings, then a separate reader verified exact bytes and owner-only file modes. Recorded both artifacts and outcomes in docs/compatibility/ADHAN_STORAGE_01.md and linked the design and status. The sample remains in its isolated directory. Reboot persistence and the full settings service remain untested. Next integrate the prayer page and pairing. No commit or push.

## 2026-12-05 — Paired prayer settings preview

The user approved connecting saved prayer times and remembered browsers. Added an optional paired mode in tools/prayer-preview.py and browser pairing and revocation controls in tools/prayer-preview.html. Updated tests/test_prayer_preview.py and the settings design and status. All 55 host tests passed, including a fresh server with saved times and a remembered browser, rejection of unpaired requests, code use/expiry, and revocation. The native SDK has a SHA-256 header but inspection found no corresponding linked implementation. Next verify a console-compatible hash implementation and connect the PS5 service to the established storage approach. No console send, commit or push.

The user then chose the simpler trusted-LAN flow without browser pairing for the first version. Updated the spec, decision and status. The paired host preview remains optional and no credential hashing is needed for the initial console settings milestone. Next connect the PS5 page to persistent prayer settings and verify restart behavior. No code change or console activity in this scope update.

## 2026-12-05 — Native PS5 settings page

Added probes/toast/settings-store.h and a bounded settings mode in probes/toast/http-preview.c. Reused tools/prayer-preview.html for the PS5 page and added the native build target and sender startup reply. Cross-build and all 55 host tests passed. A focused native-source host run verified save, fresh-process reload, a test notification call, explicit stop, and invalid, stale and cross-origin request handling. Updated the console test plan and status. The test ELF does not run the daily schedule or replace the Media tile. Next run the standalone test if authorized.

With the user's approval, ran the standalone test. Four startup attempts reached the console and failed in storage loading. Read-only inspection confirmed the expected empty directory and permissions. A fixed absolute settings-file open allowed first startup. The final ELF served the page and the user confirmed Save, a real popup and blip, and Stop. A second process loaded the saved revision, and the user confirmed the settings remained and stopped it. Updated compatibility and status. Actual daily scheduling and tile integration remain next. No commit or push.

## 2026-12-05 — PS5 settings checkpoint

The user requested a commit and push before scheduler integration. Included the installed icon verification, storage and settings probes, shared page, and console evidence. The first version remains a trusted-LAN page without pairing. All 55 host tests passed and the tested settings ELF checksum matched. Reviewed the staged file list, index and diff for private data and generated artifacts. Next link saved settings to the scheduler and Media tile.

## 2026-12-05 — Manual prayer scheduler test build

Added the native scheduler and durable reminder record, bounded timezone resource generator, next-reminder display, and matching Media launcher build mode. Updated the existing settings service and build tools. The cross-build and 55 host tests passed. Focused checks covered next event, grace/expiry, restart claim logic, a backward clock and daylight-saving transitions. The package is local and the service remains a three-minute trial. Next verify a scheduled popup and blip and no repeat after restart on the PS5.

The user authorized the bounded trial, saved a near-future schedule on the PS5 and confirmed an automatic popup and blip. A fresh service process was started, and the saved claim matched the settings revision. Redacted timing checks showed the restart was outside the two-minute window. Updated compatibility and status. Next coordinate a faster restart before testing the packaged Media upgrade. No commit or push.

## 2026-12-05 — Duplicate reminder after restart

The user approved a controlled restart trial. The first temporary schedule missed because the development clock differed from the console clock. Restored the original settings and stopped the test. In the retry, chose the due time from the saved console scheduler timestamp. The first process reported one send and persisted its claim. The new process started inside the two-minute window, reported no repeat for 20 seconds and kept the claim unchanged. Restored and verified the user's original settings and stopped the service. Recorded the result and updated status. Next authorize and test the packaged Media launcher upgrade. No commit or push.

## 2026-12-05 — Media tile scheduler integration

The user authorized updating PPSA97943. Verified the exact unmounted title and backed up its previous launcher and service. Replaced only the two executable files and verified their hashes. The user confirmed that opening the tile showed the saved settings and next reminder without a TV code. A read-only check confirmed those states without recording prayer times. Updated compatibility and status. The installed service still ends after three minutes. Next verify a controlled long-running service with clean shutdown and gameplay coexistence. No commit or push.

## 2026-12-05 — Long-running Adhan in gameplay

Added the long-running build mode, launcher handshake and Stop Adhan control. Built the matching package. All 55 host tests and focused lifecycle checks passed. With approval, updated only the two executable files in PPSA97943 and verified readback. The user launched from Media and confirmed an automatic popup and blip during Demon's Souls. The listener remained reachable at 251 seconds, and the scheduled reminder claim persisted. Restored and verified original settings, sent the stop request, and confirmed the listener no longer accepted connections. Added the compatibility record and status. Exact exit status, extended runtime and rest mode remain unverified. No commit or push.

## 2026-12-05 — Gameplay scheduler checkpoint

The user requested a commit and push before extended lifecycle testing. Included the native scheduler, timezone generator, long-running Media build, Stop Adhan control and console evidence. All 55 host tests passed and the installed service build checksum matched. Reviewed the staged index and diff for private data and generated artifacts. Next run a longer active session, then check rest and resume separately.

## 2026-12-05 — PS5 browser settings launcher

The user requested opening the settings page on the PS5 itself from Media. Reviewed the pinned SDK browser sample. Added a browser-launcher mode to probes/toast/media-launcher.cpp and tools/build-media-launcher.sh. Built and hash-verified the package. The service executable and other assets match the previous build. All 55 host tests passed. Console browser launch and controller input await a title test.

The user authorized a launcher-only update. The upload and attempted restoration both returned HTTP 409. Readback verified the old launcher was still in place, so no recovery write was needed. Prospero Manager had one running and four queued file jobs. At the user's request paused the update until the transfers finish. Updated compatibility and status. No copy jobs were interrupted and no commit or push occurred.

The user reported Prospero Manager was ready. Verified the queue, replaced only Adhan's launcher, and confirmed its hash. The user opened the page on the PS5 and could edit inputs with the controller. They clarified that the visible native launcher screen before the browser is still different from the browser-only Media shortcut they want. Recorded the working path and the remaining browser-only cold-start question. No commit or push.

## 2026-12-06 — Browser-only Media shortcut

The user approved a separate test shortcut. Added a narrow shortcut build mode to the installer and sender. The pinned SDK title registration API links, and all 55 host tests passed. No title or folder collision was detected. The first send failed at connect with zero bytes transferred. Next retry when the loader is available and check the warm and stopped service cases. No commit or push.

After the user enabled ELF Loader, two complete transfers produced no startup reply. Neither a title entry nor a new app folder appeared under the SDK sample's install root. Staged just the test shortcut's icon and metadata through the existing ShadowMount root and verified both by readback. A normal scan did not produce the title in the subsequent registration checks. Updated the compatibility record and status. Browser-only selection and cold startup remain blocked on registration. No change to the working Adhan title, commit or push.

The user confirmed only the original Adhan tile is visible. Compared Web File Manager and the staged test metadata and reviewed title-specific ShadowMount messages. The metadata shape matched, and ShadowMount logged two source mount failures despite copying the test metadata. Recorded the blocker. Next look for a supported direct-registration route. No console writes, commit or push in this follow-up.

The user retried discovery in ShadowMount and saw an installation attempt. The test tile still did not appear in Media. Updated the compatibility record. The original Adhan tile remains the working entry point. Next investigate direct shortcut registration. No console writes, commit or push.

## 2026-12-06 — Shortcut registration checkpoints

The user approved the diagnostic. Added fixed startup checkpoints to the shortcut installer. The loader transferred the ELF and returned the entry checkpoint, then timed out before symbol resolution was confirmed. A resident-symbol-only retry returned -4 and stopped before modifying files because at least one registration symbol was unavailable. Updated compatibility and status. Browser-only registration remains blocked. No commit, push or change to the working tile.

## 2026-12-06 — Quiet browser handoff

The user approved trying a launcher without the visible native screen. Added a quiet-browser mode in probes/toast/media-launcher.cpp and tools/build-media-launcher.sh. It attempts the browser handoff before starting the renderer and uses the existing screen for error reporting. The package built successfully, the scheduler and title assets retained their hashes, and all 55 host tests passed. Next update the exact launcher with approval, then observe the PS5 shell transition and browser. No console write, commit or push.

The user confirmed Adhan was closed. Backed up and replaced only the launcher, verified its hash and confirmed that the other package files matched. The user opened the tile and saw the prayer settings page directly. Updated the compatibility record and status. Cold service startup remains unverified for this launcher. No commit or push.

## 2026-12-06 — Settings over the PS5 menu

The user requested a dimmed PS5 menu behind the browser. Added the menu-overlay build mode and a launcher exit after an accepted browser request. Built the package, verified unchanged service and assets, and passed all 55 host tests. After approval and app closure, backed up and replaced only the launcher and verified its readback. The user confirmed the settings page remained visible over the faded PS5 menu. Updated compatibility and status. Next verify the same handoff starting with the service stopped. No commit or push.

## 2026-12-06 — Automatic prayer times preview

The user approved automatic calculation using a city or coordinates in addition to timezone. Added the host calculator and location, method and Asr controls in tools/prayer-preview.py and tools/prayer-preview.html. Updated the specification and tests. An initial test selected yesterday's occurrence and failed. Corrected the fixture to select the first prayer after setup. All 57 host tests passed, including unavailable summer twilight and the London solar reference checks. Native calculation and high-latitude adjustment remain open. No console update, commit or push.

The user approved continuing with validation. Added optional angle-based night portions in the host calculator and settings page. The web lookup could not open the reference API, but the public test coordinates worked through the command-line request. Checked all five times against winter and summer reference results for London. All 58 host tests passed, including the case where polar conditions leave twilight unavailable. Next port the verified behavior to the native scheduler. No console update, commit or push.

## 2026-12-06 — Native automatic prayer times

Ported the solar calculations to probes/toast/solar-times.h and integrated them with the native scheduler, settings store and shared page. The first link could not find a separate libm. The pinned SDK's libc exports provided the needed math functions. Cross-built the isolated test and the main package. The main package service exceeded the prior 256 KiB launcher limit, so raised the bounded transfer and package checks to 512 KiB. All 58 host tests passed. A focused native-source host run verified legacy manual settings, automatic save and restart, and ten reference values. Next send the isolated preview with approval, without replacing the installed tile.

With approval, sent the three-minute preview to port 18081. The PS5 matched all ten fixed reference values to the minute. Served the page, saved a public London automatic example with all reminders off, and verified the readback from isolated storage. The existing title and settings were not changed. Updated compatibility and status. Next prepare backup and rollback for an authorized Media upgrade. No commit or push.

The user confirmed all five calculated times were visible in their browser on the PS5-hosted preview.

## 2026-12-06 — Automatic prayer times Media upgrade

The user approved backing up the Adhan settings, updating the installed Media tile and testing one automatic reminder during gameplay. WSL Git status confirmed existing work in progress. Prospero Manager was reachable from Ubuntu WSL after the Windows check failed. The user confirmed the tile was closed. The running Adhan service returned HTTP 403 to two stop attempts, so the update stopped before backing up or writing console files. Next use the browser's Stop Adhan control and verify the service is down before updating. No commit or push.

The user stopped the service from the browser. Saved a private backup of both executables, the settings record and the reminder ledger. Prospero Manager rejected a normal upload and the textual overwrite flag with HTTP 409 because the destination existed. The numeric overwrite flag succeeded. Verified readback of both new executables and checked that both data files still matched the backup. Next open the updated tile and run one automatic reminder in active gameplay.

The user confirmed the updated automatic checkbox was visible in the PS5 browser and on their computer. The regular service also returned the new page and automatic city metadata, and read the legacy manual settings. A temporary gameplay trial aborted before delivery when the test script's timing or next-reminder assertion failed. The exact assertion was not captured. The script restored both data files byte for byte and verified permissions after stopping Adhan. A retry reached no listener and made no settings changes. Next confirm what the Media tile displays when relaunched and verify that the regular service is reachable before arming another test. No commit or push.

The next Media launch succeeded and the regular service read the restored manual settings. With the user in active gameplay, temporarily enabled one automatic Isha at 18:08 UTC using synthetic coordinates. The API showed Isha as the next reminder at the calculated minute, but the scheduler never reported delivery during the polling window. Stopped the service and restored and read back both original data files. Awaiting the user's observation. Next capture the scheduler status and ledger before restoring the settings to distinguish a clock, storage or delivery issue.

## 2026-12-06 — Missed automatic reminder follow-up

The user reported that no popup appeared in gameplay. A host test using the native C scheduler and generated timezone data with a simulated clock selected automatic Isha at the calculated minute and did not repeat it. The hardware failure remains unexplained. The next console diagnostic needs the live scheduler status and saved reminder record before cleanup. No console changes, commit or push.

## 2026-12-06 — Automatic reminder clock diagnostic

The 2026-12-06 diagnostic took a fresh private snapshot before changing settings. The existing ledger covered all five prayers for the current UTC civil date, so the retry used a synthetic location and a timezone already on the following civil date. The PS5 recorded the new revision without claiming the prayer. Its recorded apply time was 139 seconds later than the development host's setup time, and the next reminder was not on the expected civil date. The test stopped and restored both original files with verified readback. The first restart attempt found Adhan absent while ELF Loader was reachable. A deliberate Media launch restored reachability. Next schedule using the measured offset and confirm the future due time against the PS5's recorded apply time.

2026-12-06. The clock-adjusted gameplay diagnostic passed. On the existing Media build, Adhan calculated Dhuhr using a temporary synthetic location, showed it due 107 seconds after the console accepted the settings, persisted its claim, and reported a successful send. The user confirmed the popup and audible blip in active gameplay. The measured clock difference was again 139 seconds. Restored and verified the two fresh pre-test records and stopped Adhan. No console binaries changed, commit or push. Next verify one automatic reminder starting from the Media tile after a full reboot, then evaluate optional startup and duplicate-instance behavior.

## 2026-12-06 — Reboot test and clock reference

On 2026-12-06 the PS5 recorded the test settings about 139 seconds (2 minutes 19 seconds) ahead of the development PC on two checks. This is a measured difference for that session. For future timed tests, measure again and confirm that the due time is still in the future on the PS5 when the settings take effect.

The user reports that a full power cycle requires their usual homebrew startup first. The reboot test starts after that setup is ready and ELF Loader is available. Open Adhan from Media, then confirm one automatic prayer reminder during active gameplay. Automatic startup before homebrew initialization is outside this test. Any optional auto-start should run as part of the existing homebrew startup and be tested separately.

Updated the project notes and checked the diff. No console test or configuration change in this session.

## 2026-12-06 — Post-reboot Media test

2026-12-06. Post-reboot Media test passed. The user confirmed a full PS5 restart followed by their usual homebrew setup, opened Adhan from Media and entered active gameplay. The installed service read the original manual settings and scheduled one temporary automatic Dhuhr using a synthetic location. Dhuhr was due 82 seconds after settings took effect on the console. The service persisted the claim and reported a successful send. The user confirmed the popup and audible blip. The PC-to-console check again showed the PS5 ahead by about 138 seconds. Restored and read back both pre-test files, then confirmed Adhan was stopped. No binary change, commit or push. Next evaluate optional startup after homebrew initialization and verify that opening the Media tile reuses the same service.

## 2026-12-06 — Default auto-start preference

The user chose a **Start Adhan with homebrew** checkbox checked by default. Recorded the accepted behavior in PROJECT_SPEC.md and docs/DECISIONS.md and updated docs/STATUS.md. The choice applies to supported startup setups. Next verify registration and opt-out behavior on hardware. Documentation only.

## Payload Manager Autoload trial

2026-12-06. Prepared an ignored, hash-verified copy of the exact Adhan service used in the successful Media test for a temporary Payload Manager Autoload trial. The console answered the documented read-only info request as Payload Manager 0.6.6, API level 1. Its public API documents installed-payload status, update and launch, and has no startup registration endpoint. Use the supported Autoload UI for the compatibility trial. Next add only the Adhan test entry, start Payload Manager after reboot without opening Adhan, and compare the service process before and after opening Media. Remove the test Autoload entry afterward. No console files or startup settings changed.

## 2026-12-06 — Focus on Adhan itself

The user deferred auto-start and asked to focus on the core app. Updated tools/prayer-preview.html to show actionable reminder and service status and ignore an in-flight poll after stop or a settings save. Updated the status, decision and specification notes. All 58 host tests passed. WSL had no Node binary for the script check, so ran the JavaScript syntax check with Windows Node successfully. Cross-built the native Adhan service. No deployment, commit or push. Next verify the status behavior in the PS5 browser.

## Adhan status page on PS5

2026-12-06. Installed the updated status-page service in the existing Adhan Media tile. The replacement service SHA-256 was 0495b673e7ba0ab3f706bf6eb18337f7b3a0f71e454da936da6be89715af92ab. Verified the private backup and confirmed the launcher and other package assets already matched. Replaced only the service and verified readback. The settings and reminder records matched the backup at installation. The regular service served the revised page and provided an upcoming reminder from the existing schedule. In the PS5 browser the user saved the same fields, confirmed the next reminder remained visible, and confirmed that Stop Adhan showed the stopped state. An unexpected connection loss and recovery remains untested on the PS5. Auto-start remains deferred. No commit or push.

## 2026-12-06 — Responsive automatic settings layout

The user reported excess vertical scrolling in automatic mode. Updated tools/prayer-preview.html to put the calculation controls next to the prayer list on wider screens. Related fields share a row where space permits, with responsive stacking and visible focus. All 58 host tests passed and the Media package cross-built. The initial headless Chrome run produced no result. A rerun measured a side-by-side layout at a 944 by 445 viewport and a stacked layout at 500 by 635. Save was visible in both preset views, neither had horizontal overflow, and switching to custom coordinates exposed its fields. The initial overflow measurement included scrollbar width and was corrected to use the browser's client width. No console update, commit or push. Next verify actual viewport fit and controller focus on PS5.

## 2026-12-06 — Default dark theme

The user requested default dark mode. Updated tools/prayer-preview.html with dark and light palettes for the page and form controls, a theme button, and a per-browser preference. Updated status and specification. All 58 host tests passed. Local Chrome verified the initial dark theme, switching to light, keeping light across reload, and switching back. Cross-built the Media package. No deployment, commit or push. Next verify the theme and wide layout in the PS5 browser.

## Wide layout and dark theme on PS5

2026-12-06. Installed the wide-layout, default-dark Adhan build at the user's request. Confirmed Prospero Manager was reachable and the Adhan listener was down. Backed up the existing service and both data records privately. Replaced only the service executable in PPSA97943. Verified the new service SHA-256 eb31105f5f860512fce8e6d69e02e4105c6d601e65d3c2a22307818a1228b37d on readback. The other package files were already identical and both data records still matched the backup. Next open the Media tile and check the default theme, automatic layout and controller focus on the TV. No commit or push.

## 2026-12-06 — English and Arabic settings

The user requested an English/Arabic UI switch. Updated tools/prayer-preview.html to translate controls, prayer names, the next reminder, service messages and accessible labels. Arabic uses right-to-left layout while time values, coordinates and timezone identifiers retain their formats. Switching preserves unsaved fields and stores the preference in the browser. The notification popup itself is outside this settings-page change. All 58 host tests passed. A Chrome fixture checked the English default, Arabic direction, localized schedule and notification feedback, preserved edits, reload persistence and switching back. The Media package cross-built. No console update, commit or push. Next verify rendering and controller navigation on PS5.

## Bilingual service installation on PS5

2026-12-06. Installed the bilingual Adhan service in the existing Media tile at the user's request. Stopped the running Adhan service and confirmed the listener closed, then made a private backup of the service and both data records. Replaced only the service executable. Readback matched SHA-256 6ea74b49ff0750dd3cd739f62e9212f204c027a14c53c26cd6a0f805753733db. The saved settings and reminder history still matched the backup. Next open the Media tile and verify the language menu, Arabic layout and controller focus on the TV. No commit or push.

## 2026-12-06 — Arabic text size and timezone selection

The user asked for bigger Arabic text and reported difficulty selecting a timezone. Updated tools/prayer-preview.html to increase Arabic typography and replace the text-only timezone suggestions with a select control, common choices and optional typed entry. A preset city supplies its timezone and displays it. Manual mode and custom coordinates use the chosen timezone. All 58 host tests passed. Chrome verified the larger Arabic text and saving a menu, preset-city or typed timezone even without browser timezone-list support. The PS5 package cross-built. No deployment, commit or push. Next verify fonts, focus and timezone selection on the PS5 controller.

## Arabic-default service on PS5

2026-12-06. The user chose Arabic as the default and authorized installation. Updated tools/prayer-preview.html to start in Arabic and right-to-left for browsers without a saved choice. Local checks verified that Arabic is the default and an explicit English preference is preserved. All 58 host tests passed and the Media package cross-built. Stopped the previous service, took a verified private backup and replaced only the Adhan service in PPSA97943. Readback matched SHA-256 47741dd897f9bf8be8236ab00ca22abba29fa0350754295620fd149ec185b546. Both persistent records still matched the backup. The build includes the larger Arabic text and timezone dropdown. Next open the Media tile to verify the Arabic layout and dropdown with the PS5 controller. No commit or push.

## 2026-12-06 — Settings layout and timezone search

The user asked for larger English text, more room around the title, refined prayer times and dropdown styling, and a shorter timezone list. Updated tools/prayer-preview.html to move storage status below settings, emphasize the next reminder, group prayer times and limit the timezone menu to common zones plus the current saved choice. Search returns up to five matches and accepts a full timezone identifier. All 58 host tests passed. Chrome checked the larger English text, footer placement, saved uncommon zone, English and Arabic searches, and selection with browser timezone enumeration disabled at two window sizes. The Media package cross-built. Next check sizing, physical controller focus and search on the PS5. No deployment, commit or push.

## Settings layout and timezone search on PS5

2026-12-06. At the user's request, installed the tested compact settings layout and timezone search in the existing Adhan Media tile. Verified a private backup of the old service and both saved records before replacing only the service executable. Readback matched SHA-256 95e3abe5ec2f752fde6db6d1d765f263837c8c0fc2a95d6fa3c5a1cec77a41e9. Both saved records still matched the backup. Next open the tile and check title visibility, dropdown navigation and timezone search with the PS5 controller. No commit or push.

## 2026-12-07 — City-first setup and PS5 installation

The user approved city-first setup and authorized ongoing installation of completed Adhan updates on their PS5. Updated tools/prayer-preview.html, tools/prayer-preview.py, probes/toast/settings-store.h and probes/toast/http-preview.c. Added an offline city picker, Cairo/Riyadh/Dubai presets, a preview endpoint that leaves both records alone, explicit Start reminders, and a summary that opens before editing existing settings.

All 58 host tests passed. A local run of the native service verified Cairo, five default enabled reminders, no writes during preview, persistence after explicit save and rejection of a stale revision. The initial Chrome fixture collided with a page variable. The corrected fixture verified Arabic city search, preview, changing a reminder toggle, explicit save and returning to settings. The PS5 package cross-built. Verified a private backup and replaced only the service. Console readback matched SHA-256 4847fe1f8d3f5ba87ebc52af771cd682c979d86d1ebd9df2942830fa9d1d2016, and the two console data files matched their pre-update backups. No Git commit or push. Next verify the summary in the PS5 browser and use separate storage for a fresh-console trial.

## 2026-12-07 — Arabic timezones, reset, and reminder bells

The user requested Arabic timezone names, the ability to reset setup, and bell icons for prayer reminder toggles. Updated tools/prayer-preview.html and tools/prayer-preview.py, probes/toast/http-preview.c and probes/toast/settings-store.h. Embedded Arabic CLDR 48 city labels and documented the license in THIRD_PARTY_NOTICES.md. Reset is same-origin and revision-checked, clears saved setup atomically, keeps reminder claims and opens first-run setup. The bell remains a labelled native checkbox.

All 58 host tests and the PS5 build passed. A native service test with isolated storage verified rejection of unauthenticated-origin and stale reset attempts, reset across a restart, preserved history and successful setup preview afterward. Chrome verified Arabic London and Cairo, English identifier preservation, bell on/off, reset cancellation and confirmed return to setup. Installed only the service and verified SHA-256 b76946f4569cc89fb0883607286054c8eb192ae690af39f03bb6dcc48619fa46. Made a private backup and read back matching pre-update settings and ledger. Reset was not invoked on the PS5. Next verify physical controller behavior. No commit or push.

## 2026-12-07 — City search on PS5 and manual setup guidance

The user confirmed Reset setup worked and described missing city results, the on-screen keyboard covering results and a manual save without entered times. Updated tools/prayer-preview.html, tools/prayer-preview.py and probes/toast/settings-store.h. Added Casablanca, Morocco and more flexible English and Arabic city/country matching. Placed city results above the search input. Split manual entry and automatic custom-coordinate setup, explained the required inputs and blocked saving a manual schedule with no entered times. Manual summaries now identify unset times.

All 58 host tests passed. Chrome checked Casablanca searches in both languages, result placement, automatic preview, blank manual save rejection and direct custom-coordinate setup. A local native service checked Casablanca metadata, five calculated times before saving, and explicit save. The PS5 package cross-built. Replaced only the installed service after a verified private backup, and readback matched SHA-256 31ea627438eecaa61f73b5ced3d8a2a684d5b38b66dfd91564b41ccdcf5a22c0. Both data records matched the backup. Next check actual keyboard placement on the TV. No commit or push.

## 2026-12-07 — Arabic test popup and bell refinement

The user requested Arabic text for the PS5 test notification and a clearer reminder bell. Updated tools/prayer-preview.html and probes/toast/http-preview.c. The UI supplies its selected language for the test popup. The service sends a fixed message in that language. Scheduled reminder text was outside this change. The redesigned bell retains its labelled checkbox and crossed-out off state. All 58 host tests passed. Chrome checked bell states and the language header. A local native test captured the exact Arabic and English popup payloads and verified the existing rate limit. The PS5 package cross-built, and the service replacement verified on readback as SHA-256 33a8f3a00bb3e6b4bd4185c1509c592fad6ce7a75b1ab0ed4c5bbd919f155ae6. Both saved records matched the private backup. Next check Arabic text and bell appearance on TV. No Git commit or push.

## City results below the search field

2026-12-07. The user confirmed the PS5 keyboard opens above the focused city search and covered results placed above the field. Moved results and search feedback below the input in tools/prayer-preview.html and updated the project specification. All 58 host tests passed. Chrome confirmed that results appear below the focused field, searching keeps focus and Casablanca still previews. Cross-built and installed only the service; readback matched SHA-256 80d23f076ffbc6a673c631b9098da8aa25ddc4d1d9f7bce397e25a9c6fff34d1. Both console data records matched the private backup. Next verify that the PS5 on-screen keyboard leaves the lower results visible. No Git commit or push.

## Side-by-side city search and bell buttons

2026-12-07. At the user's request, adjusted tools/prayer-preview.html so on wide screens the city search and results each use about half the available width, with results physically on the right in both languages. Narrow screens stack. Editable bells have a button border and focus highlight. Updated the specification. All 58 host tests passed. Chrome checked both languages and viewport widths, city selection, bell border, focus and toggling. Cross-built and installed only the service, verified SHA-256 221520f8af9f1bcb95e7bd6b72ef5f3d40129f1cb395ba095b9848b3e214a614 on readback, and compared both saved records with the private backup. Next check the PS5 keyboard and controller on the TV. No Git commit or push.

## Mirrored Arabic city search

2026-12-07. The user confirmed the side-by-side layout was better and requested that Arabic mirror it. Updated tools/prayer-preview.html and the specification. Wide Arabic shows search on the right with results on the left. English keeps search on the left. Narrow layouts still stack. The 58 host tests passed, Chrome verified both directions and narrow layout, and the PS5 build succeeded. Installed and readback-verified SHA-256 dae3055ca275e95cdb3129104a7c4f49dc951c2241d42046b86a30db6334078f. Both console data files matched the private backup. TV keyboard placement remains to be checked. No Git commit or push.

## Expanded offline city catalog

2026-12-07. Expanded the offline city catalog from 7 to 921 presets across 244 countries and territories. Retained the existing preset IDs and coordinates. Selected national capitals and populous places from a GeoNames snapshot, with Arabic names where available and CLDR territory labels. Both services now use tools/adhan-cities.json, with tools/build-adhan-cities.py generating the C header. Initial and filtered city lists stay short, and the settings menu retains the saved selection. All 58 host tests passed. Chrome verified the default list limit, Arabic country search, exact city priority and editing with a saved city. A native test read all 921 options and previewed Tokyo, Toronto, Istanbul, Nairobi and Sydney without saving. The first full-catalog service was 528,960 bytes and exceeded the existing 512 KiB package limit. Omitted release debug information and successfully rebuilt within the limit. Installed only the service and verified readback SHA-256 419c01ff2ed6fdea77696ad574e131bfca57eb2a07e1f9dcd3958c6a06d469cf. Both saved records matched the private backup. Next verify first load and city searching with the PS5 controller. No Git commit or push.

## Browser test cleanup

2026-12-07. Removed the obsolete Adhan Browser Test at the user’s request. All five files under /data/homebrew/ADHN97943 and /user/app/ADHN97943 matched the local test metadata and icon. Prospero FTP returned 226 for the first deletion, which the client treated as unexpected. Rechecked remaining files and completed cleanup. Both parent listings confirmed the test folders absent and PPSA97943 present. The main launcher, service, metadata, settings and reminder history matched across the resumed cleanup. Next check for any repeat install notice at the next normal ShadowMount Plus start.

## 2026-12-07 - Cambridge and 50,000 offline locations
Requested expanded coverage and PS5 deployment. Added tools/expand-cities.py and cities.tsv, generator checks, native city-search.h, settings and HTTP integration, browser and Python search, installer and packaging changes, preview regression test, notices and decision. Initial temporary source path disappeared. Retried with verified inputs under build. Initial Chrome injection missed the implicit head. Corrected fixture passed Cambridge UK selection. All 59 unit tests passed. Local native preview, save and reload passed. Built the 8,066,568-byte installer. [PS5 deployment and next checks](compatibility/ADHAN_CITIES_01.md) cover the verified two-file update and remaining hardware launch test. No Git commit or push.

## 2026-12-07 - Distinguish Cambridge results
Updated tools/expand-cities.py, cities.tsv, tests/test_prayer_preview.py, spec and notices. First English-only pass left 20 duplicate Arabic labels. Added checks for both languages, region and district names and coordinate fallback. Changed 3,804 rows with all IDs, coordinates and zones preserved. All 60 tests passed, including state search. Native host Cambridge preview and restart passed. Installer rebuilt. [Hardware readback](compatibility/ADHAN_CITIES_01.md) passed. Next check the TV layout for longer labels. No commit or push.

## 2026-12-07 - Clickable search in Change settings
Replaced the confusing location dropdown in tools/prayer-preview.html with shared setup result buttons, retained custom coordinates and added a preview before Save. Paused schedule refresh during edits to preserve the preview. Updated spec and status. All 60 tests passed. Chrome mock verified Cambridge selection, preview beyond the refresh interval and one explicit save. Native host search, calculation and restart passed. Rebuilt installer and [verified service replacement](compatibility/ADHAN_CITIES_01.md). Next check controller behavior on TV. No Git commit or push.

## 2026-12-07 - Dashboard and settings redesign
Combined approved dashboard and city dialog in tools/prayer-preview.html with separate settings, advanced disclosure, Cancel and responsive Arabic and English layout. Added nextSeconds to probes/toast/http-preview.c and tools/prayer-preview.py. Updated spec, decision, status and compatibility. Initial Chrome height exceeded a short viewport. Moved time zone into the location button and tightened spacing. At 1264 by 625 the mock dashboard measured 574 pixels high and settings 594. Narrow picker checked at 500 pixels wide. Chrome mock passed countdown, language switch, dialog close, bell cancel, Cambridge preview and explicit save. All 60 host tests and native host search, calculation, save and restart passed. Rebuilt installer e07e15090f0cd131a207fa46d625484c6e8896a1cf79dc1741a0d3ac172ac175. [PS5 service readback](compatibility/ADHAN_CITIES_01.md) passed. Next verify actual TV and controller behavior. No commit or Git push.

## 2026-12-07 - Larger dashboard text
Increased prayer labels and general text in tools/prayer-preview.html as requested. Chrome measured 24.7px dashboard labels and 19px base text, with Arabic and English dashboard and settings fitting 1264 by 625. All 60 tests passed. Rebuilt installer and [verified PS5 service update](compatibility/ADHAN_CITIES_01.md). Next confirm TV readability. No Git commit or push.

## 2026-12-07 - Arabic spelling and typo matching
Requested three search layers after one Cambridge spelling returned Ohio alone. Updated tools/expand-cities.py, cities.tsv, native city-search.h, Python and browser previews and tests/test_prayer_preview.py. Normalized Arabic variants, added alternate names and limited typo tolerance. Updated spec, decision and status. All 61 tests passed. Host native checks covered four Arabic spellings, typos, UK and Ohio filters, unrelated input, preview, save and restart. Chrome replayed host responses with full presets and verified all seven Cambridge results, London and Casablanca. Rebuilt installer 30358701b9e5c7a852d8a8d16623e106729614797f112f0b805b590dc920c661. [PS5 readback](compatibility/ADHAN_CITIES_01.md) passed. Next check TV search. No Git commit or push.

## 2026-12-07 - Dashboard bells and Back
Requested immediate bell toggles and Circle to return from settings. Updated tools/prayer-preview.html, spec and decision. Chrome mock passed focus, rapid writes, failed save rollback, Back, Escape and discard. All 61 host tests passed. Rebuilt installer and [verified service-only deployment](compatibility/ADHAN_CITIES_01.md). Actual Circle handling needs controller verification. No Git commit or push.

## 2026-12-07 - Mihrab theme
Applied requested emerald, gold and ivory palette and decorative inline SVG in tools/prayer-preview.html. Updated spec and decisions. Inspected local Arabic and English mock renders. All 61 tests and build passed. Rebuilt installer c8cb6a5f44dda106a5580890a9e0423da591109be087d83cbfc54e88ced759e0. [Service readback verified](compatibility/ADHAN_CITIES_01.md). Next confirm TV visibility. No Git commit or push.

## 2026-12-07 - Light Mihrab
Requested a matching light theme and reusable palette. Updated tools/prayer-preview.html and added [Mihrab colour reference](../design/MIHRAB_PALETTE.md) linked from README. Updated spec and decisions. Both languages rendered locally with sample times. Minimum checked solid text contrast was 5.31 to 1 in light mode and 6.35 to 1 in dark mode. All 61 tests passed. Rebuilt installer 1b8c64b5b381f9bf2ee9dcc00f9f2c510bdbc58796b2d19f7fa59e9d8b9247a6 and [verified deployment](compatibility/ADHAN_CITIES_01.md). Next check actual light mode on TV. No Git commit or push.

## 2026-12-07 - Next reminder glow
Investigated the reported dark circular tint. Updated tools/prayer-preview.html and [palette notes](../design/MIHRAB_PALETTE.md) to fade directly between opaque colours. Transparent blending is a suspected cause. Chrome sample pixels showed a smooth warm transition. All 61 tests and build passed. [PS5 update verified](compatibility/ADHAN_CITIES_01.md). Next check the actual TV rendering. No commit or push.

## 2026-12-07 - Experimental branch checkpoint

The user confirmed the light dashboard fix and requested a commit and push of all pending work to the private experimental branch. Recorded TV evidence, refreshed README and status, and removed a machine-specific workspace path from the current specification. Reviewed the staged source, documentation, notices and public city data. All 61 tests passed. Verified private GitHub visibility and that local console configuration and compiled files are ignored. The privacy check covers the current tree, not prior commits. Next verify a fresh installation separately from the working console update.
