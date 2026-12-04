# Decision log

## D001 — Durable project documentation

Date: 2026-12-04. Status: accepted (user request).

Use a root AGENTS.md for agent instructions, README.md as the entry point, PROJECT_SPEC.md for intended behavior, docs/STATUS.md for the current handoff, this file for decisions, and docs/DEVELOPMENT_LOG.md for dated session history. Use the conventional AGENTS.md filename so coding agents discover it.

Rationale: the user wants future sessions to recover project context from documentation without repeated explanation. Consequence: substantive work includes updating the log and status; behavioral changes also update the spec. No documentation-only change establishes runtime compatibility.

## D002 — Feasibility before application construction

Date: 2026-12-04. Status: accepted planning sequence (user accepted review recommendation).

Separate M0a toolchain bootstrap, M0b four minimal console experiments, and M0c remaining feasibility/design. See FIRST_MILESTONE.md. Process lifetime and audio during gameplay determine the viable architecture. Full implementation remains subject to design approval; deployment requires authorization.

Alternatives: building the complete web/configuration/prayer stack first would leave the main platform dependency unresolved. Remaining decisions include exact SDK, process/audio backend, pairing channel and controlled service shutdown.

## Proposed policies awaiting validation

The specification now describes a service-stop endpoint candidate and explicit configuration-edit scheduling behavior. These are proposals, not accepted SDK capabilities or implemented contracts. Validate platform support and review them before application implementation.

Pairing candidate: a short-lived code delivered through a validated console notification, exchanged under rate limits for a session credential. Randomness, notification visibility and reopening pairing require validation. Keep mutations closed if no safe bootstrap channel is available; see PROJECT_SPEC section 8. This remains proposed.

## D003 — Private GitHub repository and Ubuntu Git

Date: 2026-12-04. Status: accepted (user request and private-visibility selection).

Use bilalix/ps5-athan as a private GitHub repository and Ubuntu Git for the WSL filesystem. The user authorized committing and pushing the documentation work. Existing GitHub CLI authentication and credential configuration work; no account recreation is needed. WSL works through approved execution outside the restricted sandbox, so do not change system-wide security settings to address this observed failure. See DEVELOPMENT_WORKFLOW.md.
