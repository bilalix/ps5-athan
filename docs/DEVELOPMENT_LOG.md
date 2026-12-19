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
