# Development log

Earlier sessions, including the original feasibility work and PS5 evidence, are in the [archived log](history/DEVELOPMENT_LOG.md).

## 2026-12-07 — Prepare a clean application branch

Created cody/prepare-main at 291fe94. Preserved the experimental source and tests on exp/initial-assessement. The original 61 tests passed before restructuring. Separated application code, web sources, data and assets. Replaced experimental build targets and removed the audio staging dependency. Added a development guide, version, changelog, current requirements, hardware evidence index and host CI.

The 14 preview tests remain. Replaced 47 probe-specific tests on this branch with five native integration tests and a browser fixture. Host tests use a notification stub, temporary records and loopback only. The first fixture preparation command failed while editing a path. Corrected it to copy the catalog into temporary test storage before running tests.

A fresh setup and the workspace build produced the same Adhan.elf checksum (6731c5e6bfbee209ff71501b43d8b1850907a1fb0ff19ce31ed5f1e13658a8d0). All 19 host tests passed. Chrome passed the dashboard fixture. The bundled page matched the previous page ignoring blank lines. A host build of the installer using the packaged data wrote all six files byte-for-byte and accepted a repeat installation without changes. Fixed a stale historical link and trailing blank line found during review.

No console installation or remote CI run was performed for this repository cleanup. Next verify the package on a separate test destination using the [hardware checklist](compatibility.md). Keep the working installation intact.

## 2026-12-19 — Test the cleaned build on PS5

Backed up the working title executables and records, updated the two executables and verified all six files. No saved records changed during deployment. Updated STATUS.md and the [upgrade evidence](compatibility/cleanup.md). The initial check before launch found no listener. After launch the served page matched, status and config loaded, and the user confirmed the dashboard and audible test popup. The raw mixed-case search missed results until normalized as the UI does. Next check a scheduled reminder during gameplay. Fresh installation remains separate.

2026-12-19. Completed the requested gameplay check on the cleaned build. Measured a 163-second console lead and used console time for a temporary automatic Dhuhr. Confirmed the scheduler claim and send, and the player reported exactly one popup and blip. Stopped Adhan and verified byte-for-byte restoration of settings and history. Updated STATUS.md and compatibility/cleanup.md. Fresh installation remains unverified.

2026-12-19. Prepared cody/prepare-main for the requested private push and replacement draft PR. Confirmed the private repository and reran all 19 host tests successfully. Keep the experimental branch and original draft available. Review CI and fresh installation evidence before merging.

## 2026-12-19 — Fresh PS5 installation

Tested the cleanup installer without replacing Adhan. Built an isolated variant from d9cb869 with a separate title, storage paths and port. Updated the installation guide, status, compatibility index and [test record](compatibility/fresh-install.md). The initial connection before launch was refused. Installation, first setup, dashboard, manual notification and one timed gameplay notification passed. The original six files and both records matched after testing. The test service is stopped. The test title remains installed. A fresh installation with the production ID was intentionally excluded. Next review the evidence for PR #2.

## 2026-12-19 — Retire the test title and review PR #2

Removed only Adhan Fresh Test and its two saved records. The first delete and unmount attempts reported a busy device. After the game closed, the second delete removed six files. A separate uninstall cleared the registration. Verified the test folders were absent and the original title, files and both records were intact. Updated STATUS.md, installation.md, compatibility.md and the [test evidence](compatibility/fresh-install.md).

Reviewed the application diff, installer collision handling, scheduler records, documentation and CI scope. All 19 host tests passed again. The fresh test used an isolated identity. Network access still assumes a trusted LAN and distribution licensing remains a public release task. Next check CI on the documentation commit and wait for explicit merge approval.

## 2026-12-19 — Arabic quick start and theme icons

Added Arabic setup and usage instructions to README.md. Updated PROJECT_SPEC.md, web/index.html, web/css/styles.css and web/js/locale.js to show a sun for switching to light mode and a crescent for switching to dark mode. Retained translated accessible labels. Extended tests/dashboard.js. All 19 host tests, the Chrome fixture, package checksum and link checks passed. Verified the [service update](compatibility/cleanup.md) and unchanged records. Next reopen Adhan and confirm the icons on TV.

2026-12-19. Prepared the Arabic README and theme switch for the requested push to cody/prepare-main and updated STATUS.md. All 19 host tests passed again. Check CI on PR #2 and keep the draft open pending approval. TV appearance remains unconfirmed.

## 2026-12-19 — Make project status independent of the development branch

