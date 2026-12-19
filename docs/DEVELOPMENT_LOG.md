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
