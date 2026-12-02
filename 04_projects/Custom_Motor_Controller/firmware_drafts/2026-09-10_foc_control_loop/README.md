# FOC control loop draft — 2026-09-10

## Status: SUPERSEDED as of 2026-09-11. A fully-integrated FOC implementation is already
committed to the real firmware repo's `Core/Src/` (fs/20 current-loop bandwidth, 5A current-limit,
plus a flux-angle/encoder-offset calibration sequence and override modes — none of which this
draft attempted, see "What is deliberately NOT here" below). That integrated version is now
authoritative; see decisions.md D-2026-09-11-01 and open_gaps.md's matching 2026-09-11 entry
(the integrated version's exact rationale is still unverified by CKE — this session cannot reach
`Core/Src/` directly). **This folder's code is not the live implementation any more.** It remains
here for `design_notes.md`'s derivation methodology (bandwidth/pole-zero-cancellation gain
calculation, and a real back-EMF decoupling bug found and fixed via closed-loop simulation) —
both still relevant even though the shipped numeric values now differ.

### Original draft status (superseded, kept for context)
DRAFT. Not compiled against real HAL/CMSIS headers, not integrated into the firmware
git repository, not bench-tested. Syntax-checked (`gcc -fsyntax-only -std=c11 -Wall -Wextra
-Wpedantic`, zero warnings) and closed-loop-simulated against a standard d-q RL plant model (see
`test_current_loop_sim.c`/`test_current_loop_sim2.c`) — this is stronger design-time verification
than a syntax check alone, but it is still not a substitute for bench validation of the real
plant/hardware.

Written by the Motor Controls Engineer role, 2026-09-10, against the interface handed off in this
session's task: `MotorHAL_getFeedback(MotorHAL_Feedback*)` / `MotorHAL_setPhaseDuty(float,float,
float)`. This session is not connected to the actual firmware git repository
(`<FW_REPO_ROOT>`) — same limitation already on file for
the CAN-dispatch draft next to this one (`../2026-09-07_can_dispatch/README.md`,
decisions.md D-2026-09-07-22). These files live here, in the knowledge library, for hand-off.

**Start with `design_notes.md`** — the full engineering write-up (derivation, evidence, a real
bug found and fixed via simulation, confidence scores, risks, unknowns, next actions, per
Charter Sections 18/19).

## What's in this folder

- **design_notes.md** — full design write-up. Read this first.
- **foc_math.h** — Clarke/Park/inverse-Park/inverse-Clarke + SVPWM-equivalent duty conversion.
- **motor_profile.h** — motor plant parameters (BHL-sourced stand-in, see file header) and the
  conservative current-limit placeholder.
- **current_controller.h/.c** — Id/Iq PI current loop, decoupling feedforward, anti-windup,
  voltage limiting.
- **motion_controller.h/.c** — cascaded velocity/position loops, including a full MODE_VELOCITY
  implementation (BHL's own reference header marks this mode as an unimplemented TODO).
- **motor_control.h/.c** — top-level orchestrator: HAL interface, mode dispatch, electrical-
  angle-derived velocity/relative-position estimation (see design_notes.md Section 5's HAL
  coordination note for a proposed `MotorHAL_Feedback` extension).
- **test_current_loop_sim.c / test_current_loop_sim2.c** — design-time closed-loop simulation
  (not part of the delivered firmware). Build/run:
  ```
  gcc -O2 -std=c11 -Wall -Wextra -o test_current_loop_sim  test_current_loop_sim.c  current_controller.c -lm && ./test_current_loop_sim
  gcc -O2 -std=c11 -Wall -Wextra -o test_current_loop_sim2 test_current_loop_sim2.c current_controller.c -lm && ./test_current_loop_sim2
  ```

## What is deliberately NOT here, and why

See design_notes.md Section 11 for the full list (flux-angle calibration sequence, mode/fault
state machine, field weakening, CAN parameter wiring, real-repo integration) — not attempted
because each is either a different role's mandate, a genuinely open design decision elsewhere in
this project (Section 5 Item 4, still partially open), or outside this task's requested scope.

## Before this touches real hardware

1. Resolve the two coordination/knowledge items design_notes.md raises: the `MotorHAL_Feedback`
   extension (Section 5) with the Embedded Firmware Engineer, and KGR-20260910-01 (rotor/load
   inertia) with the CKE.
2. Bench sign-convention check (design_notes.md Section 4) before any closed-loop motion test.
3. Move these files into the real firmware repo and get them compiling against the actual
   CubeMX-generated project (this session couldn't reach that repo).
4. Bench thermal test to close KGR-20260830-01 before raising the current limit placeholder.
5. Manual step-response tuning of the velocity/position placeholder gains, starting gentle.
6. Full review against decisions.md D-2026-09-10-05 (this work's log entry) and this README —
   not a substitute for reading design_notes.md in full.
7. No amount of simulation or code review substitutes for bench validation. Nothing here should
   be flashed to a board that can spin a motor without it.