Revised [project status](STATUS.md) to describe the alpha milestone, separate host and PS5 evidence and list the next priorities. Removed temporary branch and merge instructions from the status page. Local documentation links passed and the old workflow references are absent. No application code changed. The next console check is to confirm both theme icons on the TV.

## 2026-12-19 — Record future feature proposals

Added the [roadmap](ROADMAP.md) and linked it from both languages in README.md, PROJECT_SPEC.md and STATUS.md. Recorded the five palettes, appearance controls, sidebar layout, optional Dhikr reminders, startup, notification, audio and prayer calculation ideas. Only Mihrab is available today. No dates or new requirements were adopted. Local documentation links passed. Next confirm the existing theme icons on TV. The roadmap adds no runtime changes.

## 2026-12-19 — Prepare 0.9.0-beta

Updated VERSION, the changelog, English and Arabic README sections, project specification, installation guide, status and decision log. Corrected the fresh-install note and retained earlier PS5 evidence under its original version. All 19 host tests passed. The package checksum matched the previous build and the installer manifest recorded the new VERSION hash. Documentation links passed. No new hardware test or public release was performed. Next verify CI and confirm the theme icons on TV.

## 2026-12-19 — Update GitHub Actions checkout

The post-merge run passed with a Node.js 20 deprecation warning. Updated .github/workflows/ci.yml to actions/checkout@v6 and verified its action metadata selects Node.js 24. Read-only permissions and disabled credential persistence are unchanged. All 19 local host tests passed. This workflow-only change requires no console deployment. Verify the main push run, including the browser test, logs and annotations.

## 2026-12-20 — Private release preparation and redistribution review

Created cody/release-preparation locally from dc5284f. Added [redistribution findings](REDISTRIBUTION.md), corrected THIRD_PARTY_NOTICES.md and updated STATUS.md. Verified GitHub visibility was private. The package rebuilt successfully. Both linker-map builds matched the normal binaries, and all six embedded files matched their hashes. Verified the launcher SDK archive digest, runtime shim digest and CLDR licence text. Added the missing gmtime permission notice from the pinned SDK.

The GNU licence page was unavailable during review. Used the SPDX GPLv3 text and local upstream licence files. This is a preliminary engineering review. Source delivery, rights to retained presets, full notice coverage and network review remain open. No licence was adopted, no console update was attempted and nothing was published. Next confirm ownership and the project licence before assembling a private source bundle.

## 2026-12-20 — Adopt GPL-3.0-or-later

Following the owner’s approval, added the full GPLv3 text in LICENSE and an explicit version 3 or later grant in both README languages. Updated CHANGELOG.md, PROJECT_SPEC.md, THIRD_PARTY_NOTICES.md, DECISIONS.md, STATUS.md and REDISTRIBUTION.md to distinguish original software from third-party materials.

Compared LICENSE byte for byte with the system GPLv3 text and both pinned dependency copies. Local documentation links and whitespace checks passed. GitHub visibility was private. These local documentation changes did not alter the installer or authorise distribution. Next trace the seven legacy city presets and check remaining asset rights before preparing the source bundle.

## 2026-12-20 — Trace city presets and release assets

Added [asset provenance](ASSET_PROVENANCE.md) and updated REDISTRIBUTION.md, STATUS.md and THIRD_PARTY_NOTICES.md. Traced seven original IDs through the experimental catalog and archived notes. Their original coordinate provider remains unknown. All seven match reference cities and zones but differ in coordinates. Two also have extended catalog IDs. The other 914 base records were cross-checked against the pinned cities1000 snapshot because the original cities15000 archive was unavailable locally. Reproduced the 49,079 external rows and mosque icon byte for byte. Verified all Arabic country and zone labels against CLDR 48.

Direct web requests for two icon references and the template notice failed. Used the GitHub API and local template checkout instead. The compared pin paths differed, which cannot establish authorship. Confirm the location pin and title identity and plan a documented coordinate migration that preserves saved schedules. Documentation links and whitespace checks passed. No catalog, application or console changes. The repository remained private and nothing was published.

## 2026-12-20 — Replace legacy presets and merge duplicate city entries

Updated both data catalogs, city header generation, native settings and HTTP handling, desktop preview, dashboard search, tests, specification, installation guide, changelog, notices and review documents. Kept saved coordinates for the seven legacy IDs. Moved Cairo and Dubai into the built-in table under their existing numeric IDs. Verified the pinned input and all 921 base records. The [compatibility comparison](ASSET_PROVENANCE.md) matched all 197,100 event slots.

