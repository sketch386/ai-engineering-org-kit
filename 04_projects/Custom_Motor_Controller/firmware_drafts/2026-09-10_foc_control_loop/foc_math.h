/*
 * foc_math.h
 *
 * Clean-sheet implementation for the Custom Motor Controller (STM32G431CBU6) project.
 * NOT a port of Sources/Web/BHL/Recoil/foc_math.h -- that file's declarations were read as
 * architectural/naming reference only (function names Clarke/Park/inverse-Park/SVPWM are
 * generic control-theory terms, not BHL-specific IP), per this project's clean-sheet framing
 * (04_projects/Custom_Motor_Controller/claude_code_setup/CLAUDE.md, decisions.md D-2026-09-01-08).
 * No implementation body (foc_math.c equivalent) for the reference firmware was ever supplied to
 * this project, so the transform math below is derived from standard, established FOC control
 * theory (Tier 3, per Charter Section 10) -- see design_notes.md for the full derivation,
 * sign-convention discussion, and confidence rationale.
 *
 * Author: Motor Controls Engineer role, 2026-09-10.
 */
#ifndef INC_FOC_MATH_H_
#define INC_FOC_MATH_H_

#include <math.h>

#ifdef __cplusplus
extern "C" {
#endif

#define FOC_PI            3.14159265358979323846f
#define FOC_TWO_PI         6.28318530717958647692f
#define FOC_SQRT3          1.73205080756887729353f
#define FOC_ONE_OVER_SQRT3 0.57735026918962576451f

static inline float FOC_clampf(float value, float lo, float hi) {
  if (value > hi) return hi;
  if (value < lo) return lo;
  return value;
}

/* Wrap an angle in radians to (-pi, pi]. Used on electrical-angle deltas so that a single
 * 10 kHz-tick difference can never be misinterpreted as a near-full-turn jump. See
 * design_notes.md "Velocity/position estimation from theta_e" for the margin analysis
 * (>=11x oversampling vs. one electrical revolution at this motor's estimated max speed). */
static inline float FOC_wrapToPi(float value) {
  value = fmodf(value + FOC_PI, FOC_TWO_PI);
  if (value < 0.f) value += FOC_TWO_PI;
  return value - FOC_PI;
}

/* Wrap an angle in radians to [0, 2*pi). Matches the convention MotorHAL_getFeedback's theta_e
 * is assumed to already use (mirrors BHL foc_math.h's wrapTo2Pi behavior/contract, cited for
 * convention only -- not reused code). */
static inline float FOC_wrapTo2Pi(float value) {
  value = fmodf(value, FOC_TWO_PI);
  return value >= 0.f ? value : (value + FOC_TWO_PI);
}

/**
 * Clarke transform (balanced three-phase assumption, i_a + i_b + i_c = 0).
 * Amplitude-invariant form (NOT power-invariant) -- matches the convention implied by
 * Sources/Web/BHL/Recoil/foc_math.h's FOC_clarkTransform signature (3 currents in Amps in,
 * 2 currents in Amps out, no scaling factor documented) and is the standard convention used
 * in essentially all hobby/industrial FOC references (Tier 3).
 */
static inline void FOC_clarkeTransform(float i_a, float i_b, float i_c,
                                        float *i_alpha, float *i_beta) {
  *i_alpha = i_a;
  *i_beta = (i_b - i_c) * FOC_ONE_OVER_SQRT3;
}

/**
 * Park transform: stationary alpha-beta frame -> rotor-synchronous d-q frame.
 * Convention: d-axis aligned with rotor flux, q-axis leading d by +90 electrical degrees.
 *   i_d =  i_alpha*cos(theta_e) + i_beta*sin(theta_e)
 *   i_q = -i_alpha*sin(theta_e) + i_beta*cos(theta_e)
 * This is a DESIGN CHOICE among two equally-common sign conventions in the literature (Tier 3);
 * whether it produces positive measured torque for positive commanded i_q on THIS board depends
 * on the encoder-to-electrical-angle mapping (phase order, pole-pair counting direction) set up
 * by the Embedded Firmware Engineer's theta_e computation -- not verifiable without hardware.
 * See design_notes.md "Sign convention risk" -- flag for bench check, not blocking.
 */
static inline void FOC_parkTransform(float i_alpha, float i_beta, float sin_theta, float cos_theta,
                                      float *i_d, float *i_q) {
  *i_d =  i_alpha * cos_theta + i_beta * sin_theta;
  *i_q = -i_alpha * sin_theta + i_beta * cos_theta;
}

/**
 * Inverse Park transform: rotor-synchronous d-q frame -> stationary alpha-beta frame.
 * Inverse of FOC_parkTransform above (same sign convention).
 */
static inline void FOC_invParkTransform(float v_d, float v_q, float sin_theta, float cos_theta,
                                         float *v_alpha, float *v_beta) {
  *v_alpha = v_d * cos_theta - v_q * sin_theta;
  *v_beta  = v_d * sin_theta + v_q * cos_theta;
}

/**
 * Inverse Clarke transform to raw (un-normalized) three-phase voltages, in the same units as
 * v_alpha/v_beta (Volts). Deliberately kept SEPARATE from bus-voltage normalization/duty
 * conversion (FOC_voltagesToDuty, below) -- mirrors BHL's own two-stage split (their
 * FOC_invClarkSVPWM produces phase voltages only; a separate PowerStage layer converts to timer
 * duty using the bus voltage read at runtime), which is a reasonable separation of concerns
 * (commutation math vs. hardware-voltage scaling) worth keeping even though this is a clean-sheet
 * implementation, not a port.
 */
static inline void FOC_invClarke(float v_alpha, float v_beta,
                                  float *v_a, float *v_b, float *v_c) {
  *v_a = v_alpha;
  *v_b = -0.5f * v_alpha + (FOC_SQRT3 * 0.5f) * v_beta;
  *v_c = -0.5f * v_alpha - (FOC_SQRT3 * 0.5f) * v_beta;
}

/**
 * Convert raw three-phase voltages (Volts, referenced to the inverter midpoint) into normalized
 * PWM duty cycles in [0, 1], via min-max ("third-harmonic injection") centering -- the standard
 * technique that reproduces standard space-vector modulation's output for a two-level three-phase
 * inverter without an explicit sector lookup (Tier 3, widely documented equivalence). Extends the
 * usable linear modulation range from the naive +/-Vbus/2 sine-only limit
 * (|v| <= Vbus/2, modulation index ~0.577) to the full SVPWM linear range
 * (|v| <= Vbus/sqrt(3), modulation index ~0.667) -- see design_notes.md for the derivation.
 *
 * @param v_bus  Measured bus voltage (V), from MotorHAL_Feedback.v_bus. Must be > a small
 *               floor value (guarded internally) to avoid divide-by-zero/huge duty swings if
 *               called before the bus is energized.
 */
static inline void FOC_voltagesToDuty(float v_a, float v_b, float v_c, float v_bus,
                                       float *duty_a, float *duty_b, float *duty_c) {
  float v_min = v_a;
  float v_max = v_a;
  if (v_b < v_min) v_min = v_b;
  if (v_c < v_min) v_min = v_c;
  if (v_b > v_max) v_max = v_b;
  if (v_c > v_max) v_max = v_c;
  float v_offset = -0.5f * (v_max + v_min);

  /* Guard against v_bus collapsing to ~0 (e.g. before the bus is energized, or a fault reading)
   * -- avoids a divide-by-zero producing NaN/inf duty commands. 1.0V floor is an arbitrary safe
   * guard, not a calibrated threshold; the actual under-voltage response is Section 5 Item 4 of
   * firmware_design_kickoff.md, still OPEN per decisions.md D-2026-09-10-03. */
  float v_bus_safe = (v_bus > 1.0f) ? v_bus : 1.0f;

  *duty_a = FOC_clampf(0.5f + (v_a + v_offset) / v_bus_safe, 0.f, 1.f);
  *duty_b = FOC_clampf(0.5f + (v_b + v_offset) / v_bus_safe, 0.f, 1.f);
  *duty_c = FOC_clampf(0.5f + (v_c + v_offset) / v_bus_safe, 0.f, 1.f);
}

#ifdef __cplusplus
}
#endif

#endif /* INC_FOC_MATH_H_ */
