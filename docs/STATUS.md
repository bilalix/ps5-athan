# Project status

Updated 2026-12-21

## Current milestone — 0.9.0-beta

Adhan calculates prayer times offline or uses manually entered times. Open Adhan from Media after homebrew setup to start reminders. The Arabic and English dashboard lets you choose a city, check the next reminder and turn alerts on or off for each prayer. Reminders use a PS5 popup and a short sound during gameplay.

## Verified behaviour
The current [user-reported setup](compatibility.md) uses WebKit Autoloader 0.9.0.

- **Development computer.** All 22 host tests passed. The installer handled a repeat installation in temporary storage. Chrome verified the sun and crescent icons and their translated labels.
- **PS5.** The [existing installation](compatibility/cleanup.md) and an [isolated fresh installation](compatibility/fresh-install.md) both passed dashboard, manual notification and scheduled gameplay checks. The fresh test used a separate title ID, port and data folder. Removing it left the original files, settings and reminder history unchanged.

See the [compatibility notes](compatibility.md) for the tested console setup and the [development history](history/README.md) for earlier experiments.

## Release preparation

The repository remains private. Adhan’s original software is licensed under [GPL-3.0-or-later](../LICENSE). The [redistribution review](REDISTRIBUTION.md) found GPL runtime code in the installer and a missing MIT notice, now restored in the inventory. The [local release build](development.md#private-release-build) bundles licence texts, notices and matching source. A clean source rebuild matched the installer and all six component hashes. See the [development log](DEVELOPMENT_LOG.md) for archive checksums. No release has been published.

The [seven replacement presets](ASSET_PROVENANCE.md) use GeoNames. Cairo and Dubai each have one catalog record for the affected city. Host migration checks passed for all nine old IDs. The rebuilt service and catalog must be installed together. An [isolated PS5 reinstall](compatibility/publisher-upgrade.md) preserved the legacy Cairo schedule and both records.

The [network review](NETWORK_REVIEW.md) is complete. The beta retains password-free access on trusted local networks.

## Next priorities
Review the draft PR from cody/release-preparation into main. Wait for the owner to confirm GitHub Actions passed and approve the merge. Keep the repository private and the beta unpublished until instructed.
The [visibility review](VISIBILITY_REVIEW.md) found no exposed credentials in the scanned material. Review historical data rights and local-path exposure before changing visibility.
See the [final private review](RELEASE_REVIEW.md). The bilingual About & Licences page passed browser and [isolated PS5 checks](compatibility/about-beta.md). The release includes dated changes and SDK header credits. Keep distribution on hold pending platform and channel review.

1. [IV9999 registered in Media](compatibility/iv9999.md). Confirm [distribution channel expectations](TITLE_IDENTITY.md) before publishing the IV9999 candidate. The new Mihrab pin passed desktop browser checks. Review the final package inventory and release checksums.

See the [roadmap](ROADMAP.md) for proposals beyond this milestone, including automatic startup and full Adhan audio.
