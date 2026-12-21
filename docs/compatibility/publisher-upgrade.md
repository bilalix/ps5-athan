# 2026-12-20 — Publisher prefix and catalog migration

On the [documented PS5 setup](../history/compatibility/CONSOLE_SETUP.md), versions not rechecked, used Adhan Upgrade Test in the vacant PPSA97946 slot. Both builds used concept 97946, suffix ADHANFRESH000046, port 18086 and /data/adhan-fresh-97946. Checked for conflicts and backed up the original records privately.

| Isolated installer | SHA-256 |
| --- | --- |
| UP9000 from dc5284f | 59ea7fb53b2ad63de80eeaa2075128f8bd31861a850800d6873696d1d92c3685 |
| IV9999 with pending catalog, service and UI edits | 3a5df5a4bfa6d1bd910d9fb5437c3f8220a2b0955e18c387ed71718e0d3374cd |

1. Installed UP9000, checked registration and all six files. The user selected Cairo and confirmed the next prayer. Captured the configuration, legacy city key, settings and reminder ledger.
2. Stopped the test service and sent IV9999 over the old files. The user saw the folder conflict. The loader reply did not confirm code -2. All six old files and both records matched.
3. After closing the test title, removed only its verified app files and registration through ShadowMount. Retained both records and verified them before installing IV9999. Confirmed the new content ID and all six new files.
4. The user reopened the dashboard directly and confirmed Cairo, the next prayer and a manual popup with sound. Both records matched byte for byte. Only the countdown changed in the configuration response. All five times, next reminder, calculation settings and legacy city key matched.
5. Stopped and removed the temporary title, its registration and verified sample records. Confirmed both folders absent. PPSA97943 remained registered with all six original file hashes and both original records unchanged.

This tested a controlled reinstall, not automatic updating. No scheduled alert was due during this check. The standard title was built locally only. Distribution approval remains unresolved.
