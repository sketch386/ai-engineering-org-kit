/*
 * motor_profile.h
 *
 * Motor plant-parameter placeholder for the Custom Motor Controller current-loop design.
 *
 * SOURCE AND CONFIDENCE, READ BEFORE CHANGING:
 * These R/L/Kt/pole-pair values are copied from Sources/Web/BHL/Recoil/motor_profiles.h's
 * MOTORPROFILE_MAD_M6C12_150KV block (the only motor profile left active/uncommented in BHL's
 * shipped firmware config). They are used here as a STAND-IN for this board's actual target
 * motor, per KGR-20260830-01's Owner-directed estimate (decisions.md D-2026-09-07-04): the MAD
 * M6C12 150KV is "the only motor profile left active/uncommented in BHL's own firmware config --
 * best available evidence for 'which motor,' not a confirmed match to this board's specific
 * joint." KGR-20260830-01 itself remains OPEN/EXPERIMENTAL (not a bench-verified spec for THIS
 * board's actual motor).
 *
 * Confidence: Moderate that these are approximately correct for the intended actuator (motor
 * family/winding plausibly shared with BHL's own build); Low-Moderate that they are exact for
 * this specific board's motor (no direct datasheet or bench measurement on file for phase
 * resistance/inductance of this project's own motor). DO NOT treat MOTOR_PHASE_RESISTANCE /
 * MOTOR_PHASE_INDUCTANCE below as validated -- they set the current-loop PI gains
 * (current_controller.c), which is exactly the kind of "gain from unverified plant parameter"
 * the Motor Controls Engineer role's charter (01_roles/Motor_Controls_Engineer.md) warns against
 * guessing. Recommend bench identification (locked-rotor R measurement, or a current-step L
 * measurement) once hardware exists, per design_notes.md's Verification section.
 */
#ifndef INC_MOTOR_PROFILE_H_
#define INC_MOTOR_PROFILE_H_

/* MAD M6C12 150KV -- Sources/Web/BHL/Recoil/motor_profiles.h, active #ifdef block. */
#define MOTOR_POLE_PAIRS            14
#define MOTOR_TORQUE_CONSTANT       0.08958f    /* N*m/A (Kt), BHL convention: torque = Kt * i_q */
#define MOTOR_PHASE_RESISTANCE      0.1379327499999995f  /* ohm, per phase */
#define MOTOR_PHASE_INDUCTANCE      3.039166666666666668e-05f /* H, per phase (synchronous-frame,
                                                                  assumes low saliency / Ld == Lq,
                                                                  matching BHL's single-L-constant
                                                                  motor profile -- not separately
                                                                  confirmed for this motor) */
#define MOTOR_CALIBRATION_CURRENT  5.f           /* A, BHL's flux-offset calibration injection
                                                     current for this same profile -- referenced
                                                     for context only; this design does not
                                                     implement the calibration sequence itself
                                                     (out of the requested scope, see
                                                     design_notes.md "Explicitly not designed") */

/* KGR-20260830-01 (OPEN, EXPERIMENTAL): ~10-15A continuous / ~25-35A peak per phase, this same
 * motor profile, decisions.md D-2026-09-07-04. CURRENT_LIMIT_PLACEHOLDER_A below is intentionally
 * set BELOW this estimate's continuous figure for a first-power-up safety margin -- see
 * design_notes.md "Current limit placeholder" for the full rationale. NOT a final value. */
#define CURRENT_LIMIT_PLACEHOLDER_A 8.0f   /* A, per-phase (i_d/i_q vector magnitude limit) --
                                               PLACEHOLDER, raise only after KGR-20260830-01
                                               closes via bench thermal test, and never above the
                                               hardware ceiling in that KGR (~20-32A). */

#endif /* INC_MOTOR_PROFILE_H_ */
