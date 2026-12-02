# Owner lab session sheet (Custom_Motor_Controller)

> **CURRENT (2026-11-02, D-KB-2026-11-02-13).** Your scope decisions apply: no thermal testing, no witness marks across clamp and fixture, no labelled stop ends; you are at the bench for every run. Protection is the time budget and your touch check at each pause (back of the fingers on the motor can and on the printed motor bracket, not the board; stop if warmer than body-warm, on a smell, softening or a tick; wait 5 min and re-feel; a second warm feel ends the session), plus your hand on the supply switch and the emergency override. Full time budgets: stop plan section "Time budget and touch check". The approved checklist is `session_checklist_2026-11-02.md`. Shortest path to the first motion: answer the build question (L8), take one cold phase-resistance reading of the motor (L12), then Session B (hand map, ladder, free travel), which can run before Session A. Where an older section below says thermocouples, witness marks, labels or an IR check, that line is superseded.

Compiled by the CKE 2026-11-01 from D-KB-2026-11-01-02, -03, -05. Hands in the lab only; every decision and limit below is already made by the Chief Engineer. Testing does not wait for this sheet (`00_company/owner_delegation.md`). Claude Code's run sheet and capture scripts come from OB-09.

## Now, before you leave the bench
1. Return the bench supply current limit to 0.3 A and switch the output off by hand. The board did not print SAFE TO POWER DOWN, so do not assume it is off.
2. Confirm nothing is clamped or connected to power. Leave the Sabrent hub, both ST-LINKs, the relay Arduino (COM5) and the USB-CAN (COM6) connected so Claude Code can keep working. 0.3 A is a rest setting, not a test value.
3. FET part: settled, you confirmed STL220N6F7 (D-KB-2026-11-01-06). Nothing to read.

## Session A: scope session, no clamp (board 2, supply 22 V, limit 1 A; image master 5831c44)
Order matters; stop at the first stop rule.
1. **-10 gate nodes, at rest, then at 20 rad/s.** High side: isolated or HV differential probe (100 MHz or more, +-30 V differential, 100 V common mode, CMRR 60 dB at 100 MHz) measured gate pin to switch node, after the 33 ohm. Low side: 10x passive with a spring ground. Scope at least 1 GS/s, record at least 50 us with pre-trigger. Pass: dead time 0.85 to 1.15 us (50 % to 50 %), no overlap (both Vgs above 2 V), DAMPING low-side gate dip at most 13.5 us, no high-side gate above 2 V Vgs ever. Abort on the first overlap. (D-KB-2026-11-01-03)
2. **-09 bus peak, single-shot at the board bus terminals, during power cuts at 30, then 40, then 50 rad/s (3 trials each).** Scope peak, not the ADC. Stop and review at 25.6 V or more. No step-up at 26.0 V or more. Never above 28.5 V. 40 rad/s needs the 30 rad/s worst peak below about 24.6 V equivalent, 50 needs the 40 peak at or below 24.6 V. 72 rad/s is not run now (needs -10 pass and a 50 rad/s peak at or below 24.0 V). (D-KB-2026-11-01-03)
3. **-03 IR check: dropped** (no thermal testing, D-KB-2026-11-02-13). The 30 s CAN-short pass stands; the 60 s step is not run.
4. **AS5600 shaft:** the 2026-10-21 record says the magnet is on the rotor shaft. Confirm only if it is easy to see.

## Session B: -01 Jetson smoke (when the Jetson and its CAN interface are at the bench)
Low priority. Nothing else waits on it.

## Session C: -11 clamped soak: DROPPED (D-KB-2026-11-02-13, its only purpose was temperature data)
Nothing to prepare: no clamp fixture, no winding thermocouple.

## Not yet
-12 (clamped stall trip) stays held and is kept only as a time-capped exception (see the stop plan "Time budget and touch check"); -09 at 72 rad/s stays held.

