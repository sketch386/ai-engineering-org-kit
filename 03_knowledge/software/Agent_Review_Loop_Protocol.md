# Agent implement/review loop (file-based handoff)

**Class:** EXPERIMENTAL. **Source tier:** 5 (AI-generated advice, hypothesis only). **Dated:** 2026-09-12 (filed 2026-10-10).
**Source:** `Sources/Owner_Chats/2026-09-12_Automate_Claude_ChatGPT_Review.pdf`.
**Confidence:** 95% that this file matches the source. Not tested here; no claim that the protocol works. Vendor capability claims in the source are unverified.

## What the source proposes
- Do not automate by having two AIs paste into each other's browser windows (fragile: sessions expire, UI changes, long outputs). Use the repo and a small file protocol as the channel.
- Roles: Claude Code implements (read/write source, build, test, commit). The reviewer is read-only on source and git diff, and writes only to a coordination folder (e.g. `/AI_COORDINATION/` with `STATUS.json`, `CLAUDE_REPORT.md`, `CHATGPT_REVIEW.md`, `DECISIONS.md`). Intent: the implementer cannot grade its own work.
- Loop: implement, build and test, write report, set `READY_FOR_REVIEW`, reviewer inspects the git diff plus needed files, writes review, sets a result, implementer fixes, repeat.
- Three terminal states only: `APPROVED`, `CHANGES_REQUESTED`, `HUMAN_DECISION_REQUIRED`. The third pauses the loop for architecture-level disagreements, so agents do not bounce recommendations indefinitely or make decisions the Owner should own.
- Handoff content: task, files changed, commit hash, build and test results, known concerns. Review the diff, not the whole repo each cycle.
- Option B: a local supervisor script drives an implementer subprocess and a reviewer subprocess, instead of GUI automation.
- Suggested third authority: hardware test results (build, unit tests, HW tests, serial/CAN logs) feed the reviewer so it judges requirements, not just compilation.

## Relevance to this organization (CKE note, not a decision)
- Overlaps with what already exists: `fw_inbox.md` file-based Claude Code to library handoff (D-KB-2026-10-09-02) and the Independent Design Reviewer role. The Charter rules still bind: Owner decides anything requiring a decision, and engineers have no independent web access.
- Not adopted. Adoption would need an Owner decision. If wanted, loop limits, permissions, and failure recovery are unspecified in the source and would need design.
