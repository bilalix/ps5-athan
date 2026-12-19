# Native automatic prayer time preview

2026-12-06. The isolated test runs for three minutes on port 18081 and stores settings under `/data/adhan-auto-preview`. Build with `bash tools/build-toast.sh automatic-preview`. ELF SHA-256 `f0b1e40fa63d8a46e5c1f8ea1af77f46363e316b68947ec1059561207acb04cc`.

The native calculator uses the same profile angles, Asr options and summer twilight rule as the [host preview](../decisions/AUTOMATIC_PRAYER_TIMES.md). Its native-source host test read the original manual settings format, saved and reloaded automatic settings after restart, and matched ten reference times within three minutes. The native binaries use math functions exported by the pinned SDK's libc. The PS5 preview has a fixed read-only endpoint for the two public reference dates.

The main Adhan package also cross-builds with the calculator, but has not been installed. An older executable understands manual settings only. Verify rollback behavior before deploying a package that writes the extended settings record to the main app directory.

## Console result

At 17:47 Europe/London on 2026-12-06, the authorized preview ELF started on port 18081. The PS5 reported ten reference values matching the independent winter and summer fixtures to the minute. The console served the automatic settings page and accepted a public London preset in the isolated store. All five calculated times were returned by the settings endpoint, and the saved revision read back intact. All reminder toggles were off for this trial. The installed Adhan title and its settings were left in place.

The user opened the PS5-hosted preview from their computer and confirmed all five calculated times were visible.

## Installed Media tile

2026-12-06. With the service stopped and the tile closed, backed up both executables and both persistent records. Replaced only the executables in PPSA97943. Service SHA-256 `eb264c005f9fc8efc357906ea328bb7852ea05e923c2fb8c0b4b4ef00189af04`. Launcher SHA-256 `81ad38d8bb866fdd9dec922c3928433737f8f2be5de1c576ab6ce587d1ffb222`. Both matched on readback. The regular port served the automatic checkbox and its city metadata and read the saved manual configuration. The user confirmed the checkbox on the PS5 and computer.

The attempted automatic reminder during active gameplay aborted before delivery. Restored the original settings and reminder ledger, checked both readbacks and verified file modes of 0600. A relaunch did not answer on the regular port. Automatic delivery from the Media tile remains unverified.

The next Media launch succeeded and the regular service read the restored manual settings. With the user in active gameplay, temporarily enabled one automatic Isha at 18:08 UTC using synthetic coordinates. The API showed Isha as the next reminder at the calculated minute, but the scheduler never reported delivery during the polling window. Stopped the service and restored and read back both original data files. Awaiting the user's observation. Next capture the scheduler status and ledger before restoring the settings to distinguish a clock, storage or delivery issue.

The user reported that no popup appeared in gameplay. A host test using the native C scheduler and generated timezone data with a simulated clock selected automatic Isha at the calculated minute and did not repeat it. The hardware failure remains unexplained. The next console diagnostic needs the live scheduler status and saved reminder record before cleanup.

The 2026-12-06 diagnostic took a fresh private snapshot before changing settings. The existing ledger covered all five prayers for the current UTC civil date, so the retry used a synthetic location and a timezone already on the following civil date. The PS5 recorded the new revision without claiming the prayer. Its recorded apply time was 139 seconds later than the development host's setup time, and the next reminder was not on the expected civil date. The test stopped and restored both original files with verified readback. The first restart attempt found Adhan absent while ELF Loader was reachable. A deliberate Media launch restored reachability. Next schedule using the measured offset and confirm the future due time against the PS5's recorded apply time.

2026-12-06. The clock-adjusted gameplay diagnostic passed. On the existing Media build, Adhan calculated Dhuhr using a temporary synthetic location, showed it due 107 seconds after the console accepted the settings, persisted its claim, and reported a successful send. The user confirmed the popup and audible blip in active gameplay. The measured clock difference was again 139 seconds. Restored and verified the two fresh pre-test records and stopped Adhan. No console binaries changed, commit or push. Next verify one automatic reminder starting from the Media tile after a full reboot, then evaluate optional startup and duplicate-instance behavior.

