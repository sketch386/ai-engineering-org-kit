# Sync automation drafts (2026-10-24, D-KB-2026-10-24-01)
STATUS: DRAFT, not installed. Neither file touches the fw repo until the Owner or Claude Code installs it.

## 1. pre-commit-test-index-check.sh (fw repo hook addition)
Adds to `custom-motor-controller-fw/hooks/pre-commit`, before the final `if [ "$fail" -ne 0 ]` block:
a commit that adds a `## D-FW-` entry must also stage `docs/test_index.md`. Bypass for entries that are not test
results: `SKIP_TEST_INDEX=1 git commit ...` (say why in the message). It also prints a non-blocking reminder to append
the library `fw_inbox.md` line (a hook cannot see the library). Install: paste the block, keep `hooks/` as hooksPath.

## 2. sync_status.ps1 (Windows, runs on the Owner's laptop)
Does `git fetch` and `git status -sb` in both repos and writes `05_records/sync_status.md` in the library: branch,
ahead/behind origin, uncommitted file count, last commit, leftover .lock files. Gives the weekly run ground truth
(the sandbox has no GitHub access). Register once, an hour before the weekly run (adjust day/time to the schedule):
`schtasks /Create /TN "HSL sync status" /SC WEEKLY /D FRI /ST 09:00 /TR "powershell -NoProfile -ExecutionPolicy Bypass -File \"<LIBRARY_ROOT>\04_projects\Custom_Motor_Controller\firmware_drafts\2026-10-24_sync_automation\sync_status.ps1\""`
Then the weekly prompt step 1 should read `05_records/sync_status.md` instead of inferring push state from notes.

## 3. Ownership change
Owner decision 2026-10-24 (chat): weekly run may make mechanical edits in fw `docs/`. Recorded in
`02_standards/knowledge_sync.md` ("Weekly run edits to fw docs/") and D-KB-2026-10-24-01.
