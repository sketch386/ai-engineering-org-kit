# FOC Control Loop Design — Custom Motor Controller (STM32G431CBU6)

Filed by: Motor Controls Engineer role, 2026-09-10.
Scope: current/velocity/position control loops and commutation math, against the
`MotorHAL_getFeedback` / `MotorHAL_setPhaseDuty` interface handed off for this design pass.
Companion files: `foc_math.h`, `motor_profile.h`, `current_controller.h/.c`,
`motion_controller.h/.c`, `motor_control.h/.c`, `test_current_loop_sim.c`,
`test_current_loop_sim2.c`. Per `firmware_design_kickoff.md`'s and this project's
`claude_code_setup/CLAUDE.md`'s clean-sheet framing, none of this is a port of
`Sources/Web/BHL/Recoil/{foc_math.h, current_controller.h, position_controller.h}` — those
headers were read for architectural/naming reference only (Clarke/Park/SVPWM are generic
control-theory terms; struct field names are kept BHL-compatible for CAN Parameter-table
wire-compatibility, per decisions.md D-2026-09-03-05/D-2026-09-07-15..19).

## 1. Problem

Design and implement the FOC current, velocity, and position control loops and commutation math
for this board, against the given HAL interface, coordinating with the Embedded Firmware Engineer
on the interface rather than writing driver code. Two hardware facts constrain this design: the
target motor's current rating is still only an EXPERIMENTAL estimate (KGR-20260830-01, OPEN), and
this board's loop rates (10 kHz current / 2 kHz position) are stated in
`firmware_design_kickoff.md` Section 4 as the reference firmware's numbers only, not yet
independently validated for this board's actual switching devices and motor.

## 2. Recommendation (summary)

Adopt a standard cascaded FOC architecture — current loop (PI on i_d/i_q, innermost) → velocity
loop (PI) → position loop (P/PI, outermost) — implemented fresh (not ported) against the given
HAL. Current-loop gains are *calculated* from this board's sourced motor parameters via a
standard bandwidth/pole-zero-cancellation method (Section 3). Velocity/position gains are
*placeholders* for manual bench tuning — the plant inertia needed to calculate them analytically
does not exist anywhere in this project's knowledge base (Section 6, new KGR filed). The current
limit is a conservative placeholder pending KGR-20260830-01. One real design bug was found and
fixed via design-time simulation before being written up here (Section 4.3) — included for
transparency, not because reviewers are expected to re-derive it themselves.

## 3. Current loop — design and evidence

### 3.1 Architecture
`MotorControl_update()` (motor_control.c) reads `MotorHAL_getFeedback()` once per tick, runs
`FOC_clarkeTransform` → `FOC_parkTransform` (using `theta_e` directly, sin/cos computed once) to
get `i_d_measured`/`i_q_measured`, runs a PI-with-decoupling current loop
(`current_controller.c`), then `FOC_invParkTransform` → `FOC_invClarke` → `FOC_voltagesToDuty`
(`foc_math.h`) to produce the three duty cycles passed to `MotorHAL_setPhaseDuty`. `i_d_target`
is held at 0 (MTPA-simplified control for an assumed non-salient/low-saliency SPMSM — standard
simplification, Tier 3; BHL's own single-inductance motor-profile constant implies the same
assumption). No field-weakening is implemented — see Section 4.4's base-speed finding for why
this may need revisiting.

### 3.2 Gain derivation (bandwidth-based pole-zero cancellation)
Plant per axis (after decoupling removes the cross terms): `L*di/dt = -R*i + v`, i.e.
`I(s)/V(s) = 1/(Ls+R)`. A PI controller `C(s) = Kp + Ki/s` with `Ki/Kp = R/L` cancels the plant
pole exactly, leaving a first-order closed loop with bandwidth `wc = Kp/L` (rad/s). Therefore:

```
Kp = wc * L
Ki = wc * R
```

