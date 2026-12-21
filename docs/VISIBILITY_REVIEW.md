# Private repository visibility review — 2026-12-21

Review only. GitHub reported PRIVATE. No visibility, branch, history or Actions changes. The owner accepts the existing commit attribution. No contact details are reproduced here.

## Scope and evidence

- Compared remote heads with local references for main (dc5284f), cody/prepare-main (476928e) and exp/initial-assessement (291fe94). Both pull request heads matched those branches. No remote tags were listed.
- Scanned 18 commits and 299 distinct Git file objects, plus non-ignored working files. Reviewed the 124-file experimental tree, including 22 probe files and 50 documentation files, and the 51 historical records on main. The probe sender reads ignored local configuration. No console configuration, build directory or distribution directory was tracked.
- Downloaded and scanned all eight available successful Actions run logs in memory, covering 16 entries. GitHub listed zero Actions artifacts. Scanned the two pull request titles and descriptions and one issue-thread comment. No inline review comments were returned.
- Checked for the configured console host, private IPv4 addresses, common credential and key formats, device identifiers, coordinate pairs and local paths. No exposed credentials or console address identified. Token matches were generation and exchange code. Other matches included prose, a kernel version and references to withholding device IDs. This is a pattern-based review, not a guarantee. It cannot cover expired logs, inaccessible data or every possible secret format.

## Remaining considerations

1. Older versions of README.md, PROJECT_SPEC.md and docs/DEVELOPMENT_WORKFLOW.md contain local user directory paths. These were absent at the three current branch tips. Some are reachable through main history. The historical records also describe software versions, test sessions, build environment and the homebrew workflow. Treat those as public if visibility changes. Removing the experimental branch alone would not clear earlier main commits.
2. The experimental branch contains prototype code and earlier data. Its tools/adhan-cities.json and remote main's data/adhan-cities.json were byte-identical and include the seven [earlier presets](ASSET_PROVENANCE.md). The replacements and root licence are still local. Updating main will improve the default download but does not remove earlier snapshots. Review rights for archived materials separately from the release ZIP.
3. No evidence from this review warrants deleting Actions runs or rewriting history for credentials. Keep the experimental branch intact. Before any public change, review the release-preparation diff, resolve [distribution questions](RELEASE_REVIEW.md), confirm historical material may be shared and recheck new runs and refs. GitHub documents [visibility consequences](https://docs.github.com/en/repositories/managing-your-repositorys-settings-and-features/managing-repository-settings/setting-repository-visibility).
