# Compatibility
**0.9.1** — Startup directly from Adhan.elf has host test coverage only. The PS5 results below predate that change. External Autoload, Media registration timing and gameplay still need a console check.

The user confirmed **WebKit Autoloader 0.9.0** as the current version on 2026-12-21. Use this version in the release description. The [experimental baseline](history/compatibility/CONSOLE_SETUP.md) contains the earlier report and records firmware 13.60, kstuff-ng 1.03 and ShadowMount Plus 1.7 beta 12. Individual test sessions did not independently verify the autoloader version. ELF Loader v0.28 was an assumption. No other firmware is certified.

| Check | Evidence |
| --- | --- |
| Notifications in games | The user saw and heard reminders during gameplay. See the [test log](history/DEVELOPMENT_LOG.md). |
| Restart | Confirmed after a reboot, normal homebrew startup and opening Adhan. Automatic boot was not tested. |
| Settings and dashboard | [Console records](history/compatibility/ADHAN_CITIES_01.md) cover search, bells, Back, theme changes and preserved records. |
| Fresh installation | [Isolated PS5 test](compatibility/fresh-install.md) verified installation, first setup, manual and scheduled gameplay notifications, and removal. |
| IV9999 | [Isolated Media registration](compatibility/iv9999.md) succeeded on one console. |
| Publisher change | [Isolated reinstall](compatibility/publisher-upgrade.md) preserved Cairo settings and history. Direct overwrite was refused. |
| About & Licences | [Isolated beta check](compatibility/about-beta.md) verified both languages, Circle, unsaved edits and theme icons on TV. |
| Current cleanup | See [current status](STATUS.md) for host and hardware verification. |

The console clock was previously about two minutes ahead of the development PC. Measure the difference again for timed tests and use the console clock. Avoid publishing real settings or connection details.

Before a fresh installation test, use an available test title slot or a separate console. Preserve the existing working title and data. Verify the six files, open from Media, check saved settings, try a test notification and confirm one scheduled reminder during gameplay. Record the installed hashes, setup, observations and limitations.
