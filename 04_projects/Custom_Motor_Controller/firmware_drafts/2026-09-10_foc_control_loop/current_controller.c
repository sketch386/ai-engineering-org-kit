/*
 * current_controller.c
 *
 * See current_controller.h and design_notes.md for full context, derivation, and citations.
 * DRAFT: written against the given MotorHAL interface only; not compiled against real
 * HAL/CMSIS headers, not bench-tested. Syntax-plausible C11, matching this project's existing
 * draft-quality bar (firmware_drafts/2026-09-07_can_dispatch/, decisions.md D-2026-09-07-22).
 */

#include <math.h>

#include "current_controller.h"
#include "foc_math.h"
#include "motor_profile.h"

/**
 * Gain derivation (bandwidth-based pole-zero cancellation, standard PMSM current-loop design,
 * Tier 3 per Charter Section 10 -- established control-engineering technique, computed here
 * from this board's own sourced R/L, not looked up from an external table):
 *
 *   Plant (per d/q axis, after decoupling removes the cross terms): L*di/dt = -R*i + v
 *     => I(s)/V(s) = 1 / (L*s + R)
 *   PI controller: C(s) = Kp + Ki/s
 *   Choosing Ki/Kp = R/L cancels the plant pole exactly, leaving a first-order closed loop with
 *   bandwidth wc = Kp/L (rad/s). Therefore:
 *     Kp = wc * L
 *     Ki = wc * R
 *
 *   Bandwidth choice: wc = 2*pi*(sample_freq_hz/10). fs/10 is a common rule-of-thumb ceiling for
 *   a discrete current loop with one sample of computation/PWM update delay, leaving phase
 *   margin against the sampling-induced phase lag (Tier 3 rule of thumb, NOT derived from this
 *   project's own data) -- fs/6 would be more aggressive (faster torque response, less phase
 *   margin), fs/20 more conservative. fs/10 is used here as a moderate first-pass default.
 *
 *   NOTE ON A DISCREPANCY: 03_knowledge/controls/FOC_Current_Loop_BHL.md (promoted knowledge,
 *   citing BHL's official docs) paraphrases BHL's own design rule as "discrete series-form
 *   kp' = 2*pi*f_sample*L, ki' = R/L". Taken completely literally, "kp = 2*pi*fs*L" would set the
 *   closed-loop bandwidth equal to the FULL sample rate (wc = 2*pi*fs), which has no phase margin
 *   whatsoever against a one-sample computational delay and would not be stable in practice; and
 *   "ki = R/L" is dimensionally a ratio (1/s), not a Ki (V/(A*s)), which is consistent with it
 *   actually meaning "Ki/Kp = R/L" (this design's Ki/Kp ratio, above) rather than "Ki = R/L"
 *   standalone. This looks like an imprecise paraphrase/transcription in that knowledge note
 *   (through no fault of the underlying BHL source, which was not re-read for this exact wording
 *   this session), not a usable literal formula. This file uses the dimensionally-consistent,
 *   standard derivation above instead, with the bandwidth as an explicit, separately-justified
 *   design choice -- flagged here rather than silently resolved, per Charter Section 20.
 *
 * PLANT PARAMETERS: R/L come from motor_profile.h, sourced from BHL's own firmware config for
 * the MAD M6C12 150KV motor -- Moderate confidence this is the actual motor on this board (see
 * motor_profile.h header comment and KGR-20260830-01). Gains computed here will need re-tuning
 * if a bench identification later shows different R/L.
 */
#define CURRENT_LOOP_BANDWIDTH_DIVISOR 10.f

/* Voltage-vector saturation limit as a fraction of v_bus: 1/sqrt(3) is the standard linear
 * (non-overmodulated) SVPWM limit for a two-level three-phase inverter (Tier 3, standard result,
 * consistent with the min-max modulation implemented in foc_math.h's FOC_voltagesToDuty). Kept
 * as a compile-time constant rather than the naive sine-only 0.5 limit so the full linear
 * modulation range is available. */
#define CURRENT_LOOP_VOLTAGE_LIMIT_FRACTION (1.f / 1.7320508f)

