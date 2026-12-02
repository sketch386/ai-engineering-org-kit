# STATE: Custom Motor Controller
Updated 2026-11-02 by CKE (D-KB-2026-11-02-14). Overwrite, never append. History: `decisions_index.md`.

## Status
- Phase (Owner 2026-10-21): firmware testing. Board 2, no load, plain master 5831c44 (fw 164aec7 local), FET STL220N6F7. Plans: `bench_test_plan_2026-10-30.md` Rev 2; stop ramp `bench_test_plan_2026-11-01_stop_current_ramp.md` Rev 9.
- Done: -02, -04..-08 Pass, -09 at 40/50 rad/s (boot only), -03 at 30 s. G2 met. Fw OB-02..OB-35 done except OB-26, OB-28, OB-34.
- Owner scope (2026-11-02): no thermal testing, no witness marks, no labelled ends, Owner at every run. -11, -11b dropped; time budgets and touch checks replace thermal protection; -12 only as a time-capped exception, waits for OB-43. Residual risk accepted by the Chief Engineer (D-KB-2026-11-02-14).
- Held: -00 (build question L8, OB-36..OB-40, dry run), -10, -01, -02, -03, -12, -09 at 72 rad/s. Nothing loaded or at a stop has run.

## Blocking (IDs only)
- KGR-20260830-01 current (High). KGR-20260830-04 and KGR-20261030-01 thermal: open, non-gating. KGR-20260910-01 inertia. KGR-20261101-01 STDRIVE101. KGR-20261101-02 gearbox rating.
- HW-005 (-10 gate scope) before any loaded run. -01 needs -00 passed, -10 pass, build answer, Chief Engineer entry.

## Next action
1. Claude Code: `fw_outbox.md` Pending OB-36..OB-44 (checklist, dry run, no-thermal flag, time budget and slip checks, OB-28 coupled, stall-trip aftermath, heating table); OB-26, OB-34 parked.
2. Owner: L8 build yes/no; L12 cold resistance; L9 Session B (may run first); L10 Session A later; supply stays 22 V / 1 A relays open (state to confirm in `owner_notes.md`).
3. Chief Engineer: dated release entries.

## Where things live
`fw_inbox.md`, `fw_outbox.md`; library `04_projects/Custom_Motor_Controller/`; fw `docs/`; KGRs `00_company/knowledge_gap_register.md`.
