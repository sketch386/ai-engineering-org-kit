# 02_standards/role_workflow.md — how work moves between roles without the Owner relaying it

**Status:** Owner-authorized 2026-10-31 ("act on my behalf", chat), D-KB-2026-10-31-01. Subordinate to the Charter; supplements `context_budget.md`.

**Why:** the Owner was copying text between separate role chats and Claude Code. Chats cannot see each other, so the relay moves into files and subagents.

## Mechanism
1. **Roles inside one CKE session.** When a task needs other roles (Verification & Test, Chief Engineer, Motor Controls, Embedded Firmware, Failure Analysis), the CKE runs each as a subagent (Agent tool). Each subagent gets: its role file, `00_company/CHARTER_CORE.md`, the project `STATE.md`, and the file paths it needs, read from disk by ID or heading (Tier 0 rules). It returns its output; the CKE saves the result to a file and passes the file path (not pasted text) to the next role. Panel rule unchanged: specialists five lines or fewer, Chief Engineer writes the one answer.
2. **Library to Claude Code: `fw_outbox.md`.** CKE appends a task line to `04_projects/Custom_Motor_Controller/fw_outbox.md` "Pending". `STATE.md` "Next action" says to read it, and Claude Code already reads STATE.md at session start. Claude Code does the task, writes its D-FW entry, appends results to `fw_inbox.md`, and moves the outbox line to "Done" with the D-FW ID. Claude Code does not wait on the library, and the library does not wait on Claude Code.
3. **Claude Code to library: `fw_inbox.md`** (unchanged, D-KB-2026-10-09-02).
4. **Plans** follow `test_planning.md`; the CKE files the approved plan and runs `check_test_plans.py`.

## Decisions and the Owner (updated 2026-10-31, D-KB-2026-10-31-02)
Decisions belong to the team: the Chief Engineer decides with the relevant specialists, the CKE records. Safeguards, the envelope and the parked-test rule are in `00_company/owner_delegation.md`. The Owner supplies hands in the lab only; physical tasks and questions nobody can answer go on `00_company/open_questions_for_owner.md`. Testing never waits on the Owner. Not delegated: spending, deleting files, publishing outside the project, editing the Charter or the delegation file.

## Limits
Peer messaging between live Claude sessions exists but needs both running; do not rely on it. Claude Code works only when started; outbox tasks wait until then. Subagents are read-only unless the CKE task says otherwise; only the CKE writes library files.
