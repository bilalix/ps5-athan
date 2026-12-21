# City and asset provenance

Reviewed 2026-12-20 against dc5284f. This is a source comparison for the private beta. Matching a city to a reference record does not establish where its original coordinates came from. The historical comparison below predates the catalog update on the same day.

## Historical comparison of the seven original cities

The [calculation notes](history/decisions/AUTOMATIC_PRAYER_TIMES.md) name the three UK cities. The [archived log](history/DEVELOPMENT_LOG.md) records adding Cairo, Riyadh and Dubai during city-first setup, Casablanca during a subsequent search fix, and retaining the original IDs and coordinates during the expansion to 921 presets. The earliest committed catalog identified on the experimental branch is 291fe94. Its tools/adhan-cities.json matched the catalog at dc5284f byte for byte. London was also used for reference tests. No record found identifies a provider or licence for the seven original coordinate pairs.

All seven English names, countries and time zones match the following records in the pinned [GeoNames cities1000 snapshot](../THIRD_PARTY_NOTICES.md#extended-offline-catalog). **None of the coordinate pairs matches exactly.** Distances are approximate separations between the two city-centre points, not measures of accuracy.

| Saved ID | GeoNames reference | Separation | Arabic city label in GeoNames aliases |
| --- | --- | ---: | --- |
| london | [2643743](https://www.geonames.org/2643743/) | 0.19 km | Yes |
| birmingham | [2655603](https://www.geonames.org/2655603/) | 0.83 km | No |
| edinburgh | [2650225](https://www.geonames.org/2650225/) | 0.53 km | Yes |
| cairo | [360630](https://www.geonames.org/360630/) | 2.43 km | Yes |
| riyadh | [108410](https://www.geonames.org/108410/) | 5.51 km | Yes |
| dubai | [292223](https://www.geonames.org/292223/) | 14.70 km | Yes |
| casablanca | [2553604](https://www.geonames.org/2553604/) | 2.62 km | Yes |

## Replacement and compatibility

The [seven current rows](../data/adhan-cities.json) use the numeric GeoNames references above with a g prefix. Each new pair and time zone comes from the pinned cities1000 snapshot. Birmingham uses برمينغهام from that snapshot. Search also accepts برمنغهام. Country translations still come from CLDR.

A saved word ID retains the coordinates stored in settings.v1. The dashboard resolves the label through a hidden alias. Selecting a result uses its GeoNames ID for preview. Only saving applies it. Loading a record does not rewrite it or clear reminder history. The desktop preview follows the same rule.

The existing g360630 and g292223 records moved from the external table to the built-in catalog. All 49,077 other external rows stayed byte-identical. The next eligible rows, g2017478 and g2473643, filled the two places. The total is still 50,000 searchable IDs. City namesakes outside the affected countries remain separate.

### Host verification

- Compared builds using the old dc5284f catalog and current catalog, each with its own native settings reader. Used disposable settings from the nine historical records. For each, tested three calculation methods, both Asr conventions and both high-latitude options over every day of 2027. All 197,100 event slots matched, including unavailable events. The saved files were unchanged on load.
- Native and desktop regression tests cover restart, edits and explicit reselection. Chrome checked the legacy dashboard selection and English and Arabic search. No personal records were used.
- Install a matched service and catalog in any future console test. The external catalog hash changes with its rows.

## Catalog checks

- Verified the four snapshot hashes for cities1000, countryInfo and both administrative division files against the [inventory](../THIRD_PARTY_NOTICES.md). Ran the [generator](../tools/data/expand-cities.py) in a temporary directory. All 49,079 external rows reproduced byte for byte with the current base catalog.
- For all 921 updated base records, joined the numeric part of each ID to cities1000. Coordinates, English names, zones and every populated Arabic city label matched the corresponding row or alias. This independently corroborates the recorded cities15000 source. The original cities15000 archive was unavailable locally.
- All 921 Arabic country labels matched [CLDR 48 territories](https://github.com/unicode-org/cldr-json/blob/48.0.0/cldr-json/cldr-localenames-full/main/ar/territories.json) by country code. All 418 Arabic zone labels matched [CLDR 48 exemplar cities](https://github.com/unicode-org/cldr-json/blob/48.0.0/cldr-json/cldr-dates-full/main/ar/timeZoneNames.json) by zone key. Retain the [Unicode licence](https://raw.githubusercontent.com/unicode-org/cldr-json/48.0.0/LICENSE), [GeoNames attribution](https://download.geonames.org/export/dump/readme.txt), [CC BY 4.0 link](https://creativecommons.org/licenses/by/4.0/) and descriptions of modifications with downloads.

## Artwork, interface and metadata

| Item | Evidence and remaining work |
| --- | --- |
| Mosque icon | The [original generator](../tools/build/draw-icon.py) matches the experimental source. Running it reproduced the 512 × 512 icon exactly, including the [recorded digest](history/compatibility/ADHAN_INSTALLER_01.md). The installed-title build input matches. Include the generator with the source. |
| Dashboard | The geometric pattern, theme controls and location pin are inline SVG in [the page](../web/index.html). Bells use [CSS](../web/css/styles.css). The page uses system fonts. No external icon pack, font file or recording was found. On 2026-12-20 the old pin was replaced with a new tapered silhouette and an eight-point cutout drawn from the existing Mihrab geometry. No external pin file or icon library was used. The [dashboard preview](design/dashboard.png) was recaptured with sample data. |
| README image | The [dashboard image](design/dashboard.png) is a documentation preview with sample data, outside the installer. Both tracked PNGs contain only image and structural chunks. Keep the sample caption and review the visible content before publishing. |
| Title metadata | The packaged param.json matches [the project file](../assets/param.json). It shares the [pinned template](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/blob/00fa9f1688a7b331a8d8244ef423f4484370391a/sce_sys/param.json) structure. Retain upstream credit and document changes. The test ID and inherited content prefix do not establish an allocation or permission to represent a platform publisher. See the [identity review](TITLE_IDENTITY.md) before distribution. |
| Runtime and scripts | See the [binary and source review](REDISTRIBUTION.md) for GPL components, licence exceptions and source delivery. The project licence covers original software. File history cannot independently prove ownership of every contribution. |

Keep external distribution on hold pending these checks. This review does not certify third-party rights or platform approval.