All 22 host tests passed. make browser-test could not start google-chrome in WSL. The same fixture passed in isolated Windows Chrome. make package passed with installer SHA-256 a802822e2420b6fae3c353d3203ea15719115f502e1e8b93a00a6dd03a121a9f. No console update or publication. Next verify the matched service and catalog in an isolated console upgrade when authorised. Asset and source distribution review remains open.

## 2026-12-20 — Redraw the location pin and investigate title identifiers

Replaced the dashboard pin in web/index.html and web/css/styles.css with a tapered shape and an eight-point cutout. Added bilingual layout checks in tests/dashboard.js and recaptured docs/design/dashboard.png from the sample dashboard. Updated the changelog, asset review, redistribution notes and status. Recorded [title history, catalog checks and remaining questions](TITLE_IDENTITY.md). No identity or console changes.

All 22 host tests passed. WSL lacked google-chrome for make browser-test. The same fixture passed in isolated Windows Chrome, including Arabic dark and English light placement and opening the picker. make package passed with SHA-256 0e31e375b4989e95bcbdcdb995396565ef48b9a650e5f142b7919428a4b7a868. Packaged metadata matched the tracked file. No public catalog conflict was found in the two snapshots. Publisher authorisation is unresolved. Next confirm an independent identity with the intended distribution channel before preparing a public build. No publication or external submission.

## 2026-12-20 — Compare homebrew publisher prefixes

Updated [title identity research](TITLE_IDENTITY.md) and STATUS.md. Examined public source metadata without submitting project details. Adjusted the catalog filter for missing icon URLs. Of 228 requests, eight returned 404 and three had mismatched title IDs. The 217 matching records showed five prefixes. The pinned validator accepted temporary copies with each prefix and rejected a malformed control. IV9999 is a proposal only. No authoritative allocation or Media compatibility was established. Next review the proposed prefix and isolated test plan. Tracked metadata, console and repository visibility were unchanged. No publication.

## 2026-12-20 — Test IV9999 in a separate Media installation

Built an isolated dc5284f package to check IV9999 without changing the existing Adhan app. Updated STATUS.md, TITLE_IDENTITY.md, compatibility.md and the [console record](compatibility/iv9999.md). Registration, launch, setup recheck, manual notification and scheduled gameplay reminder passed. Initial configuration readback was empty until the setup recheck. ShadowMount initially refused cleanup as busy. Verified private repository visibility. No production metadata changes or publication. Distribution acceptance and migration remain untested.

After the remaining app or game closed, cleanup succeeded. Confirmed test removal and an unchanged original installation, settings and history. Documentation links and whitespace checks passed. Next confirm channel expectations and test a disposable upgrade.

## 2026-12-20 — Verify publisher migration without touching the installed app

Changed the prefix in assets/param.json and updated the changelog, installation, identity, status, compatibility and decision notes. The [isolated upgrade](compatibility/publisher-upgrade.md) confirmed conflict protection by TV message and readback despite missing loader code confirmation. Reinstallation preserved Cairo and both records. Removed test data and verified the original app and records. GitHub initially failed to connect, then confirmed private visibility. No publication.

All 22 host tests passed. make package, metadata comparison and checksum verification passed. Standard installer SHA-256 f2b8b2434acfefd2cb28c67f9c7498f04fdf63e1e2de5682f96d8fd2832348bf was not deployed. Next review network access and confirm channel expectations before distribution.

## 2026-12-20 — Review network access before release

Reviewed the PS5 listener, launcher, HTTP controls, UI and preview. Recorded findings in [NETWORK_REVIEW.md](NETWORK_REVIEW.md) and updated STATUS.md. All 22 host tests passed, including rejection of an unrelated browser origin on save. Host binding differs from PS5. No live network tests, deployment, runtime changes or publication. Next decide whether the beta can drop LAN access in favor of console-only settings before implementation.

## 2026-12-21 — Keep the existing network behavior

Recorded the owner’s decision in DECISIONS.md, NETWORK_REVIEW.md, PROJECT_SPEC.md and STATUS.md. Updated README.md, CHANGELOG.md and REDISTRIBUTION.md to describe trusted network use. Documentation only. Link and whitespace checks passed. No runtime tests, deployment or publication. Next prepare and verify the matching source and notices bundle.

## 2026-12-21 — Prepare the private 0.9.0-beta archives

