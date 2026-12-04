# PS5 Athan — Project Reference and Development Handoff

Document date: 4 December 2026  
Status: planning reference; application not implemented or tested  
Proposed project name: `ps5-athan`  
Proposed output: `athan.elf`

## 1. Purpose and evidence labels

Build a lightweight native PS5 background service that calculates prayer times offline, delivers Athan reminders, and exposes a small web configuration interface on the local network. Design its event model so future adhkar (أذكار) can use the same scheduler and delivery channels.

This document consolidates the linked **Build Athan App** conversation and limited upstream repository checks. It is a design proposal, not proof that the complete application works on firmware 13.60.

Evidence labels used throughout:

- **USER-CONFIRMED:** explicitly stated by the user; not independently measured.
- **SOURCE-VERIFIED:** supported by an upstream source reviewed on the document date; does not establish compatibility with the user's console.
- **PROPOSED:** recommended design or acceptance criterion awaiting implementation or design approval.
- **UNVERIFIED:** requires source inspection, a build, or physical-console testing.

No PS5 hardware was contacted, no ELF was compiled or deployed, and no WSL repository was created while preparing this reference. The current deliverable is this Markdown file in the Windows workspace.

## 2. Confirmed context and scope

| Item | Status | Detail |
|---|---|---|
| Console firmware | USER-CONFIRMED | 13.60 |
| Homebrew environment | USER-CONFIRMED | kstuff; exact build and surrounding exploit/loader chain unknown |
| ELF loader | USER-CONFIRMED | elfldr on TCP port 9021 |
| Development environment | USER-CONFIRMED | WSL; intended Ubuntu filesystem path below |
| Application form | USER-CONFIRMED | Lightweight background ELF with web configuration |
| Future extension | USER-CONFIRMED | Adhkar notifications |
| Version control intention | USER-CONFIRMED | User intends to push to GitHub later |
| Language, SDK, Make, JSON | PROPOSED | Earlier assistant recommendations, not user-confirmed implementation choices |
| Offline calculations, audio and persistence | PROPOSED | Features discussed in the earlier design; feasibility remains open |
| City and prayer method | UNVERIFIED | Madrid and its coordinates were examples, not the user's location |

Intended future repository:

```text
/home/bilal/git/ps5-athan
\\wsl.localhost\Ubuntu\home\bilal\git\ps5-athan
```

The present workspace is `C:\Users\bilal\Documents\ChatGPT\MuslimPS5`. It is separate from that intended WSL repository. Creating this reference does not authorize implementation, publishing, or deployment. The earlier discussion proposed agreeing on the design before application implementation; preserve that checkpoint in the next development session.

## 3. Product requirements and release boundaries

### Proposed initial requirements

1. Calculate Fajr, Dhuhr, Asr, Maghrib and Isha without an external prayer-time API. Display sunrise separately; do not treat it as an obligatory prayer alarm.
2. Configure coordinates, named timezone, calculation profile, Asr convention, high-latitude policy, per-prayer offsets and enabled delivery channels.
3. Show today's schedule, next event, service state, effective timezone offset and any degraded capabilities.
4. Deliver native notifications if validated; play an authorized Athan recording if background audio is validated.
5. Persist validated settings and recover safely from a missing or damaged file.
6. Provide test-notification, short test-audio and stop-audio controls; keep test events separate from scheduled prayer events.
7. Stay quiet before initial configuration. Never use sample coordinates as live defaults.
8. Use bounded memory, request sizes, queues and logs. Core operation should not require cloud services, CDNs, telemetry or a phone remaining connected.

### Release boundaries

- A notification-only prototype is a useful feasibility result. It is not completion of the full Athan audio objective.
- If background audio cannot coexist with gameplay, document the evidence and obtain a product decision about a reduced scope or alternative launch model.
- Rest-mode survival, wake-up, cold-boot startup and automatic relaunch are separate capabilities. None is promised for the first release.
- Do not assume Linux service managers, Android-style background services, desktop SDL behavior, or arbitrary filesystem access exist on PS5.
- No graphical home-screen package, exploit development, firmware update, game modification or system-volume control is required by this plan.

## 4. Upstream findings and compatibility gate

Upstream checks establish only these limited facts:

| Source | SOURCE-VERIFIED finding | What it does not prove |
|---|---|---|
| [ps5-payload-dev/sdk](https://github.com/ps5-payload-dev/sdk) | Describes a dynamically linked PS5 payload SDK | That a selected SDK revision and its symbols work on this exact setup |
| [ps5-payload-dev/elfldr](https://github.com/ps5-payload-dev/elfldr) | Describes an ELF loader accepting payloads on port 9021 | That the installed loader matches upstream or sustains this service |
| [ps5-payload-dev/SDL](https://github.com/ps5-payload-dev/SDL) | Contains a PS5 SDL port | Audio mixing with games, background privileges or acceptable resource usage |
| [ps5-payload-dev/shsrv](https://github.com/ps5-payload-dev/shsrv) | Describes a shell server for jailbroken PS5s | That shsrv is installed, required, or an appropriate runtime for this application |

No current repository revision was pinned during documentation preparation. Do not interpret these findings as a firmware support matrix. Review source, upstream changes and licenses again when choosing exact versions.

### Required compatibility experiments

Run the smallest independent probe for each capability before integrating it. Use a known recovery path, low test volume, and record results rather than treating a successful network send as successful execution.

| ID | Experiment | Pass evidence | Failure response |
|---|---|---|---|
| C01 | Build and load minimal ELF | Observable startup and clean exit on target | Check ABI, SDK revision and loader before adding features |
| C02 | Long-running heartbeat | Survives sender disconnect, home screen, game launch and exit | Reconsider process/launch model |
| C03 | Single-instance behavior | Second launch cannot leave two schedulers or audio workers | Implement tested lock/listener ownership mechanism |
| C04 | Notifications | English text works from background context | Mark channel unavailable; investigate supported API |
| C05 | Arabic notifications | Connected Arabic letters, RTL order, punctuation and mixed text readable | Use reviewed English/transliteration fallback; preserve Arabic in web UI |
| C06 | Audio tone, then short sample | Audible at low volume; no loss of game audio or service stability | Try supported audio backend; do not claim mixing support |
| C07 | Output routes | Record HDMI, headset and mute behavior actually tested | Document route-specific limitations |
| C08 | Storage | Create/read/update/rename/reload in chosen app-owned directory | Keep configuration volatile and report persistence unavailable |
| C09 | Network | Phone reaches chosen HTTP port; slow clients do not stop scheduling | Correct bind/network behavior or server design |
| C10 | Clock and timezone | UTC epoch, monotonic timing and timezone conversion behave as required | Supply validated conversion data or block scheduling |
| C11 | Rest/resume | Classify process survival, network recovery and clock discontinuity | Require manual relaunch if necessary |
| C12 | Shutdown/reload | Audio, sockets and workers release cleanly | Fix lifecycle handling before release |

Evidence record template:

```text
Test ID / date:
Console model / firmware:
kstuff version or hash / entry chain:
elfldr version or hash:
SDK commit / compiler version:
Probe commit / ELF SHA-256:
Steps / game and audio route:
Expected / observed:
Duration / repetitions:
Logs or screenshot location:
PASS / FAIL / NOT TESTED:
Limitations and next action:
```

Avoid offsets or undocumented signatures copied from another firmware without validation. Favor supported SDK interfaces and keep platform-specific assumptions visible.

## 5. Proposed architecture

```text
Embedded web assets -> HTTP/API -> validated configuration service
                                         |
UTC clock + timezone -> prayer engine -> event scheduler
                                         |
                                  bounded delivery queue
                                    /             \
                         notification adapter   audio adapter
                                         |
                             logs / health / event ledger

PS5 platform boundary: time, threads, sockets, storage, notifications, audio
Host platform boundary: deterministic fakes and development server
```

Use portable C for the calculation and scheduling core, with a thin PS5 adapter layer. A host build must exercise real core logic without pretending to validate PS5 APIs. Clang/LLVM and Make are candidate tools; adopt the pinned SDK's actual build contract.

### Module responsibilities

| Module | Responsibility |
|---|---|
| `prayer` | Pure date/location/profile to prayer instants calculation; explicit unavailable results |
| `timezone` | Named-zone conversion, DST boundaries and effective offset reporting |
| `scheduler` | Event generation, due detection, duplicate suppression and missed-event policy |
| `delivery` | Independent channel outcomes, bounded dispatch and quiet-hour decisions |
| `config` | Parsing, validation, version migration and atomic replacement |
| `http` | Bounded request parsing, authentication, API routing and embedded assets |
| `audio` | Stream lifecycle, app gain, cancellation, safe device ownership |
| `notify` | Platform notification calls and language capability fallback |
| `platform` | PS5/host time, storage, synchronization, networking and lifecycle adapters |
| `content` | Later: versioned, attributed adhkar catalog and schedule definitions |

Prefer one scheduler owner and immutable configuration snapshots. Audio must never block scheduling or HTTP handling. Start with a bounded worker model supported by the SDK rather than assuming a specific thread library works. Treat audio/notification failures independently.

Startup order: identify build -> acquire single-instance ownership -> load and validate configuration -> probe required capabilities -> validate time -> generate events -> open service -> start scheduling. A port collision alone may be an unrelated service; do not kill processes automatically.

Shutdown order: reject new mutations -> stop scheduling -> cancel/drain delivery -> close audio -> persist required state -> stop workers -> close sockets -> release ownership. Avoid console-wide process termination or reboot as normal application controls.

### Proposed repository layout

```text
ps5-athan/
  PROJECT_SPEC.md
  README.md
  AGENTS.md
  Makefile
  src/core/{prayer,scheduler,config,delivery}.c
  src/platform/ps5/
  src/platform/host/
  src/http/
  include/
  web/{index.html,app.js,style.css}
  assets/audio/
  config/example.json
  tests/{unit,integration,fixtures}/
  tools/
  docs/{compatibility,decisions,deployment}/
  third_party/
  LICENSE
  THIRD_PARTY_NOTICES.md
```

Keep generated binaries, toolchains, tokens, private coordinates, local configuration and test-console addresses out of version control.

## 6. Prayer calculations and time correctness

Select a maintained, license-compatible calculation implementation or implement a clearly documented algorithm with independent reference fixtures. Do not select a library merely because it compiles on a desktop.

Represent event instants in UTC using an explicitly sized epoch type with verified conversion limits. Use named IANA timezones for civil time and DST. PS5 access to timezone data is UNVERIFIED: choose between validated platform support and a bundled, versioned subset of timezone data. A fixed UTC offset is only an explicitly limited fallback; never silently equate it with a named zone.

Calculation profiles must define their parameters, not just a label: Fajr/Isha angles or intervals, convention-specific rules, Asr shadow factor, rounding policy, high-latitude adjustments and any date-dependent rules. MWL, Umm al-Qura and Morocco are candidate profiles from the discussion, not implemented or validated methods. Verify each against its actual published parameters before exposing it.

For every computation retain: local date, coordinates, timezone data version, method/version, Asr rule, high-latitude rule, offsets and resulting UTC instants. Distinguish algorithm output from user adjustments. Never fabricate a normal time for a polar condition where the configured calculation fails; return an explicit unavailable/degraded result.

Reference validation should compare the same date, location, convention and rounding rules against an independent implementation and an appropriate local timetable. Record expected differences; a local timetable can include local adjustments. A proposed baseline tolerance is one minute for equivalent parameters after rounding, with tighter internal numeric checks. This is a test target, not a religious guarantee.

### Scheduler policy

- Use wall-clock UTC to decide which prayer is due; use monotonic waits for sleep intervals, not prayer-date conversion.
- Rebuild the schedule at startup, local-day rollover, configuration change and detected clock/timezone discontinuity. Include the following day to handle midnight transitions.
- Stable event identity: event type + prayer/local schedule date + rule ID. Keep configuration revision as metadata; do not replay a delivered prayer simply because settings changed.
- Proposed late grace window: 120 seconds. On first startup, do not replay earlier prayers; on a brief scheduling delay, deliver only if within the chosen grace policy. Expose and document the final policy.
- After a long resume gap or forward clock jump, mark expired events missed. Do not play a backlog of Athans. A backward clock jump must not replay completed events.
- Persist a bounded delivery ledger where storage permits. Write a claim before dispatch to favor avoiding duplicates after a crash; document that this can lose a reminder if a crash occurs between claim and delivery. Exactly-once external delivery cannot be guaranteed across crashes.
- Track per-channel outcome so a failed audio attempt does not resend a successful notification. Restrict retries to bounded policies and never start overlapping Athans.
- Mark missing/untrustworthy time as a visible scheduling fault. Do not infer the PS5 timezone from the developer computer or browser automatically.

## 7. Configuration and persistent storage

The example below is a proposed shape, not an implemented schema. Null location/timezone deliberately keep scheduling inactive until configured.

```json
{
  "schema_version": 1,
  "configured": false,
  "location": { "label": "", "latitude": null, "longitude": null },
  "timezone": null,
  "calculation": {
    "profile": "MWL",
    "asr": "standard",
    "high_latitude": "unconfigured",
    "offset_minutes": { "fajr": 0, "dhuhr": 0, "asr": 0, "maghrib": 0, "isha": 0 }
  },
  "prayers": { "fajr": true, "dhuhr": true, "asr": true, "maghrib": true, "isha": true },
  "audio": { "enabled": false, "gain_percent": 20, "asset_id": "default" },
  "notifications": { "enabled": false, "language": "en" },
  "scheduler": { "late_grace_seconds": 120 },
  "web": { "port": 8080 },
  "adhkar": { "enabled": false, "rules": [] }
}
```

Validate finite latitude [-90, 90], longitude [-180, 180], supported timezone and profile IDs, integer gain [0, 100], booleans, bounded labels and offsets, port range/conflicts, and complete initial settings. Proposed offset limit: +/-120 minutes, with visible confirmation for substantial adjustments. Validate the entire candidate before changing live state.

Resolve the PS5 app-owned storage path through C08; no concrete writable console directory is assumed. Save to a temporary file in the same directory, flush using supported primitives, then atomically replace if validated. Keep a last-known-good copy; never overwrite it with an invalid candidate. If durability/rename semantics are unavailable, document the weaker guarantee. Use schema migrations and reject unknown future versions safely.

Keep pairing credentials out of configuration exports and status responses. On failure to save, report whether the active configuration is temporary; avoid a UI that claims persistence succeeded when it did not.

## 8. Web interface and API

Proposed address: `http://<PS5-IP>:8080`; 8080 is an application default to validate, while 9021 remains the existing loader port. Embed HTML/CSS/JavaScript and fonts needed for offline use. A responsive phone layout should support Arabic text with appropriate direction and shaping in the browser.

Screens: initial setup; dashboard; location/timezone and calculation settings; delivery/audio controls; diagnostics; later adhkar rules. Show unavailable capabilities explicitly. Show both timezone name and current offset; use a date on next-day prayers. A failed module should not make the entire dashboard appear healthy.

| Proposed endpoint | Behavior |
|---|---|
| `GET /api/v1/status` | Version, uptime, configuration revision, capability and clock health |
| `GET /api/v1/schedule` | Local/UTC prayer instants and next event; no secret values |
| `GET /api/v1/config` | Authenticated editable configuration with credentials redacted |
| `PUT /api/v1/config` | Validate complete update, check revision, persist and apply |
| `POST /api/v1/test/notification` | Rate-limited explicit test |
| `POST /api/v1/test/audio` | Short bounded test with app gain |
| `POST /api/v1/audio/stop` | Cancel service-owned playback |

Use appropriate validation, authorization, conflict and busy responses. Do not implement shell commands, arbitrary file paths, payload uploads or remote executable loading through this API.

Local-network access still needs protection. Establish an initial pairing secret through a validated console/local channel; the exact bootstrap method is an open design item. Require authentication for sensitive reads and mutations, validate Origin/Host against the configured service, reject cross-origin mutations, avoid permissive CORS, and use bounded timeouts and rate limits. Ordinary HTTP does not encrypt credentials; document its trusted-LAN limitation or add a separately validated secure transport. Do not expose the port through a router or enable UPnP. Avoid logging tokens or full request bodies.

## 9. Audio and native notifications

Investigate the SDK's supported native audio route first; compare SDL only after understanding its process requirements and footprint. Neither approach is selected yet. Isolate backend selection behind the same small interface.

Begin with a short, low-gain test tone, then a short licensed PCM asset. Streaming a known PCM format is a candidate first implementation to avoid decoder complexity; sample format and buffer sizes must match the validated backend. Do not load an entire long uncompressed recording into memory by default.

App gain must affect only this service's samples. Do not adjust global game/system volume. Audio cancellation should release resources predictably, with silence on backend failure. Missing assets must leave scheduling and notifications operational. User-selectable assets should initially use trusted bundled IDs; file upload can be a later separately designed feature.

For notifications test English, Arabic, diacritics, mixed Latin/Arabic text, long text and truncation. Enforce UTF-8 boundaries and backend length limits. Notification rendering may differ from the web browser; a working Arabic webpage does not validate native Arabic notifications.

## 10. WSL setup and reproducible builds

These are future-session instructions, not commands already executed. Verify the Ubuntu distribution name and existing contents before creating or moving anything. The user must approve the design before application implementation begins.

Once authorized, a minimal repository setup in Ubuntu is:

```bash
mkdir -p /home/bilal/git/ps5-athan
cd /home/bilal/git/ps5-athan
git init
```

Copy this document into the directory; do not assume Windows changes are already present in WSL. Keep SDK source/build directories separate from application source.

Before installation:

1. Record Ubuntu release, CPU architecture, WSL version and available disk space.
2. Read the selected SDK revision's README, build files and sample project. Determine its actual required compiler, linker, host utilities and install prefix.
3. Pin an SDK commit/release and verify provenance/checksums when supplied. Record transitive dependency revisions and license obligations.
4. Build an unmodified minimal SDK sample; inspect its architecture, ELF type and imports. Then run C01.
5. Build a host executable for the portable core with compiler warnings and available address/undefined-behavior sanitizers.

Do not install an arbitrary generic cross compiler or copy a desktop compiler command and assume its output is PS5-compatible. Concrete SDK install/build commands belong in `docs/deployment/toolchain.md` after the pinned revision has been inspected.

Proposed application build interface, to implement later:

```text
make host       # portable development target
make test       # deterministic host tests
make ps5        # pinned SDK target -> build/ps5/athan.elf
make package    # ELF, checksums, notices and matching documentation
```

These targets do not exist yet. CI should test host logic and perform the cross-build when dependencies permit; it cannot establish physical-console compatibility. Record compiler version, SDK commit, source commit, dependency lock data and build command with every tested ELF.

## 11. Development milestones and exit criteria

| Milestone | Work | Exit criterion |
|---|---|---|
| M0 — design and feasibility | Confirm scope; identify installed versions; inspect pinned upstream sources; run isolated C01–C12 probes as applicable | Evidence-backed capability matrix; audio/process decision recorded; design approved before full implementation |
| M1 — repository and toolchain | Repository, conventions, host harness, pinned SDK and minimal ELF | Repeatable clean build; source and artifact identity recorded |
| M2 — service lifecycle | Ownership, timers, bounded logs, clean stop and capability reporting | Long-running probe survives tested game transitions; repeat launches controlled |
| M3 — delivery | Native notifications, Arabic experiment, cancellable audio | Independent tests pass in supported background context, or limitations trigger scope decision |
| M4 — prayer/time core | Calculation profiles, timezone conversion, offsets and fixtures | Agreed reference comparisons pass, including DST and high-latitude cases |
| M5 — scheduler | Event IDs, late policy, ledger and clock-jump recovery | No unintended duplicate/backlog delivery in deterministic scenarios |
| M6 — configuration and web | Validated persistence, authentication, embedded UI and API | Phone setup works offline; invalid/unauthorized input cannot alter live settings |
| M7 — console integration | Full-day schedule simulation, real-time checks, resource measurements, rest/resume classification | Release acceptance matrix completed for this exact stack |
| M8 — documentation and release candidate | Recovery instructions, licenses, checksums and known issues | User reviews concrete release contents; publishing remains a separate authorized action |
| M9 — future adhkar | Reviewed content catalog and reusable rules | Reminder rules pass quiet-hour, duplication, localization and attribution checks |

No calendar estimates are committed. Replan after M0; background audio and process lifetime are the largest feasibility dependencies.

## 12. Testing strategy and release acceptance

### Host correctness tests

- Calculation fixtures: multiple latitudes/hemispheres, equatorial and high-latitude dates, leap day, year rollover, extreme timezone offsets, all offered calculation profiles and Asr rules.
- Time conversion: DST forward/backward days, ambiguous/repeated local times, UTC/local-date boundaries and timezone data updates.
- Scheduler: delayed tick, first startup just after prayer, forward/backward clock changes, restart inside grace period, configuration edits after delivery, queue contention and cancellation.
- Configuration: malformed/truncated JSON, non-finite/out-of-range values, unsupported schema, corrupt primary/backup files and failed writes.
- HTTP: unauthorized and cross-origin requests, oversized headers/body, slow clients, conflicting revisions and escaped user-controlled labels.

Use an injected clock and fake delivery adapters for deterministic tests; never wait real days to test rollover. Compare calculations to independent fixtures rather than regenerating expected values with the same implementation under test.

### Console integration and reliability tests

Exercise each supported route during gameplay, game launch/exit, network loss/recovery, unavailable storage, missing audio, duplicate launch and service restart. Classify rest/resume and reboot explicitly. Run a proposed 24-hour soak with bounded logs and repeat key transitions. Do not describe untested games or firmware as compatible.

Measure idle CPU, memory at startup/steady state/after repeated delivery, peak audio memory, event lateness and HTTP responsiveness. Proposed scheduling target: dispatch within two seconds of due time under ordinary tested conditions. Establish CPU/memory budgets from the minimal probe, then freeze numeric release limits before claiming the service is lightweight. There is no measured performance baseline yet.

Release checklist:

- [ ] Exact tested firmware, kstuff, loader and SDK versions documented.
- [ ] All enabled capabilities have physical-console evidence.
- [ ] Invalid initial location/timezone cannot produce live alarms.
- [ ] No unintended duplicate Athan after restart, DST change or clock correction in tested policies.
- [ ] Audio stops reliably; game audio behavior documented.
- [ ] Persistence failure is visible and recovery is tested.
- [ ] Authentication and bounded-request behavior tested.
- [ ] Resource budgets and soak criteria met.
- [ ] Arabic support or fallback described accurately.
- [ ] Audio/content licenses and third-party notices complete.
- [ ] ELF hash matches the artifact tested on hardware.
- [ ] Known limitations, manual start/stop and rollback steps included.

## 13. Deployment, operation and rollback

Deployment is a future task. The current planning request does not send anything to the console.

1. Identify the PS5's current LAN address and confirm its installed elfldr version and port. Distinguish loader availability from application availability.
2. Build the pinned source revision and compute the ELF SHA-256. Keep a known-good binary and matching config backup.
3. Stop the previous instance through a validated mechanism; do not blindly resend a long-running service.
4. Use the sender/protocol documented for that loader revision to deliver the ELF to port 9021. The loader's existence does not justify inventing a universal `nc` command or assuming every sender closes the stream correctly.
5. Verify an application startup indication, build ID and health response. TCP transfer success alone is insufficient.
6. Open the configured web port, pair through the validated bootstrap flow, enter actual settings, inspect the schedule and explicitly test each delivery channel.
7. Confirm persistence after a controlled service restart. Record the deployment evidence.

Operational dashboard should show last successful calculation, next event, last channel outcomes and restart reason where available. Rate-limit repeated faults; do not issue a notification for every scheduler tick.

Rollback: stop the service, restore the compatible last-known-good configuration if a schema changed, and load the previously tested ELF through the same validated loader procedure. If no stop mechanism works, use the console's normal recovery flow validated during testing; do not assume a process-kill API or automatic loader restart exists.

Autostart is a later integration with the user's actual post-jailbreak environment. Document ordering, duplicate prevention, failure recovery and how to disable it. Never promise operation while powered off, wake-from-rest, survival across reboot, or startup before the loader is available.

## 14. Future adhkar and other reminders

Use a general event envelope with `id`, `kind`, `due_at_utc`, `expires_at_utc`, `rule_id`, content reference, priority and requested channels. Keep prayer-specific calculations outside the generic dispatcher.

Candidate rule types: a configurable offset after a delivered/scheduled prayer; a bounded morning/evening window; fixed local time; day-of-week reminder; elapsed interval while the service is active. Define whether interval rules count real elapsed time or active runtime. Quiet hours and per-category limits should suppress adhkar without silently suppressing prayer reminders.

Potential later features: morning/evening adhkar, post-prayer reminders, Friday reminders, optional fasting/Ramadan notices and custom schedules. They are backlog ideas, not promised release scope. Do not hardcode a universal interpretation of morning/evening windows or infer a religious calendar solely from the machine date. Ramadan features need an explicit calendar/authority and correction policy.

Content records should include stable ID, Arabic text, optional transliteration/translation, source citation, attribution/license, editorial review status and content version. Do not invent hadith references or authenticity grades. Review content separately from software correctness. Allow language fallback and length-aware native notifications; the web UI can display longer reviewed text.

## 15. Decisions, risks and information still needed

| Open item | Why it matters | Next resolution |
|---|---|---|
| Exact kstuff/loader builds and exploit chain | Firmware number alone is insufficient | Record versions/hashes before probes |
| Background process/audio support | Core feasibility and architecture | C01, C02, C06 and C07 |
| Writable storage path and semantics | Settings and duplicate ledger | C08 |
| Named-timezone implementation | Offline DST correctness | Inspect SDK/platform; validate bundled-data option |
| User location and preferred convention | Correct live schedules | Ask during configuration, not infer from sample city |
| Calculation implementation and license | Accuracy, maintainability and distribution | Compare candidates and independent fixtures |
| Pairing bootstrap and HTTP transport | Protect network settings and test controls | Design before exposing mutable API |
| Audio recording and distribution rights | Release packaging | User-supplied licensed asset or documented permissive source |
| Arabic native rendering | Adhkar delivery quality | C05 |
| Autostart and rest-mode behavior | Accurate operational expectations | C11 and later loader-specific integration |
| License and release destination | Future public distribution | Review dependency obligations and user preference |

Maintain decision records with context, chosen option, rejected alternatives, evidence and consequences. Do not convert an assumption into a fact merely because it appears repeatedly in documentation.

## 16. Codex handoff

Place this file at the intended repository root when development begins. Add an actual `AGENTS.md` only as part of the authorized repository setup. Suggested conventions:

- Keep hardware-specific code behind adapters; make portable logic testable on the host.
- Read existing repository instructions and inspect the working tree before changing files.
- Maintain evidence labels and the exact-stack compatibility matrix.
- Do not invent SDK functions, ABI structures, offsets, build flags or console paths. Inspect the pinned source and samples.
- Implement a milestone at a time; update documentation when observed behavior changes.
- Use bounded resources and explicit errors; do not claim console tests from a host-only test run.
- Keep secrets, recordings without redistribution rights and personal settings out of Git.
- Do not push, publish a release or deploy to the console without authorization for that action.
- Preserve the design approval checkpoint before full application implementation. Documentation preparation alone does not approve the application design.

Copyable starting prompt for the next local session:

```text
Read PROJECT_SPEC.md and any existing AGENTS.md before changing files.
We are planning ps5-athan: a lightweight background ELF with a local web UI.
User-reported setup: PS5 13.60, kstuff, elfldr on port 9021, Ubuntu on WSL.
Intended repository: /home/bilal/git/ps5-athan. Future feature: adhkar notifications.

First inspect the local environment and repository without overwriting existing work.
Separate user reports, upstream evidence, proposals and physical-console results.
Review current upstream SDK/loader sources and propose exact versions to pin.
Prepare the M0 compatibility probes and a concrete architecture for review.
Do not begin full application implementation until the design is approved.
Do not claim background audio, Arabic rendering, rest-mode survival or 13.60
compatibility without evidence from the exact console stack.
Do not deploy, push or publish unless separately authorized.
Report findings, remaining gates and the next concrete decision.
```

### First-session completion checklist

- [ ] Confirm intended WSL folder and inspect existing contents.
- [ ] Read local project instructions and preserve unrelated work.
- [ ] Inventory exact console/toolchain versions without assuming compatibility.
- [ ] Choose candidate pinned SDK and define minimal feasibility probes.
- [ ] Record design decisions and evidence gaps.
- [ ] Present the proposed design for approval before full implementation.

## 17. Sources and provenance

- Original conversation: [Build Athan App](chatgpt-conversation://6b131617-7990-83ea-97c0-ec2894c6a664), read in full through the connected conversation tool for this reference. User messages establish reported setup; earlier assistant recommendations remain proposals.
- [PS5 payload SDK](https://github.com/ps5-payload-dev/sdk), reviewed 4 December 2026 for repository purpose. Exact revision and build instructions require follow-up inspection.
- [elfldr](https://github.com/ps5-payload-dev/elfldr), reviewed 4 December 2026 for loader purpose and advertised port.
- [PS5 SDL port](https://github.com/ps5-payload-dev/SDL), reviewed 4 December 2026 for existence of the port; background audio capability not established.
- [shsrv](https://github.com/ps5-payload-dev/shsrv), reviewed 4 December 2026 for repository purpose; not selected as an application dependency.

All detailed architecture, schema, API, milestones, policies and numeric acceptance targets in this reference are PROPOSED unless explicitly labeled otherwise. No hardware-verified compatibility result exists yet.