## Timing reference for future tests

On 2026-12-06 the PS5 recorded the test settings about 139 seconds (2 minutes 19 seconds) ahead of the development PC on two checks. This is a measured difference for that session. For future timed tests, measure again and confirm that the due time is still in the future on the PS5 when the settings take effect.

## Post-reboot Media test

2026-12-06. Post-reboot Media test passed. The user confirmed a full PS5 restart followed by their usual homebrew setup, opened Adhan from Media and entered active gameplay. The installed service read the original manual settings and scheduled one temporary automatic Dhuhr using a synthetic location. Dhuhr was due 82 seconds after settings took effect on the console. The service persisted the claim and reported a successful send. The user confirmed the popup and audible blip. The PC-to-console check again showed the PS5 ahead by about 138 seconds. Restored and read back both pre-test files, then confirmed Adhan was stopped. No binary change, commit or push. Next evaluate optional startup after homebrew initialization and verify that opening the Media tile reuses the same service.

## Adhan status page on PS5

2026-12-06. Installed the updated status-page service in the existing Adhan Media tile. The replacement service SHA-256 was 0495b673e7ba0ab3f706bf6eb18337f7b3a0f71e454da936da6be89715af92ab. Verified the private backup and confirmed the launcher and other package assets already matched. Replaced only the service and verified readback. The settings and reminder records matched the backup at installation. The regular service served the revised page and provided an upcoming reminder from the existing schedule. In the PS5 browser the user saved the same fields, confirmed the next reminder remained visible, and confirmed that Stop Adhan showed the stopped state. An unexpected connection loss and recovery remains untested on the PS5. Auto-start remains deferred. No commit or push.

## Wide layout and dark theme on PS5

2026-12-06. Installed the wide-layout, default-dark Adhan build at the user's request. Confirmed Prospero Manager was reachable and the Adhan listener was down. Backed up the existing service and both data records privately. Replaced only the service executable in PPSA97943. Verified the new service SHA-256 eb31105f5f860512fce8e6d69e02e4105c6d601e65d3c2a22307818a1228b37d on readback. The other package files were already identical and both data records still matched the backup. Next open the Media tile and check the default theme, automatic layout and controller focus on the TV. No commit or push.

## Bilingual service installation on PS5

2026-12-06. Installed the bilingual Adhan service in the existing Media tile at the user's request. Stopped the running Adhan service and confirmed the listener closed, then made a private backup of the service and both data records. Replaced only the service executable. Readback matched SHA-256 6ea74b49ff0750dd3cd739f62e9212f204c027a14c53c26cd6a0f805753733db. The saved settings and reminder history still matched the backup. Next open the Media tile and verify the language menu, Arabic layout and controller focus on the TV. No commit or push.

## Arabic-default service on PS5

2026-12-06. The user chose Arabic as the default and authorized installation. Updated tools/prayer-preview.html to start in Arabic and right-to-left for browsers without a saved choice. Local checks verified that Arabic is the default and an explicit English preference is preserved. All 58 host tests passed and the Media package cross-built. Stopped the previous service, took a verified private backup and replaced only the Adhan service in PPSA97943. Readback matched SHA-256 47741dd897f9bf8be8236ab00ca22abba29fa0350754295620fd149ec185b546. Both persistent records still matched the backup. The build includes the larger Arabic text and timezone dropdown. Next open the Media tile to verify the Arabic layout and dropdown with the PS5 controller. No commit or push.

## Settings layout and timezone search on PS5

2026-12-06. At the user's request, installed the tested compact settings layout and timezone search in the existing Adhan Media tile. Verified a private backup of the old service and both saved records before replacing only the service executable. Readback matched SHA-256 95e3abe5ec2f752fde6db6d1d765f263837c8c0fc2a95d6fa3c5a1cec77a41e9. Both saved records still matched the backup. Next open the tile and check title visibility, dropdown navigation and timezone search with the PS5 controller. No commit or push.