Added make release, tools/release source export, licence texts, recipient notices, bilingual instructions, rebuild and ZIP verification. Updated README.md, THIRD_PARTY_NOTICES.md, development.md, STATUS.md and REDISTRIBUTION.md. Kept the console unchanged. Build outputs remain ignored in dist.

A preliminary download check used an incorrect relative path and the first isolated build lacked a build directory. Corrected both. Recompiling all IANA names introduced extra aliases. Selected 497 named zones from 2026f and confirmed the only change against the development header was removal of the machine-specific localtime entry. A premature comparison ran before the ELF was ready and was repeated after completion.

Rebuilt outside the checkout with a fresh home and downloaded build dependencies. The final make release repeated this in a fresh directory, passed all 22 tests and produced a matching ELF and six component hashes. Verified the extracted ZIP, internal and external checksums, source manifest and identical enclosed and standalone source. Screened for local console details, private files and common credential markers. Generic address examples appeared in unmodified upstream SDK headers. No project secrets were identified. Documentation links and tracked diff checks passed.

| File | SHA-256 |
| --- | --- |
| Adhan-0.9.0-beta.zip | e51e6fd779df6fabb93e9b292880abf919bac5345425c648ff986e8374d91411 |
| Adhan-0.9.0-beta-source.tar.gz | 48c517fd3b1fa046998920f2b6bda3dad37de5d6f8e780b3e803c7d6df7634d6 |
| Adhan.elf | 318da187539386fbbb0b6c62114b91922fd94af75eeb2b845ad905d8b7e24319 |

No publication, push or console test. Next review the distribution channel and remaining licence questions before any external release. Verify the final build on hardware separately.

## 2026-12-21 — Review release rights and publisher identification

Added RELEASE_REVIEW.md and linked STATUS.md, TITLE_IDENTITY.md and REDISTRIBUTION.md. Verified private visibility, archive checksums, application inputs and 3,864 vendor entries. Rechecked both public lists locally with no collision. Some upstream web previews were unavailable. Retrieved the pinned catalog and community guidance directly and checked the UK platform agreement. The current ZIP differs from the catalog format. Allocation, platform authorisation and notice applicability remain unresolved. Next clarify the platform terms and intended distribution route. No changes to the archives, console or repository visibility. No submission or publication.

## 2026-12-21 — Bilingual About & Licences and recipient notices

Updated web/index.html, styles, navigation, Arabic labels, bundle version injection and dashboard tests. Added a dated modification statement and acknowledgements to THIRD_PARTY_NOTICES.md and a release header collector. Updated the release scripts, recipient README, project README, CHANGELOG, specification, status, redistribution and review notes. The footer opens a summary offline. Back restores the previous screen. Full terms remain in the download.

All 22 host tests passed. WSL lacked google-chrome. The browser target passed at widths 1280 and 420 via a temporary adapter using Windows Chrome with an isolated profile. Covered both languages, warranty text, focus, Back and preservation of the editing screen. Initial source rebuild omitted untracked About files. The added preflight then exposed VERSION being copied too late. Fixed both by staging the version and page inputs before comparing the bundled HTML.

Final make release passed with all 22 tests in the isolated rebuild. Verified byte-identical installer, six component hashes, internal and external checksums, source manifest and matching notices and licences. Replaced the earlier local beta archives. No console deployment, publication or GitHub writes. Next check both languages and controller navigation on a separate PS5 installation. Platform and channel review remains open.

Updated SHA-256 values

```text
5f6613728d2b12237f963845a64799ec777489d98aa11b26cfc9da9e0920cf94  Adhan-0.9.0-beta-source.tar.gz
eb5da133274960597a6b62bb49559b754a0a12a928e340edeb5f03e71c7589c7  Adhan-0.9.0-beta.zip
36e8dbad98c9081085ddd957b7016eb5b36ee4597abeba0ec9ffe0c8c61124aa  Adhan.elf
```

## 2026-12-21 — Test bilingual About on PS5

Recorded the [isolated beta test](compatibility/about-beta.md) in compatibility.md and STATUS.md. Verified release hashes, built from extracted source and confirmed identical dashboard HTML. Both languages, Circle, draft preservation and theme icons passed. Early folder listing returned HTTP 500 and initial setup readback was empty. After reopening, saved Cairo and next prayer were confirmed. Original history comparison detected a one-day advance for all five prayers with the original service running. Preserved the newer history. Removed only the test copy and verified the original app files and settings unchanged. No standard installer deployment or publication. The user later confirmed they had not pressed Save at the first check. Updated the compatibility record and removed the suspected issue from STATUS.md. Documentation links and whitespace checks passed. Next review the distribution requirements.

