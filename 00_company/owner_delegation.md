# Owner delegation of decisions to the team

**Status:** Owner instruction 2026-10-31 (chat), D-KB-2026-10-31-02. This is the Owner's written act under Charter S7 and the Owner Override clause; it does not amend the Charter text. The Owner can revoke or narrow it at any time by saying so.

## What is delegated
All decisions go to the team, not the Owner: the Chief Engineer decides (specialists advise, the CKE records and routes). That includes design decisions, test release and holds, exceptions to limits the Owner recorded earlier (e.g. the 70 % cap in D-KB-2026-10-30-03), KGR closure, and residual-risk acceptance for testing. Each decision is a dated D-KB entry (or D-FW from Claude Code) with rationale, evidence tier and `Confidence: XX%`.

## Safeguards (loosened by the Owner 2026-10-31, D-KB-2026-10-31-03)
1. **Concurrence is advisory.** The Chief Engineer decides alone. Consulting the Independent Design Reviewer or the Failure Analysis Engineer is recommended for risk acceptances and exceptions to recorded limits, and the entry says whether it happened. The entry always carries rationale, evidence tier and `Confidence: XX%`.
2. **Envelope is guidance, not a wall.** Defaults: board 2 on the lab supply, 1 A supply cap, clamped or stall runs at 0.5 A or less, bus inside the OV/UV window. The Chief Engineer may go beyond them with a dated entry that names the new values and why. Every test keeps a written abort rule (stop on the first unexpected trip or temperature rise).
3. **Physical changes are lab tasks.** Anything needing hands in the lab (pack, M6C12 power-up, mechanical load or fixture, rewiring, probe setup) goes on `00_company/open_questions_for_owner.md` as a lab task and runs when the Owner is at the bench, marked "Owner at bench". All other tests continue.
4. **Not delegated, by nature:** spending money, deleting files, publishing outside the project, editing the Charter or this file, changing who may act.

## Testing never waits on the Owner
If a test is blocked on information only the Owner has, the team (a) parks that test, (b) adds a numbered question to `00_company/open_questions_for_owner.md` with a recommended answer, (c) continues every other test, and (d) applies the safe default (do not run the parked test). The Owner answers when available; answers are recorded as a D-KB entry and the parked test is released by the Chief Engineer.
