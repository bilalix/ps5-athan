# 2026-12-21 — Adhan Beta Test

Used the [documented PS5 setup](../history/compatibility/CONSOLE_SETUP.md) without rechecking stack versions. Both release archive checksums and the extracted source manifest passed. Built a disposable variant of the 0.9.0-beta source archive (SHA-256 5f6613728d2b12237f963845a64799ec777489d98aa11b26cfc9da9e0920cf94) with the release zone list. The compiled page matched the release page byte for byte. The executable differs for isolation.

Checked the slot, port and data folder before installation. Used Adhan Beta Test, IV9999-PPSA97946_00-ADHANFRESH000046, port 18086 and /data/adhan-fresh-97946. Privately backed up the original settings and ledger. One send returned success. The six test files matched. The original PPSA97943 files and records were unchanged. A directory listing before setup returned HTTP 500 for the test data folder.

## Isolated build SHA-256

- Adhan.elf dafc6ec27e294fefd6195a7913a4dd125390b3bee4db969d571e68a0fa4223f0
- athan-service.elf 0f32557c0aa0b6128b850399ba809b6024cb6f44a1f73728e997225183c1b89e
- cities.tsv aeacaf061090e9881c640cdc06e6a47a52fd0dd345950b34ebef29c0c5aab770
- eboot.bin a3698bfcb9ec99ff4cabbad5844e99a833af798bbb664e1f8fddc281b0edf75c
- sce_module/libc.prx e6ff45d16adf687855cc3b33b0c8a4132b6504360b221e0a34c7e99fb3ba0036
- sce_sys/icon0.png eb786c9574e4a98fec8297d386bf05bb187d104199c1dc8c6d4ab4339fb37589
- sce_sys/param.json a9b0b81011ab5d13a1764f58e2fca2618eba65faff187869308b7347e8030d0c

## Observations

The user confirmed Arabic text, version 0.9.0-beta and Circle returning to the dashboard. The user confirmed they had not pressed Save during the first check, so the empty configuration was expected. After reopening and checking setup, the user confirmed Cairo and the next prayer in English. Port 18086 served the expected page and confirmed saved settings and a next reminder. Captured both test records privately.

The first subsequent comparison of the original ledger failed. All five claimed day numbers had increased by one. The revision and effective time were unchanged. The original service was reachable separately on 18080. This is consistent with the [scheduler](../../src/prayer/scheduler.c) accounting for due prayers. No cause was directly observed. Retained both snapshots and left the newer history in place. Subsequent comparisons use the newer ledger and the initial settings snapshot.

The user changed the calculation method without saving, saw English About & Licences and version 0.9.0-beta, and confirmed Circle returned to the edit with the draft choice preserved. The user confirmed the sun in dark mode and crescent in light mode. Before stopping, the only changed configuration field was nextSeconds. Both test records were identical to the post-setup snapshot.

Stopped only the test service. Removed six verified files for one title, its registration and the two matched sample records. Confirmed the test title and both folders absent. The original title was registered with all six hashes and initial settings intact. Its history matched the newer snapshot. This check covered UI and navigation, not gameplay or installation of the standard installer.
