# Application architecture

Adhan.elf installs or verifies six files, then runs the service loop directly in the same process. It closes the loader streams after startup. A second invocation checks the local Adhan status response on a busy port and exits silently only for a matching service. The listener is acquired before settings or history writes. The Media launcher starts the service through the existing loopback loader or reuses the running instance. It then opens the console browser and hands focus back to the shell. The service owns scheduling and storage independently of that window.

| Directory | Responsibility |
| --- | --- |
| src/installer | Check the destination, verify writes and publish metadata last. |
| src/launcher | Check the existing service, start it if needed and open the settings page. |
| src/service | Run the event loop, handle HTTP on port 18080 and persist settings. |
| src/prayer | Compute solar events and local times, select reminders and persist daily claims. |
| src/location | Load the checked city table and rank bounded search results. |
| src/platform/ps5 | Send PS5 notifications. Host tests substitute a stub. |
| web | Assemble the dashboard, setup and settings from local scripts, styles and translations. |
| data | Supply 921 built-in places and 49,079 external records. |

Settings and the daily reminder ledger live in /data/adhan-settings. The installed catalog lives alongside the service under /data/homebrew/PPSA97943. The launcher transfers only the service, which must remain below the 512 KiB transfer limit. The catalog is read once and verified against the service build.

The server accepts requests from the loopback browser and other clients on the LAN. It checks Host and the Origin of writes and rejects stale settings revisions. These checks do not authenticate clients. Keep port 18080 private.

The service uses the console clock and generated time zone transitions for 2025 through 2040. A changed schedule establishes a new effective time. The scheduler records a claim before requesting the toast. A successful notification request alone cannot prove that the user saw or heard it.