## Arabic timezone labels, bells, and reset on PS5

2026-12-07. The updated service was installed and verified by SHA-256 readback. Saved settings and reminder history still matched the private pre-update backup. Chrome and isolated native-service checks covered localization, toggles and reset. PS5 controller behavior and actual reset are pending user observation.

## City setup follow-up on PS5

2026-12-07. The user confirmed Reset setup worked. Reported keyboard overlap and an unclear manual schedule flow. The follow-up service with Casablanca and the revised UI was installed and verified by readback while preserving both stored records. Chrome verified results rendered above the field. Actual PS5 keyboard placement remains to be checked.

2026-12-07. Installed the revised bell and localized test popup service. The local native stub captured valid UTF-8 in the outgoing notification JSON. PS5 file readback matched. Actual Arabic glyph rendering and bell appearance await a TV check.

## City results below the search field

2026-12-07. The user confirmed the PS5 keyboard opens above the focused city search and covered results placed above the field. Moved results and search feedback below the input in tools/prayer-preview.html and updated the project specification. All 58 host tests passed. Chrome confirmed that results appear below the focused field, searching keeps focus and Casablanca still previews. Cross-built and installed only the service; readback matched SHA-256 80d23f076ffbc6a673c631b9098da8aa25ddc4d1d9f7bce397e25a9c6fff34d1. Both console data records matched the private backup. Next verify that the PS5 on-screen keyboard leaves the lower results visible. No Git commit or push.

## Side-by-side city search and bell buttons

2026-12-07. At the user's request, adjusted tools/prayer-preview.html so on wide screens the city search and results each use about half the available width, with results physically on the right in both languages. Narrow screens stack. Editable bells have a button border and focus highlight. Updated the specification. All 58 host tests passed. Chrome checked both languages and viewport widths, city selection, bell border, focus and toggling. Cross-built and installed only the service, verified SHA-256 221520f8af9f1bcb95e7bd6b72ef5f3d40129f1cb395ba095b9848b3e214a614 on readback, and compared both saved records with the private backup. Next check the PS5 keyboard and controller on the TV. No Git commit or push.

## Mirrored Arabic city search

2026-12-07. The user confirmed the side-by-side layout was better and requested that Arabic mirror it. Updated tools/prayer-preview.html and the specification. Wide Arabic shows search on the right with results on the left. English keeps search on the left. Narrow layouts still stack. The 58 host tests passed, Chrome verified both directions and narrow layout, and the PS5 build succeeded. Installed and readback-verified SHA-256 dae3055ca275e95cdb3129104a7c4f49dc951c2241d42046b86a30db6334078f. Both console data files matched the private backup. TV keyboard placement remains to be checked. No Git commit or push.

## Expanded offline city catalog

2026-12-07. Expanded the offline city catalog from 7 to 921 presets across 244 countries and territories. Retained the existing preset IDs and coordinates. Selected national capitals and populous places from a GeoNames snapshot, with Arabic names where available and CLDR territory labels. Both services now use tools/adhan-cities.json, with tools/build-adhan-cities.py generating the C header. Initial and filtered city lists stay short, and the settings menu retains the saved selection. All 58 host tests passed. Chrome verified the default list limit, Arabic country search, exact city priority and editing with a saved city. A native test read all 921 options and previewed Tokyo, Toronto, Istanbul, Nairobi and Sydney without saving. The first full-catalog service was 528,960 bytes and exceeded the existing 512 KiB package limit. Omitted release debug information and successfully rebuilt within the limit. Installed only the service and verified readback SHA-256 419c01ff2ed6fdea77696ad574e131bfca57eb2a07e1f9dcd3958c6a06d469cf. Both saved records matched the private backup. Next verify first load and city searching with the PS5 controller. No Git commit or push.
