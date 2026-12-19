# Project instructions

## Read before working

Read `README.md`, `docs/STATUS.md`, relevant sections of `PROJECT_SPEC.md`, `docs/DECISIONS.md`, and recent entries in `docs/DEVELOPMENT_LOG.md`. Inspect existing files and the working tree before changing anything. Preserve unrelated work. Use these records to recover context rather than asking the user to repeat documented information.

## Scope and evidence

- Work on the current user-authorized milestone. The original experiments and evidence are preserved on exp/initial-assessement at 291fe94 and in docs/history. The current source is under src and web. Keep the design approval checkpoint for new product architecture.
- Use Ubuntu Git in WSL. Preserve the experimental branch and do not merge into main without explicit instructions. Review the scope of any console update and keep it separate from repository cleanup.
- Run make test for application changes, make browser-test for UI changes and make package for release verification. Build targets must never deploy. Document checks that cannot be run.
- Do not deploy to a console, push or publish without authorization for that action.
- Distinguish user-reported setup, source-verified facts, proposals and physical-console evidence. Never claim console tests from a host-only run.
- Inspect pinned SDK sources and samples. Do not invent SDK APIs, ABI structures, offsets, build flags, writable paths or firmware compatibility.
- Keep hardware-specific code behind adapters and portable logic testable on the host. Implement one milestone at a time, with bounded resources and explicit errors.
- Keep secrets, private coordinates, local console addresses and unlicensed recordings out of version control and documentation. Record safe identifiers and redacted evidence instead. The user explicitly requires sensitive information to stay off GitHub, including in a private repository. Keep console connection details only in ignored .local/private/console.json; do not print them in logs. Before each authorized commit/push, inspect the staged file list and diff for private addresses, credentials, local configuration and unredacted logs. Ignore rules do not protect already tracked files; check the index as well.

## Required project documentation

For each substantive work session, append a dated entry to `docs/DEVELOPMENT_LOG.md`. Use Europe/London dates in YYYY-MM-DD format; include time and timezone only when useful. Never invent dates or reconstruct unrecorded work as fact.

Each entry must state the request/purpose, changes and affected files, checks and actual outcomes, limitations/blockers, and next action. Record failed checks as well as successful ones. Update an ongoing session entry if further verification changes its conclusions.

Keep `docs/STATUS.md` current: phase, implemented/verified state, active work, blockers, and exact next action. Record accepted architectural or workflow decisions in `docs/DECISIONS.md`, including rationale, evidence, consequences and unresolved alternatives. Mark proposals clearly; do not silently promote them to accepted decisions.

Update `PROJECT_SPEC.md` when requirements or intended behavior change. Link supporting decisions and compatibility evidence. Remove obsolete setup steps only after verifying that step is complete; an existing folder does not prove a working toolchain.

For console checks, maintain `docs/compatibility/` with exact stack/build identifiers, steps, observed results and limitations following the checklist in docs/compatibility.md. Host checks and hardware results must remain distinguishable.

Before finishing, check documentation links and consistency, summarize relevant validation, and leave the next session a concrete starting point. Do not commit unless requested.