This is a standard, established PMSM current-loop design technique (Tier 3, Charter Section 10 —
computed here from this board's own values, not looked up from an external table).

**Evidence tier for R/L/Kt/pole-pairs:** `motor_profile.h` copies these from
`Sources/Web/BHL/Recoil/motor_profiles.h`'s `MOTORPROFILE_MAD_M6C12_150KV` block — "the only
motor profile left active/uncommented in BHL's own firmware config," per KGR-20260830-01's
Owner-directed estimate (decisions.md D-2026-09-07-04). **Confidence: Moderate** that this is
approximately this board's real motor; **Low-Moderate** that the exact numbers are correct for
this specific unit (no bench identification on file).

**Bandwidth choice:** `wc = 2*pi*(fs/10)`, i.e. closed-loop bandwidth = fs/10 = 1000 Hz at this
board's currently-configured `fs` = 10 kHz (the TIM1/ADC-injected-conversion rate already applied
in this project's CubeMX project, decisions.md D-2026-09-07-14 — a hardware fact for this board,
not merely a reference-firmware assumption, though the underlying *choice* of 10 kHz itself is
still flagged in `firmware_design_kickoff.md` Section 4/11 as unvalidated against this board's
actual switching devices/motor). fs/10 is a common rule-of-thumb ceiling for a discrete current
loop with one sample of computational/PWM delay (Tier 3 rule of thumb, not derived from this
project's own data); fs/6 would be more aggressive, fs/20 more conservative. Implemented as
`CURRENT_LOOP_BANDWIDTH_DIVISOR` in `current_controller.c` so it is a one-constant tuning knob,
not buried in the gain formula.

**Computed result** (`test_current_loop_sim.c` prints this from the actual code, not a
side-calculation): `Kp = 0.1910 V/A`, `Ki = 866.7 V/(A*s)` — bandwidth 1000 Hz. For comparison,
fs/6 gives `Kp=0.318, Ki=1444`; fs/20 gives `Kp=0.0955, Ki=433`.

**Flagged discrepancy, not silently resolved:** `03_knowledge/controls/FOC_Current_Loop_BHL.md`
(promoted knowledge citing BHL's official docs) paraphrases BHL's design rule as "discrete
series-form kp' = 2*pi*f_sample*L, ki' = R/L". Taken completely literally, `kp = 2*pi*fs*L` sets
closed-loop bandwidth equal to the *full sample rate*, with zero phase margin against a one-sample
delay (would not be stable), and `ki = R/L` is dimensionally a ratio (1/s), not a Ki (V/(A·s)) —
consistent with it actually meaning "Ki/Kp = R/L" (this design's ratio) rather than a standalone
Ki. This looks like an imprecise paraphrase in that knowledge note (not necessarily a fault of the
underlying BHL source, which was not re-read for this exact wording this session), not a directly
usable formula. This design uses the dimensionally-consistent standard derivation above instead,
with bandwidth as an explicit, separately-justified choice. **Confidence: High** that the
derivation used here is correct; **Low** confidence in the knowledge-base note's literal wording.

### 3.3 Decoupling feedforward — a bug found and fixed by design-time simulation
The current loop includes the standard PMSM cross-coupling/back-EMF feedforward:
`v_d_ff = -we*L*iq`, `v_q_ff = we*L*id + we*lambda_pm`, where `we` is electrical angular velocity
and `lambda_pm` is the permanent-magnet flux linkage.

The first version of this file computed `v_q_ff = we * Kt` directly (`Kt` = `MOTOR_TORQUE_CONSTANT`,
the same constant used for `torque = Kt*iq`). **This is wrong.** `Kt` as used here already has the
`(3/2)*pole_pairs` scaling folded in (`torque = (3/2)*p*lambda_pm*iq = Kt*iq`, standard for a
lumped torque constant in an amplitude-invariant Clarke/Park frame). Recovering `lambda_pm`
requires undoing that scaling: `lambda_pm = Kt / ((3/2)*p) = (2/(3*p)) * Kt`. For this motor
(p=14), the missing factor is `3*p/2 = 21`.

This was caught, not by inspection, but by running `test_current_loop_sim.c` (a closed-loop
simulation against a standard d-q RL plant model, round-tripped through the actual
Clarke/Park/inverse-Park/inverse-Clarke code the controller runs): with the wrong factor, a 5A
`i_q` step command at a modest test speed (300 rad/s electrical) drove the simulated current to
**-101.7A** and left the loop permanently voltage-saturated — a 21x-too-large feedforward voltage
that swamped the entire PI loop. After applying the `2/(3*p)` correction, the same test converges
cleanly: `i_q` settles to 5.000A within ~0.8ms (theoretical first-order estimate for this
bandwidth: ~0.62ms), `i_d` stays at 0, no saturation. See `test_current_loop_sim.c` output,
reproduced in Section 7 (Verification).

**Confidence:** High that the corrected `2/(3*p)` scale factor is right (Tier 3, re-derivable from
airgap power balance, `(3/2)*we*lambda_pm*iq = torque*wm`, shown in `current_controller.c`'s
inline comment). **Not** Tier 1/2-confirmed against BHL's own implementation — BHL's actual
`current_controller.c` (which would show whatever decoupling, if any, the reference firmware
implements) was never supplied to this project, only its header. `decoupling_enabled` is exposed
as a per-instance runtime flag (default ON) specifically so this can be switched off at bring-up
without a firmware rebuild if bench behavior disagrees with the idealized sinusoidal-PMSM model
this derivation assumes.

### 3.4 Voltage limiting and anti-windup
`(v_d, v_q)` is clamped to a circle of radius `Vbus/sqrt(3)` (the standard linear, non-
overmodulated SVPWM range for a two-level three-phase inverter, Tier 3 — matches the min-max
modulation in `FOC_voltagesToDuty`), preserving the commanded angle. Anti-windup is a simple
conditional-integration scheme: if last tick's voltage command saturated, this tick's integrators
are frozen rather than continuing to accumulate. A more precise back-calculation anti-windup is
possible future work; this is the simplest scheme that is still effective and easy to audit,
appropriate for a first design pass (Tier 3, standard practice).

### 3.5 Current limit — conservative placeholder
`CURRENT_LIMIT_PLACEHOLDER_A = 8.0 A` (`motor_profile.h`), clamped as a vector magnitude on
`(i_d_target, i_q_target)` before the PI law runs (`current_controller.c`). This is deliberately
**below** KGR-20260830-01's EXPERIMENTAL continuous-current estimate (~10-15A) to leave margin for
a first power-up, and well below the hardware ceiling in that KGR (shunt/MOSFET thermal margin,
~20-32A band). **Not final** — raise only after KGR-20260830-01 closes via the recommended bench
thermal test, and never above the hardware ceiling regardless of what that test shows.

## 4. Commutation math (`foc_math.h`)

Clarke (amplitude-invariant, balanced-3-phase assumption), Park, inverse Park, and inverse Clarke
are implemented as the standard textbook transforms (Tier 3) — see inline doc comments for the
exact sign convention chosen (d-axis aligned with rotor flux, q leading d by +90 electrical
degrees). **Sign-convention risk, explicitly flagged:** whether this convention yields positive
measured torque for positive commanded `i_q` on this specific board depends on the
encoder-to-`theta_e` mapping (phase order, counting direction) that the Embedded Firmware
Engineer's `theta_e` computation implements — not verifiable without hardware. Recommend a
bench check early in bring-up (command a small positive `i_q` at standstill, verify the shaft
turns the expected direction, matching BHL's own flux-offset calibration concept of an empirical
alignment check) before trusting closed-loop torque direction.

SVPWM is implemented via min-max ("third-harmonic injection") centering (`FOC_voltagesToDuty`),
the standard technique that reproduces true space-vector modulation's output for a two-level
inverter without an explicit sector lookup (Tier 3, well-documented equivalence), extending the
usable linear range from `Vbus/2` (naive sine-only) to `Vbus/sqrt(3)`.

**Deliberate architectural choice vs. BHL:** BHL's `FOC_invClarkSVPWM` signature produces raw
phase *voltages* only (no `v_bus` parameter); a separate `PowerStage` layer converts to duty using
the bus voltage read at runtime. This design keeps that same separation (`FOC_invClarke` for
voltages, `FOC_voltagesToDuty` for the bus-voltage-dependent duty conversion) even though the
given `MotorHAL_setPhaseDuty(duty_a, duty_b, duty_c)` interface takes duty directly and there is
no equivalent of BHL's separate `PowerStage_setOutputVoltage` — the split is kept for the same
separation-of-concerns reason (commutation math vs. hardware voltage scaling), not because the
interface requires it.

## 5. Velocity and position estimation from `theta_e` — HAL coordination item

The given interface exposes only the electrical angle. `motor_control.c`'s
`MotorControl_estimateMotion()` derives both velocity and a *relative* mechanical position from
it in software:

- **Velocity:** wrap-aware finite difference of `theta_e` (`FOC_wrapToPi`), divided by
  `MOTOR_POLE_PAIRS`, EMA-filtered (mirrors the purpose of BHL's `Encoder.velocity_filter_alpha` /
  `PARAM_ENCODER_VELOCITY_FILTER_ALPHA` — same technique, different input signal, since that is
  what this HAL provides).
- **Position:** continuous unwrap-and-accumulate of `theta_e` deltas, divided by pole pairs.

**Safety margin for the wrap-aware diff:** at this motor's estimated max mechanical speed —
150 KV × 25.2V pack-max ≈ 3780 RPM unloaded (a naive upper bound; Section 6's base-speed finding
shows the *current-controllable* speed is materially lower) — one 10 kHz tick covers ≈0.55 rad
electrical, about 5.7x under the π-rad ambiguity limit of a wrap-aware diff. Comfortable margin
even using the naive (too-high) unloaded-speed bound.

**Limitation, explicitly flagged:** this reconstructed position is relative to wherever `theta_e`
was when the estimator was (re)initialized — not an absolute, power-cycle-surviving joint angle,
and it can drift out of sync with the true joint angle if `theta_e`'s own reference ever changes
discontinuously (e.g. a flux-offset recalibration mid-session). This is not a regression relative
to BHL — BHL's own `Encoder` module (`position`, `n_rotations` fields) has the same fundamental
power-cycle-reset limitation absent external absolute-homing logic not present in any file this
project has — but it is a real limitation worth fixing properly.

**Recommended fix — coordination item for the Embedded Firmware Engineer** (not implemented here,
per this role's charter: "coordinate... rather than writing driver code"): extend
`MotorHAL_Feedback` with an explicit unwrapped mechanical position (and ideally a
directly-sensor-derived velocity) field, e.g. `float theta_m; float omega_m;`, populated from the
AS5600L's raw angle + rotation counting at the I2C update rate — mirroring the fields BHL's own
`Encoder` struct already carries. Per the 2026-09-10 standing instruction (decisions.md
D-2026-09-10-04, "check BHL first... adopt and log with a citation"): BHL *does* define an answer
here (its `Encoder` abstraction), so this is "adopt BHL's pattern and hand off," not an
unresolved question for the Owner. Until this lands, the software estimate above is used as a
functional stand-in — Moderate confidence, not a blocking gap (current/velocity control both work
correctly with it; only power-cycle-persistent absolute position is affected, and this design
does not yet implement any absolute homing sequence regardless).

## 6. Velocity and position loops (`motion_controller.c`)

Fully cascaded: position error (P+I, output clamped to `velocity_limit`) → velocity setpoint;
velocity error (P+I, output clamped to `torque_limit`) → torque setpoint; `torque_setpoint / Kt`
→ `i_q_target` (Section 3.1). Anti-windup: same conditional-integration scheme as the current
loop.

**Deliberate improvement over BHL, with citation:** BHL's own `position_controller.h` docstring
states, verbatim (direct read, Tier 1): *"If mode is MODE_VELOCITY (not implemented in this
function): TODO: Implement velocity control loop."* BHL's shipped reference therefore has no
working velocity-mode implementation to adopt for that mode — `MotionController_update()` here
implements it fully, completing a gap BHL itself left open, consistent with this project's
established pattern of flagging and adopting improvements where BHL's own source has a real,
cited gap (decisions.md D-2026-09-07-15..19 precedent).

### 6.1 Velocity/position loop gains — genuine knowledge gap, KGR filed
Unlike the current loop, these gains **cannot be calculated** from anything currently in this
project's knowledge base: computing a bandwidth-matched P/PI design for the velocity loop needs
the reflected rotor+load inertia (and ideally viscous/Coulomb friction) of the actual actuator —
motor_profile.h has only electrical parameters (R, L, Kt, pole pairs), and no inertia value
appears anywhere in `03_knowledge/`, `04_projects/Custom_Motor_Controller/`, or the BHL reference
material reviewed for this design. This is squarely the kind of "plant parameter" the Motor
Controls Engineer role's own charter (`01_roles/Motor_Controls_Engineer.md`) says not to guess.

**Filed KGR-20260910-01** (Section 8 / `00_company/kgrs/KGR-20260910-01.md`) requesting rotor and
reflected-load inertia. Until it closes, `motion_controller.c` ships with small, explicitly-
labeled placeholder gains (`position_kp=5.0 (rad/s)/rad`, `position_ki=0`, `velocity_kp=0.05
Nm/(rad/s)`, `velocity_ki=0.5 Nm/rad`) intended only as a safe starting point for manual bench
step-response tuning (increase gradually, back off at the first sign of oscillation — standard
commissioning practice, Tier 3), not a calculated design. **Confidence: Low** on these specific
numbers being good for any real actuator; they are deliberately gentle so a first bench test does
not oscillate or overshoot badly.

`position_limit_lower/upper` default to a effectively-unbounded range (±1e6 rad) because no joint
travel-limit data is on file either — **the caller/Owner must set real limits before commanding
MODE_POSITION on hardware that can hit a mechanical end stop.**

## 7. Verification

`test_current_loop_sim.c` and `test_current_loop_sim2.c` closed-loop-simulate the current
controller against a standard d-q RL plant model (Tier 3 model, not a substitute for bench
validation of the *real* plant), round-tripped through the actual `Clarke`/`Park`/`inverse-Park`/
`inverse-Clarke` code paths the controller uses (not a d-q-only shortcut). All three files
(`current_controller.c`, `motion_controller.c`, `motor_control.c`) compile cleanly —
`gcc -fsyntax-only -std=c11 -Wall -Wextra -Wpedantic`, zero warnings — matching and exceeding this
project's existing draft-verification bar (decisions.md D-2026-09-07-22 used a hand-written HAL
stub; this design's `MotorHAL` struct is simple enough to need no stub at all).

Results (abridged; full output reproducible by building and running the two test files):

- **Nominal step (5A i_q target, 300 rad/s electrical, 22.2V bus):** converges to i_q=5.0000A,
  i_d=0.0000A, ~0.8ms 2%-settle time (theory: ~0.62ms for a 1000Hz-bandwidth 1st-order response —
  reasonable agreement given discretization). No saturation. This also caught and let us fix the
  decoupling-feedforward bug in Section 3.3.
- **Over-limit command (20A requested against 8A i_limit, same speed/voltage):** clamps cleanly to
  the 8A limit, holds there, no saturation, no instability.
- **Near-max electrical speed (2*pi*882 Hz ≈ this motor's estimated max electrical frequency,
  25.2V pack-max), 5A and 8A requests:** current does NOT track the positive target — it settles
  to a large *negative* value (~-48A simulated) with sustained voltage saturation. **This is
  correct physical behavior, not a bug**: see Section 7.1.

### 7.1 New finding: voltage-limited "base speed" is lower than the naive unloaded-speed estimate
At zero `i_d` (no field weakening, this design's current default), the mechanical speed at which
the required back-EMF alone consumes the entire linear-modulation voltage budget
(`Vbus/sqrt(3)`) is:

```
omega_e_base = (Vbus/sqrt(3)) / lambda_pm,   lambda_pm = (2/(3*p)) * Kt
```

At pack-max voltage (25.2V): **omega_e_base ≈ 3411 rad/s electrical ≈ 2326 RPM mechanical.** At
nominal pack voltage (22.2V): ≈2049 RPM. Both are **materially lower** than the naive
"unloaded speed = Kv × Vbus" estimate used in Section 5 (≈3780 RPM at 25.2V) — that naive estimate
doesn't account for the SVPWM linear-range headroom factor. Above this base speed, sustaining
positive torque current with `i_d=0` is not physically achievable on this bus voltage; the
simulated negative-current result in Scenarios 2/3 is exactly this voltage-limited-torque
condition, and the controller behaves as it should when asked to do something the available
voltage cannot support (drives toward the achievable current given the applied-voltage/back-EMF
deficit, rather than diverging or oscillating).

**This is not resolvable from anything on file** — whether ~2050-2330 RPM mechanical is inside or
outside this actuator's actual required operating envelope is not stated anywhere in this
project's knowledge base (no joint speed requirement document exists). Flagged as a design
consideration, not a defect: if the actuator needs sustained torque above this speed, field
weakening (a deliberately negative `i_d_target`, not implemented in this design) is the standard
mitigation (Tier 3) — explicitly out of scope for this pass; raise with Owner/Chief Engineer if
the actuator's target speed range turns out to exceed this figure.

## 8. Confidence summary (Charter Section 18)

- Current-loop control law (PI, pole-zero cancellation) and its bandwidth-based gain formula:
  **High (~85%)** — standard, well-established technique, simulation-verified against the actual
  code.
- Numeric R/L/Kt/pole-pair values used to compute those gains: **Moderate (~55%)** — sourced from
  BHL's firmware config for what is believed to be the same motor family, not bench-identified for
  this board's actual unit (KGR-20260830-01 still open).
- Decoupling feedforward, corrected `2/(3*p)` scale factor: **High (~80%)** on the factor itself
  (re-derivable from power balance); **Moderate (~50%)** on it matching this specific motor's real
  behavior (idealized sinusoidal back-EMF assumed, not confirmed against a real back-EMF
  waveform).
- Current limit placeholder (8A): **Moderate** as a conservative bring-up value; **explicitly not
  final**, gated on KGR-20260830-01.
- Commutation math (Clarke/Park/inverse-Park/SVPWM): **High (~85%)** on the transforms themselves
  (standard, simulation-exercised); **Low-Moderate (~40%)** on the sign convention matching this
  board's real encoder-to-`theta_e` wiring without a bench check.
- Velocity/position loop structure (cascaded P/PI, full MODE_VELOCITY implementation): **High
  (~80%)** on the architecture; **Low (~20%)** on the specific placeholder gain numbers, which are
  not calculated and are known to need bench tuning.
- Software-derived velocity/relative-position estimation from `theta_e`: **Moderate-High (~70%)**
  for velocity and within-session relative position; explicitly **not applicable** to absolute,
  power-cycle-persistent position (not attempted).

## 9. Risks

- Wrong sign convention (Section 4) could produce positive-current-negative-torque behavior at
  first power-up — mitigated by recommending a low-current, standstill direction check before any
  closed-loop motion test.
- Current limit placeholder, if raised carelessly before KGR-20260830-01 closes, could exceed
  actual thermal margin on the shunts/MOSFETs (see that KGR's own risk section).
- Velocity/position gains are unvalidated placeholders; naive aggressive manual tuning without a
  cautious bench procedure could produce oscillation or a runaway joint motion. Recommend starting
  at even lower gains than shipped here for the very first bench test, per standard commissioning
  practice.
- Position-loop travel limits default to effectively unbounded — commanding MODE_POSITION before
  the caller sets real `position_limit_lower/upper` risks a mechanical end-stop collision.
- Base-speed finding (Section 7.1) means this design will NOT sustain full commanded torque
  current above ≈2050-2330 RPM mechanical without field weakening (not implemented) — a real
  operating-envelope constraint if the actuator's actual duty cycle needs higher speed under load.

## 10. Unknowns / open items

1. **KGR-20260910-01** (new, this entry): rotor + reflected-load inertia — blocks calculated
   velocity/position gain design.
2. **HAL coordination item** (Section 5): recommend extending `MotorHAL_Feedback` with an
   unwrapped mechanical position (and ideally sensor-derived velocity) field, mirroring BHL's
   `Encoder` struct — for the Embedded Firmware Engineer to pick up, not a KGR (this is an
   interface/coordination question between two engineering roles, not a knowledge gap the CKE
   needs to research).
3. **KGR-20260830-01** (existing, OPEN): motor current rating — this design's current limit and
   the base-speed finding's practical relevance both depend on it.
4. Sign-convention verification (Section 4) — needs a bench check, not a KGR (answerable directly
   once hardware exists).
5. Whether this actuator's actual required speed range exceeds the ≈2050-2330 RPM base-speed
   finding (Section 7.1) — not answerable from anything on file; flag to Chief Engineer/Owner if
   relevant.

## 11. Explicitly NOT designed in this pass (out of the requested scope)

Matching this project's existing pattern of stating what a draft deliberately does not attempt
(`firmware_drafts/2026-09-07_can_dispatch/README.md`):
- Flux-angle/encoder-offset calibration sequence (BHL's `MotorController_setFluxAngle` /
  `MotorController_runCalibrationSequence` concept — referenced for context via
  `MOTOR_CALIBRATION_CURRENT` in `motor_profile.h`, not implemented).
- Mode state machine / safe-state transitions tying this module to `MODE_DISABLED`/`MODE_DAMPING`/
  fault handling (Section 5 Item 4 of `firmware_design_kickoff.md`, still partially OPEN per
  decisions.md D-2026-09-10-03).
- Field weakening / flux-weakening `i_d` injection (Section 7.1's mitigation, if needed).
- CAN SDO/PDO wiring of these controllers' parameters into the existing
  `firmware_drafts/2026-09-07_can_dispatch/` module (straightforward given the field-name
  compatibility maintained throughout, but not done here — different module's scope).
- Integration into the real firmware git repository — this session cannot reach it (same
  limitation noted in decisions.md D-2026-09-07-22 for the CAN-dispatch draft).

## 12. Next actions

1. CKE: log KGR-20260910-01 in the knowledge gap register; notify Verification & Test Engineer
   and Chief Engineer.
2. Embedded Firmware Engineer: review the `MotorHAL_Feedback` extension proposal (Section 5);
   confirm or counter-propose.
3. Owner/Chief Engineer: note the Section 7.1 base-speed finding against actual joint speed
   requirements once those exist.
4. Once hardware exists: bench sign-convention check (Section 4) before any closed-loop motion
   test; bench thermal test to close KGR-20260830-01; bench step-response tuning of
   velocity/position gains starting from this design's placeholders.
5. This module needs to be moved into the real firmware repository and reviewed against
   `Motor_Controls_Engineer.md`'s "coordinate on interfaces" mandate with the Embedded Firmware
   Engineer role before any code here is trusted on hardware that can spin a motor.