void CurrentController_init(CurrentController *controller, float sample_freq_hz) {
  float wc = FOC_TWO_PI * (sample_freq_hz / CURRENT_LOOP_BANDWIDTH_DIVISOR);

  controller->i_limit = CURRENT_LIMIT_PLACEHOLDER_A;
  controller->i_kp = wc * MOTOR_PHASE_INDUCTANCE;
  controller->i_ki = wc * MOTOR_PHASE_RESISTANCE;
  controller->decoupling_enabled = 1U;

  CurrentController_reset(controller);

  controller->i_a_measured = 0.f;
  controller->i_b_measured = 0.f;
  controller->i_c_measured = 0.f;
  controller->i_alpha_measured = 0.f;
  controller->i_beta_measured = 0.f;
  controller->i_d_measured = 0.f;
  controller->i_q_measured = 0.f;
  controller->voltage_saturated = 0U;
}

void CurrentController_reset(CurrentController *controller) {
  controller->i_d_target = 0.f;
  controller->i_q_target = 0.f;
  controller->i_d_setpoint = 0.f;
  controller->i_q_setpoint = 0.f;
  controller->i_d_integrator = 0.f;
  controller->i_q_integrator = 0.f;
  controller->v_d_setpoint = 0.f;
  controller->v_q_setpoint = 0.f;
  controller->v_alpha_setpoint = 0.f;
  controller->v_beta_setpoint = 0.f;
  controller->v_a_setpoint = 0.f;
  controller->v_b_setpoint = 0.f;
  controller->v_c_setpoint = 0.f;
  controller->voltage_saturated = 0U;
}

