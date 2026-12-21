# Adhan title identity review

2026-12-20 · Private beta. IV9999 is the local release candidate. No prefix allocation or catalog approval is claimed.

## How the identifiers were chosen

The [original installation record](history/compatibility/ADHAN_INSTALLER_01.md) calls the title ID provisional. The installer mode in experimental commit 4c30876, tools/build-media-launcher.sh, selected the values below. The table records the original values.

| Field | Original value | Evidence |
| --- | --- | --- |
| titleId | PPSA97943 | Project test choice, also used as the folder name. The template default was PPSA99999. |
| conceptId | 97943 | The original build script copied the five digits from titleId. No independent assignment was found. |
| contentId | UP9000-PPSA97943_00-ADHANINSTALL0001 | The old script hard-coded the template prefix, inserted the title ID and added the project suffix. |
| contentVersion / masterVersion | 01.000.000 / 01.00 | Numeric template values, separate from the [project version](../VERSION). |

The [pinned template initializer](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/blob/00fa9f1688a7b331a8d8244ef423f4484370391a/tools/init-project.sh) preserves the template prefix or falls back to UP9000. Its [build checks](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/blob/00fa9f1688a7b331a8d8244ef423f4484370391a/tools/build.sh) check format and title consistency. They do not allocate identifiers. Sony Interactive Entertainment uses UP9000 on the [Returnal store listing](https://store.playstation.com/en-us/product/UP9000-PPSA01284_00-RETURNALGAME0001/). No evidence in this project authorises Adhan to use that publisher identity.

## Collision checks

Compared public snapshots locally. No private project metadata was submitted to either catalog.

- [PlayStation Titles](https://github.com/andshrew/PlayStation-Titles/blob/43a6530ebdfff7161a6e6b26fd3765028e7349f8/PS5_Titles.tsv) contained 23,553 PS5 title records. No PPSA97943 or exact numeric token 97943 appeared. There were 123 rows with publisherId UP9000.
- The [homebrew catalog](https://github.com/darkxex/ps5-homebrew-catalog/tree/0c9ca5060b695c87a6d8caa2ec80533841662522/apps) contained 311 JSON files. No filename started with PPSA97943. Its [submission guide](https://github.com/darkxex/ps5-homebrew-catalog/blob/0c9ca5060b695c87a6d8caa2ec80533841662522/docs/submitting.md) describes four-letter homebrew prefixes. The pinned launcher builder currently requires PPSA.

Neither source is a complete or authoritative allocation registry. A private console check only establishes availability on that device at the time checked. The [installer](../src/installer/main.c) checks its destination files, not every registered title or scan root.

## Publisher prefix comparison — 2026-12-20

**Private release candidate** — [param.json](../assets/param.json) now uses `IV9999-PPSA97943_00-ADHANINSTALL0001`. Only the publisher prefix changed.

### What other apps use

From the same [311-record catalog snapshot](https://github.com/darkxex/ps5-homebrew-catalog/tree/0c9ca5060b695c87a6d8caa2ec80533841662522/apps), 228 records had raw GitHub icon URLs ending in /sce_sys/icon0.png that matched the survey filter. Requested the adjacent param.json at each referenced revision. Eight returned 404 and three had a different titleId. The remaining 217 records represent 215 distinct title IDs. Counts include forks and repeated IDs. They describe source metadata at review time, not verified packages or a representative sample of all PS5 homebrew.

| Prefix | Matching records | With PPSA title ID | Examples from source |
| --- | ---: | ---: | --- |
| UP9000 | 195 | 184 | [ProsperoStore](https://github.com/darkxex/ProsperoStore/blob/v1.000.123/sce_sys/param.json), [ProsperoRadio](https://github.com/BlackBearRevived/ProsperoRadio/blob/1.000.100/sce_sys/param.json), [Prospero Disk](https://github.com/leolobato/prospero-disk/blob/v1.2.0/sce_sys/param.json) |
| IV0000 | 9 | 9 | [YmirStation](https://github.com/JJBurtenshaw/YmirStation-PS5/blob/d5ef7105d195b031dd96618d9cd5b8ff2a5654f8/sce_sys/param.json), [Twispero](https://github.com/unicxrn/twispero/blob/v1.2.0-beta.1/app/projects/evoplayer/sce_sys/param.json) |
| IV9999 | 7 | 5 | [NetHack](https://github.com/plutobox/ps5-NetHack/blob/01.001.000/sce_sys/param.json), [Brogue CE](https://github.com/plutobox/ps5-BrogueCE/blob/d50d13fcaf9f67d311c992ca0821b98d2f0790a5/sce_sys/param.json), [MCVR](https://github.com/Shadow1363/MCVR/blob/v0.8.4/sce_sys/param.json) |
| UP0000 | 5 | 5 | [Prospero Themes](https://github.com/Darkatek7/ProsperoThemes/blob/01.000.043/ThemeApp/sce_sys/param.json) |
| XX0000 | 1 | 1 | [PS5 PC Game Launcher](https://github.com/sysophelper-droid/ps5pcgl/blob/v1.4.7/packaging/sce_sys/param.json) |

The [ProsperoWeb submission notes](https://github.com/kvaps/ProsperoWeb/blob/837753120e8f9e38c617b86db2274569c0a344e4/docs/store-submission.md) explicitly describe IV9999 as a homebrew convention and explain why they avoided UP9000. The [websrv homebrew package filename](https://github.com/ps5-payload-dev/websrv/tree/7748df9d2a43822a5ebfda149f43d4f2696d640b/homebrew) independently shows IV9999. Neither was counted as verified param.json evidence. The [Web File Manager shortcut](https://github.com/owendswang/ps5-web-file-manager/blob/04ba2b052925fc25ccec21fd86196d92ec8c7f1f/assets/param.json) omits contentId. The IV0000 string in [Prospero Manager’s installer](https://github.com/notmaj0r/ProsperoMgr/blob/231363b2439eab1b3561f276bacecce2b147d6b9/source/backend/src/pkg_installer.cpp) is a format example for a different title. Neither identifies a publisher prefix for those managers.

### What the evidence supports

- IV9999 has a documented rationale beyond the examples. IV0000 is the fallback candidate. All 16 IV-prefixed records checked had applicationCategoryType 0. Adhan uses 65536 for Media. None of the four alternatives appeared in the publisherId column of the commercial snapshot above. Absence does not establish availability or permission.
- The [pinned metadata validator](https://github.com/BlackBearRevived/ps5-native-app-boilerplate/blob/00fa9f1688a7b331a8d8244ef423f4484370391a/tools/build.sh#L63-L102) accepted temporary copies using all five prefixes with the existing title and Media category. It rejected a deliberately malformed prefix. This checks syntax only. No package was installed and no release metadata was changed.
- The [catalog guidance](https://github.com/darkxex/ps5-homebrew-catalog/blob/0c9ca5060b695c87a6d8caa2ec80533841662522/docs/artifact-formats.md#recommendations) recommends stable title, concept and content IDs. Decide before the first public release. The current installer refuses a differing file in an existing folder, including a changed param.json. A prefix-only change therefore needs a separate upgrade plan.

## Physical console trial

The [isolated IV9999 test](compatibility/iv9999.md) registered and opened as a Media title on one PS5. The earlier validator check was local only. This trial establishes neither publisher allocation nor upgrade compatibility. The [separate upgrade trial](compatibility/publisher-upgrade.md) preserved both records during a controlled reinstall.

## Before distribution

1. Confirm a supported independent homebrew identity with the intended distribution channel, including how to avoid using a publisher prefix assigned to someone else. Do not invent a replacement prefix from a format check. Repeat collision checks before release.
2. If a change is required, review [param.json](../assets/param.json), both build scripts ([launcher](../tools/build/launcher.sh), [installer](../tools/build/installer.sh)), [destination](../src/installer/main.c), [catalog path](../src/location/city_search.c), tests and installation instructions together. A custom title prefix also needs compatible upstream tooling.
3. Retest migration if identifiers change again. Another title ID can create a second tile. The service port and settings directory are independent of that ID. Isolate both during trials, following the [fresh installation test](compatibility/fresh-install.md). Verify existing schedules and history before any replacement.

See the [2026-12-21 release review](RELEASE_REVIEW.md) for updated evidence and open questions.
