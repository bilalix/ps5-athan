# Adhan settings storage probe

2026-12-05, Europe/London. Two bounded ELF processes tested a new probe-owned directory at `/data/adhan-storage-probe-01`. The sample contains five example times. The test did not change the installed Adhan title or its settings.

| Time | Build SHA-256 | Result |
|---|---|---|
| 19:03:20 | `63a5749115f2c20a0c84d9208c7cc843a69aaf8939509956453519859057d2a8` | Writer returned `ADHAN_STORAGE write ok revision=2`. It created revision 1, flushed revision 2 in a sibling temporary file, replaced revision 1 with a rename, flushed the directory and verified the contents. |
| 19:03:27 | `0c265b0b416ad34655a311f96e29c7fc302894318fbebfb1afc4694e14c9fad3` | A fresh read-only process returned `ADHAN_STORAGE read ok revision=2`. It verified exact bytes and directory/file modes 0700/0600. |

Local simulation also verified that the writer refuses an existing probe directory. All 53 host tests passed. The sample file remains on the console. This tests persistence across separate ELF processes. Console reboot and power-loss behavior, the production storage path, pairing and web integration remain open.