void CurrentController_update(CurrentController *controller,
                               float i_a, float i_b, float i_c,
                               float theta_e, float omega_e, float v_bus,
                               float dt) {
  float sin_theta = sinf(theta_e);
  float cos_theta = cosf(theta_e);

  controller->i_a_measured = i_a;
  controller->i_b_measured = i_b;
  controller->i_c_measured = i_c;

  FOC_clarkeTransform(i_a, i_b, i_c, &controller->i_alpha_measured, &controller->i_beta_measured);
  FOC_parkTransform(controller->i_alpha_measured, controller->i_beta_measured, sin_theta, cos_theta,
                     &controller->i_d_measured, &controller->i_q_measured);

  /* Hard current-vector clamp on the commanded targets, independent of and in addition to any
   * outer-loop (velocity/position) torque_limit clamping -- this is the last line of defense
   * against commanding more than CURRENT_LIMIT_PLACEHOLDER_A regardless of what called this
   * function. See motor_profile.h for why that placeholder is conservative, not final. */
  float i_mag = sqrtf(controller->i_d_target * controller->i_d_target
                       + controller->i_q_target * controller->i_q_target);
  if (i_mag > controller->i_limit && i_mag > 1e-6f) {
    float scale = controller->i_limit / i_mag;
    controller->i_d_setpoint = controller->i_d_target * scale;
    controller->i_q_setpoint = controller->i_q_target * scale;
  } else {
    controller->i_d_setpoint = controller->i_d_target;
    controller->i_q_setpoint = controller->i_q_target;
  }

  float e_d = controller->i_d_setpoint - controller->i_d_measured;
  float e_q = controller->i_q_setpoint - controller->i_q_measured;

  /* Conditional-integration anti-windup: only integrate further in the direction that would
   * reduce saturation. controller->voltage_saturated is set from the PREVIOUS tick's clamp
   * result -- one tick of lag on the anti-windup decision, acceptable at 10kHz (100us) relative
   * to the ~220us electrical time constant (motor_profile.h L/R) and standard practice for this
   * simple a scheme (Tier 3). A more precise back-calculation anti-windup is a possible future
   * refinement, not implemented here to keep this first pass simple and auditable. */
  if (!controller->voltage_saturated) {
    controller->i_d_integrator += e_d * controller->i_ki * dt;
    controller->i_q_integrator += e_q * controller->i_ki * dt;
  }

  float v_d = controller->i_kp * e_d + controller->i_d_integrator;
  float v_q = controller->i_kp * e_q + controller->i_q_integrator;

  /* Decoupling feedforward (cross-coupling + back-EMF), standard PMSM FOC technique (Tier 3):
   *   v_d_ff = -omega_e * L * i_q
   *   v_q_ff =  omega_e * L * i_d + omega_e * lambda_pm
   * where lambda_pm is the permanent-magnet flux linkage (Wb) in this amplitude-invariant d-q
   * frame (i_alpha = i_a, not power-invariant). MOTOR_TORQUE_CONSTANT (Kt) is defined here via
   * torque = Kt * i_q (BHL's convention, matching motor_profile.h) -- that Kt already has the
   * (3/2)*pole_pairs scaling folded in (standard for a lumped torque constant: torque =
   * (3/2)*p*lambda_pm*i_q = Kt*i_q), so recovering lambda_pm from Kt requires UNDOING that
   * folded-in scaling: lambda_pm = Kt / ((3/2)*p) = (2/(3*p)) * Kt.
   *
   * CAUGHT DURING DESIGN-TIME SIMULATION (see test_current_loop_sim.c, design_notes.md
   * "Verification"): an earlier version of this file used v_q_ff = omega_e * Kt directly
   * (omitting the 2/(3*p) factor), which is wrong by exactly 3*p/2 = 21x for this motor
   * (p=14) -- confirmed by comparing simulated back-EMF magnitude against the power-balance
   * derivation above. That version drove the simulated current loop into runaway saturation
   * (i_q diverged to over -100A against a 5A target). The corrected factor below was verified
   * in simulation to produce a stable, correctly-tracking closed loop -- see design_notes.md for
   * the before/after simulation results. Still Moderate confidence overall: the corrected SCALE
   * FACTOR is a standard, re-derivable power-balance result (Tier 3, high confidence in the
   * factor itself), but BHL's own current_controller.c (which would show whatever decoupling, if
   * any, the reference firmware actually implements) was never supplied to this project, so
   * there is no Tier 1/2 confirmation that this board's real motor's back-EMF behaves as this
   * idealized sinusoidal-PMSM model assumes. Flagged for bench sign/magnitude verification
   * (design_notes.md); can be disabled via decoupling_enabled without touching the base PI law
   * above if it still misbehaves on the bench. */
  if (controller->decoupling_enabled) {
    float lambda_pm = (2.f / (3.f * (float)MOTOR_POLE_PAIRS)) * MOTOR_TORQUE_CONSTANT;
    v_d -= omega_e * MOTOR_PHASE_INDUCTANCE * controller->i_q_measured;
    v_q += omega_e * MOTOR_PHASE_INDUCTANCE * controller->i_d_measured
           + omega_e * lambda_pm;
  }

  /* Circular voltage-vector clamp to the linear SVPWM range, preserving the v_d/v_q angle. A
   * more advanced "prioritize v_q" clamp (sacrifice d-axis voltage first, since i_d_target is
   * normally 0 for this non-salient-assumed motor) is a reasonable future refinement -- not
   * implemented here to keep the first pass simple. */
  float v_mag = sqrtf(v_d * v_d + v_q * v_q);
  float v_limit = CURRENT_LOOP_VOLTAGE_LIMIT_FRACTION * v_bus;
  if (v_mag > v_limit && v_mag > 1e-6f) {
    float scale = v_limit / v_mag;
    v_d *= scale;
    v_q *= scale;
    controller->voltage_saturated = 1U;
  } else {
    controller->voltage_saturated = 0U;
  }

  controller->v_d_setpoint = v_d;
  controller->v_q_setpoint = v_q;

  FOC_invParkTransform(v_d, v_q, sin_theta, cos_theta,
                        &controller->v_alpha_setpoint, &controller->v_beta_setpoint);
  FOC_invClarke(controller->v_alpha_setpoint, controller->v_beta_setpoint,
                &controller->v_a_setpoint, &controller->v_b_setpoint, &controller->v_c_setpoint);
}