## 2026-12-21 — Correct the reported WebKit Autoloader version

Updated compatibility.md and STATUS.md to record the user’s correction to 0.9.0. Kept historical reports separate. Documentation links and whitespace checks passed. No hardware retest or publication. Use 0.9.0 in the release draft. Distribution channel remains undecided.

## 2026-12-21 — Review public visibility exposure

Recorded the [private review](VISIBILITY_REVIEW.md) and updated STATUS.md. Verified private visibility and scanned the available Git history, documentation, working files, eight Actions runs and pull request text. No exposed credentials identified. Historical paths and earlier city data remain reachable. No artifacts were listed. Documentation link and whitespace checks passed. No application changes, remote writes or publication. Next review the archived material and release-preparation diff before deciding on visibility.

## 2026-12-21 — Prepare the private beta review branch

Prepared the release-preparation changes for a draft PR targeting main. Updated STATUS.md with the review checkpoint. All 22 host tests passed. The first Windows Chrome adapter run returned no result. The direct fixture and a repeat of make browser-test passed. Both local release archive checksums passed. Keep the experimental branch intact. Wait for the owner’s Actions confirmation before merging or releasing. Use WebKit Autoloader 0.9.0 in the eventual release notes.

## 2026-12-21 — Publish the first public beta

After owner approval, made bilalix/ps5-athan public and published the existing draft as [v0.9.0-beta](https://github.com/bilalix/ps5-athan/releases/tag/v0.9.0-beta). Updated STATUS.md locally. The installed CLI lacked the visibility confirmation flag and draft lookup by tag failed after the visibility change. Used the GitHub API and verified release ID to complete publication. Verified the tag points to merged commit 645f580, anonymous release access, all three public files against the draft downloads and both archive checksums. No catalog submission or platform approval. Next monitor beta feedback.

## 2026-12-21 — Remove the previous installation for manual testing

The user reported that the Media tile returned after deletion. ShadowMount still had the complete older Adhan title. Verified all six hashes and the exact title path, privately backed up app and records, stopped the service and removed only PPSA97943 and its registration. Two checks showed the source folder absent, registration absent, listener closed and both saved records byte-identical. No reboot test or Autoload changes. The published installer exits after checking or installing files. The launcher starts the service. Next the owner will install manually.

## 2026-12-22 — Silent install and service startup for 0.9.1

The owner requested error-only startup feedback and service startup from the single installer on main. Initial switch was blocked by local documentation edits. Fast-forwarded the local main reference to the already merged remote revision and preserved the edits. Updated installer and service entry points, build scripts, host fixtures, release metadata, dashboard version checks and English and Arabic guidance. The installer verifies the six title files then runs the service directly. A matching existing service is recognized via loopback. Older or conflicting title files remain protected. No changes to the console or manager settings.

All 24 host tests passed. Browser checks passed with the Windows Chrome adapter. A disposable host check with a synthetic due reminder confirmed the notification stub was called, repeat launch reused the service and restart skipped the claimed reminder. make package succeeded. The first release rebuild rejected an HTML response from the zlib source endpoint. Switched to the upstream GitHub release with the identical pinned digest. make release then reproduced the installer and both archive checksums passed. Documentation links and whitespace checks passed. No push or publication.

Next verify the larger resident ELF and manager sequencing with a separate PS5 installation. Check the first run, repeated launch, saved schedule during gameplay and normal Media access. The published beta is unchanged.

## 2026-12-22 — Prepare for owner-run Autoload test

Removed the published beta at the owner's request after a private backup. Recorded checks in compatibility/cleanup.md and STATUS.md. Verified all six installed files before removal, then confirmed the registration and files were gone and both data records were unchanged twice. Local 0.9.1 ELF and archive checksums passed. No Autoload edits or new installation. Next, the owner will test startup before opening Adhan in Media.

## 2026-12-22 — Public 0.9.1 release preparation

Owner requested a main push and release. Updated README, changelog and status for 0.9.1. All 24 tests and link checks passed. A standalone make package differed from the archived ELF. Repeating with tools/release/zones.sh as used by the release target produced an exact match. Regenerated source and both archive checksums matched the prior clean rebuild. PS5 Autoload remains unverified. Next check GitHub CI and release assets, then collect owner feedback on startup.