## Stop plan safety items (D-KB-2026-11-01-18; plan `bench_test_plan_2026-11-01_stop_current_ramp.md` Rev 2)
- Every loaded run: hand on the supply switch, eye protection, hands and clothing clear of the output flange and tab. Cut power on any crack or tick, any visible tab motion in a dwell or an abort message. Do not re-power after an abort until the parts are inspected and the Chief Engineer has made a dated entry.
- With power off, before S3 and after S4: rock the output by hand to feel new play; look at the tab root, output pin holes and brass inserts for cracks or whitening; note it. At each pause press the clamp, fixture and tab by hand, check the clamp bolts, and say "nothing moved" (no witness marks).
- Before -01: answer the build question (L8); have the photo of the fixture and gearbox on file (done, `Sources/Owner_Photos/`). No witness marks, no labelled ends, no thermocouples.

## Order change (D-KB-2026-11-01-19)
Session A (-10, -09) spins the rotor at 20 to 50 rad/s, which cannot happen with the gearbox coupled to a 90 degree stop (3.75 rotor turns of travel), so it needs the rotor free of the gearbox. Rev 8: Session B (free travel, -00) may run FIRST because OB-28 runs in coupled form; Session A is then needed before -01 and rung c only. The free-travel test T-2026-11-01-00 (hand-map the two stop ends with light force while the board is powered and DISABLED; ends are named low end and high end, no CW / CCW labels), then the stop tests -01 onward as released by the Chief Engineer.

## After a fault (D-KB-2026-11-02-02)
If the board shows error 0x40 (host-stream watchdog) or reboots, it needs a power cycle. That resets the SWD current limit to 5 A and invalidates the hand-mapped stop ends. Do not restart on your own: cut power, inspect, remap the ends by hand, and wait for the Chief Engineer's dated entry. The free-travel test uses POSITION mode only; for OB-28 the gearbox must be uncoupled so the rotor is free.

## Session plan (D-KB-2026-11-02-04): A uncoupled, B coupled, C stop tests
A: photo and paint-pen clocking marks on the coupling (reassembly alignment only), uncouple, supply 22 V / 1 A, hand on supply. You run -10 and the -09 captures at 30, 40, 50 rad/s (stop at 26.0 V); no IR check, no thermocouple; at the end SAFE TO POWER DOWN first, then supply to 0.3 A, off by hand, reassemble to the marks.
B (coupled): fresh hand map with LIGHT force (no hitting the ends), place the output at mid-travel for the breakaway pulses and step away, then the free-travel stages with your hand on the supply.
C: stop tests -01 onward only after the Chief Engineer's dated entry.

## Adapter screws (D-KB-2026-11-02-07)
The adapter is held by six screws. With power off, before S3 and after S4 (and after any abort): check each screw by hand for loosening and look at the adapter body near the screws for cracks. A paint-pen line across each screw head and the adapter lets you see any turning at a glance.

## Shutdown order (Chief Engineer review point, D-KB-2026-11-02-09)
Lower the supply limit to 0.3 A and switch off by hand only after the board prints SAFE TO POWER DOWN or Claude Code confirms it is quiescent: cutting power during a config store can leave the page erased (D-FW-2026-10-28-12). If the line is not printed, wait and ask Claude Code; do not cut power mid-store. A "Session A checklist (draft)" with Claude Code's 12 steps will be added here for Chief Engineer review (OB-35).

## Session checklist (approved with edits, D-KB-2026-11-02-11)
Read `session_checklist_2026-11-02.md` before Session A and B. Emergency override: on smoke, smell, a crack, tick or grinding, a runaway or repeated aborts, cut the supply at once; no waiting for SAFE TO POWER DOWN; do not re-power, tell Claude Code, inspect. Normal shutdown: lower the limit to 0.3 A and switch off only after Claude Code prints SAFE TO POWER DOWN. No second hand map after the breakaway ladder; the start check replaces it. -10 at 20 rad/s and -09 at 30 to 50 rad/s use a 0.8 A limit.
