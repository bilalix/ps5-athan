# GitHub and WSL development workflow

Last verified: 2026-12-04 (Europe/London).

## Repository and authentication

GitHub owner: `bilalix`. Repository: `ps5-athan`. Visibility: private, selected by the user. Local branch: `main`. GitHub CLI is installed in Ubuntu at `/usr/bin/gh` and already authenticated using HTTPS. Git's GitHub credential helper uses `gh auth git-credential`; no new token or account setup was required. Never copy credentials into project files or logs.

Use Ubuntu Git for this repository at `/home/bilal/git/ps5-athan`. The Windows Git invocation failed on the UNC working directory. Check authentication with `gh auth status`; avoid commands that print raw tokens.

## WSL execution boundary

The restricted execution path returned `Wsl/E_ACCESSDENIED`. The same Ubuntu distribution and project path worked with an approved execution outside the sandbox. This isolates the observed failure to the restricted execution context; no WSL repair or system-wide security change was needed. It does not establish the underlying Windows permission mechanism.

From the Windows-hosted agent, the verified command form is:

```powershell
wsl.exe -d Ubuntu --cd /home/bilal/git/ps5-athan --exec /bin/sh -lc 'git status --short'
```

If the sandbox denies WSL, use the tool's approved escalation path for the authorized operation. Do not repeatedly retry the denied route or assume Ubuntu is broken. Once inside a permitted Ubuntu shell, ordinary Linux Git commands apply.

## Commit and push checks

Read project instructions, inspect `git status` and relevant diffs, and update the status/development log. Stage explicit project files; exclude secrets, private settings and generated binaries. Run relevant checks and inspect the staged diff before committing. Push normally to `origin`; do not force-push or rewrite history without explicit authorization. Verify the remote branch matches the local commit and record outcomes.

The user authorized creation of the private GitHub repository and committing/pushing the documentation setup in the 2026-12-04 session. Future sessions should follow the user's current authorization; this record is not blanket permission for unrelated publishing or console deployment.
