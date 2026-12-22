# Project status

Updated 2026-12-22

## Current milestone — 0.9.1

Adhan calculates prayer times offline or uses manually entered times. Run the matching Adhan.elf to start the service silently, or open Adhan in Media. First-time users still need to choose a city and save their settings. The Arabic and English dashboard lets you choose a city, check the next reminder and turn alerts on or off for each prayer. Reminders use a PS5 popup and a short sound during gameplay.

## Verified behaviour
The current [user-reported setup](compatibility.md) uses WebKit Autoloader 0.9.0.

- **Development computer.** All 24 host tests passed. The installer handled a repeat installation in temporary storage. Chrome verified the sun and crescent icons and their translated labels.
- **PS5.** The [existing installation](compatibility/cleanup.md) and an [isolated fresh installation](compatibility/fresh-install.md) both passed dashboard, manual notification and scheduled gameplay checks. The fresh test used a separate title ID, port and data folder. Removing it left the original files, settings and reminder history unchanged.

See the [compatibility notes](compatibility.md) for the tested console setup and the [development history](history/README.md) for earlier experiments.

## Public beta

The repository is public. Adhan’s original software is licensed under [GPL-3.0-or-later](../LICENSE). The [redistribution review](REDISTRIBUTION.md) found GPL runtime code in the installer and a missing MIT notice, now restored in the inventory. The [local release build](development.md#private-release-build) bundles licence texts, notices and matching source. A clean source rebuild matched the installer and all six component hashes. See the [development log](DEVELOPMENT_LOG.md) for archive checksums. [v0.9.0-beta](https://github.com/bilalix/ps5-athan/releases/tag/v0.9.0-beta) was published on 2026-12-21.

The [seven replacement presets](ASSET_PROVENANCE.md) use GeoNames. Cairo and Dubai each have one catalog record for the affected city. Host migration checks passed for all nine old IDs. The rebuilt service and catalog must be installed together. An [isolated PS5 reinstall](compatibility/publisher-upgrade.md) preserved the legacy Cairo schedule and both records.

The [network review](NETWORK_REVIEW.md) is complete. The beta retains password-free access on trusted local networks.

## Next priorities

Test 0.9.1 during the owner’s manual Autoload trial. Verify the manager finishes its sequence while Adhan stays running, that first and repeat runs produce no Adhan success toast, and that one saved reminder fires during gameplay. Verify Media still opens the existing service and Stop Adhan works. Do not change the owner’s Autoload list.
PR #3 merged as 645f580. Monitor beta feedback and preserve the released artifacts.
The [visibility review](VISIBILITY_REVIEW.md) found no exposed credentials in the scanned material. Review historical data rights and local-path exposure before further distribution.
See the [final private review](RELEASE_REVIEW.md). The bilingual About & Licences page passed browser and [isolated PS5 checks](compatibility/about-beta.md). The release includes dated changes and SDK header credits. Platform authorisation remains unconfirmed. No catalog submission was made.

1. [IV9999 registered in Media](compatibility/iv9999.md). Confirm [distribution channel expectations](TITLE_IDENTITY.md) before any separate catalog submission. The new Mihrab pin passed desktop browser checks. Review the final package inventory and release checksums.

See the [roadmap](ROADMAP.md) for proposals beyond this milestone, including an optional Autoload checkbox and full Adhan audio.

## Manual installation check — 2026-12-21

The prior Adhan title was removed. Settings and history are retained. The owner subsequently installed the published beta manually and reported the premature setup notification. No automatic startup is included in v0.9.0-beta.

## Manual Autoload test pending — 2026-12-22

[Removed the reinstalled beta](compatibility/cleanup.md) and verified saved settings and history. The owner will install 0.9.1 manually and test Payload Manager Autoload. Check the dashboard from a computer on port 18080 before opening Media to confirm independent startup.
