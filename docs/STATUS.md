# Project status

Updated 2026-12-19

## Current milestone — 0.1.0-alpha

Adhan calculates prayer times offline or uses manually entered times. Open Adhan from Media after homebrew setup to start reminders. The Arabic and English dashboard lets you choose a city, check the next reminder and turn alerts on or off for each prayer. Reminders use a PS5 popup and a short sound during gameplay.

## Verified behaviour

- **Development computer.** All 19 host tests passed. The installer handled a repeat installation in temporary storage. Chrome verified the sun and crescent icons and their translated labels.
- **PS5.** The [existing installation](compatibility/cleanup.md) and an [isolated fresh installation](compatibility/fresh-install.md) both passed dashboard, manual notification and scheduled gameplay checks. The fresh test used a separate title ID, port and data folder. Removing it left the original files, settings and reminder history unchanged.

See the [compatibility notes](compatibility.md) for the tested console setup and the [development history](history/README.md) for earlier experiments.

## Next priorities

1. Open Adhan from Media and verify the sun and crescent icons on the TV in both themes. The updated service file was verified on the console, but the icons have only been checked in Chrome.
2. Review network access and distribution licensing before a public release. The settings page has no authentication, so use it only on a trusted local network.

See the [roadmap](ROADMAP.md) for proposals beyond this milestone, including automatic startup and full Adhan audio.
