# Current decisions

## 2026-12-07 — Application cleanup

Keep the experimental branch at 291fe94 as the reference for historical probes and their tests. Isolate the installer, launcher, service, calculation and PS5 adapters. Keep the console workflow and wire format stable. Bundle web sources locally so the console serves one page. Build without deployment and verify the installer hash.

Keep stable location IDs and separate the large catalog from the transferred service. Preserve the browser overlay, bilingual Mihrab dashboard and immediate bell saves. Retain manual startup and native notification sounds. Distribution and optional autostart remain separate decisions.

See the [decision history](history/DECISIONS.md) for supporting evidence, rejected approaches and alternatives.

## 2026-12-19 — Use 0.9.0-beta for the first planned release

The core prayer reminders have passed [console checks](compatibility.md) on one setup. The beta label reflects the need for broader compatibility and long-running tests. Use VERSION for the project version and retain the separate PS5 title metadata. Keep earlier test records under their original identifiers.

## 2026-12-20 — Adopt GPL-3.0-or-later

The project owner chose [GPL-3.0-or-later](https://spdx.org/licenses/GPL-3.0-or-later.html) for Adhan’s original software, including the native application, web UI and project scripts. This matches the existing native source identifiers and the GPL terms of the linked startup and launcher code. The [README](../README.md#licence) gives recipients the choice of version 3 or later. [LICENSE](../LICENSE) contains the unmodified GPLv3 text.

Keep third-party code and data under their respective terms. Include the licence, notices and matching source in release preparation. The [remaining checks](REDISTRIBUTION.md) still apply. The repository stays private until the owner authorises publication.

## 2026-12-20 — Preserve previous locations on catalog updates

Use GeoNames IDs for the seven [replacement presets](ASSET_PROVENANCE.md). The settings record already stores the coordinates used to calculate reminders. Keep those values for saved word IDs instead of embedding an unsourced compatibility table. On edits the service takes existing coordinates from the active record. A new selection uses verified catalog coordinates. Keep the two existing numeric Cairo and Dubai IDs as the only searchable entries for those cities. This preserves current schedules while allowing an explicit location change without a reset.

## 2026-12-20 — Use IV9999 for the private beta candidate

Keep PPSA97943, concept, suffix and data paths stable. The [prefix review](TITLE_IDENTITY.md) and [PS5 reinstall](compatibility/publisher-upgrade.md) support testing this homebrew convention without carrying forward the template publisher. Keep the conflict guard. Confirm distribution acceptance before publishing. No assignment is implied.

## 2026-12-21 — Retain trusted local network access for the beta

The owner chose to keep the dashboard accessible from the console, computers and phones without extra setup. The [network review](NETWORK_REVIEW.md) records the accepted privacy and control risks. Keep the warning in both README languages. Console-only access and authentication are outside this beta.

## 2026-12-22 — Start the service from Adhan.elf

The owner reported that the success message appeared before ShadowMount registered the tile. Leave installation progress to ShadowMount. On a fresh or byte-identical installation, enter the same service loop used by the standalone service, without launching a browser or requiring a second loader transfer. Suppress both success messages. Keep error, test and scheduled notifications. The local status check distinguishes a repeated launch from a port conflict.

The installer stays resident until stopped. This trades increased memory use for a single user-facing ELF. Verify manager sequencing and console resource use before release. Running the file is still required after reboot, manually or by a manager configured by the user. Do not change disabled sequences or write an Autoload entry. Existing different builds remain protected from overwrite.
