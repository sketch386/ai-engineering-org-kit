/*
 * current_controller.h
 *
 * Clean-sheet current (Id/Iq) controller for the Custom Motor Controller project.
 * Struct field names/units deliberately mirror Sources/Web/BHL/Recoil/current_controller.h
 * (i_limit, i_kp, i_ki, i_*_measured/setpoint/target, v_*_setpoint, v_alpha/beta_setpoint) --
 * this is a NAMING/PARAMETER-COMPATIBILITY choice, not a code port: BHL's own
 * current_controller.c (the actual PI implementation) was never supplied to this project (only
 * the header), so there is no reference implementation body to port. Matching field names keeps
 * this struct addressable by the existing CAN Parameter table
 * (Sources/Web/BHL/Recoil/motor_controller_conf.h's PARAM_CURRENT_CONTROLLER_* IDs,
 * PARAM_CURRENT_CONTROLLER_I_KP=0x078 etc.), which this project has already committed to keeping
 * wire-compatible with BHL (decisions.md D-2026-09-03-05, D-2026-09-07-15..19).
 *
 * Author: Motor Controls Engineer role, 2026-09-10. See design_notes.md for the full derivation
 * (control law, gain formulas, decoupling, anti-windup, voltage limiting) and citations.
 */
#ifndef INC_CURRENT_CONTROLLER_H_
#define INC_CURRENT_CONTROLLER_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef struct {
  /* parameters (tunable; PARAM_CURRENT_CONTROLLER_I_LIMIT/I_KP/I_KI) */
  float i_limit;      /* A, hard clamp on the (i_d, i_q) command vector magnitude */
  float i_kp;         /* V/A */
  float i_ki;         /* V/(A*s) -- continuous-domain integral gain; see .c for discretization */

  /* enable/disable the back-EMF and cross-coupling feedforward terms (design_notes.md
   * "Decoupling feedforward"). Defaults ON in CurrentController_init(); can be forced off at
   * runtime for a first bring-up if the feedforward sign convention turns out wrong on the bench
   * (flagged Moderate confidence, not yet bench-verified). */
  uint8_t decoupling_enabled;

  /* measured feedback (PARAM_CURRENT_CONTROLLER_I_*_MEASURED / I_ALPHA/BETA_MEASURED) */
  float i_a_measured;
  float i_b_measured;
  float i_c_measured;
  float i_alpha_measured;
  float i_beta_measured;
  float i_d_measured;
  float i_q_measured;

  /* setpoints/targets (PARAM_CURRENT_CONTROLLER_I_Q/D_TARGET, matching BHL's target-vs-setpoint
   * split: *_target is what the outer loop asked for, *_setpoint is what this loop actually
   * commands this tick after i_limit clamping) */
  float i_d_target;
  float i_q_target;
  float i_d_setpoint;
  float i_q_setpoint;

  /* integrator state (PARAM_CURRENT_CONTROLLER_I_Q/D_INTEGRATOR) */
  float i_d_integrator;
  float i_q_integrator;

  /* controller outputs (PARAM_CURRENT_CONTROLLER_V_*_SETPOINT) */
  float v_d_setpoint;
  float v_q_setpoint;
  float v_alpha_setpoint;
  float v_beta_setpoint;
  float v_a_setpoint;
  float v_b_setpoint;
  float v_c_setpoint;

  /* set to 1 by CurrentController_update() whenever the voltage command saturated this tick
   * (used for anti-windup and available for fault/telemetry logic) */
  uint8_t voltage_saturated;
} CurrentController;

/**
 * Initialize gains from motor_profile.h and the placeholder current limit, per design_notes.md's
 * bandwidth-based pole-zero-cancellation derivation (fs/10 closed-loop bandwidth default).
 * Zeros all state.
 */
void CurrentController_init(CurrentController *controller, float sample_freq_hz);

/** Reset integrators/setpoints to zero (call on mode transitions, e.g. leaving MODE_DISABLED). */
void CurrentController_reset(CurrentController *controller);

/**
 * Run one current-loop tick. Call at the control-loop sample rate (this board's TIM1-triggered
 * ISR, currently configured for 10 kHz -- firmware_design_kickoff.md Section 4/11 -- but see
 * design_notes.md: that rate is validated for THIS board's hardware only insofar as the CubeMX
 * timer/ADC-trigger config is concerned; the PI gains below are recomputed from sample_freq_hz
 * passed to _init(), not hardcoded, specifically so a future rate change does not silently
 * invalidate the gains).
 *
 * @param controller     Pointer to the CurrentController struct.
 * @param i_a,i_b,i_c    Measured phase currents (A), e.g. from MotorHAL_Feedback.
 * @param theta_e        Electrical angle (rad), e.g. from MotorHAL_Feedback.theta_e.
 * @param omega_e        Electrical angular velocity (rad/s), signed -- required for the
 *                        decoupling feedforward terms. Pass 0.f to effectively disable
 *                        feedforward without changing decoupling_enabled.
 * @param v_bus          Measured bus voltage (V), e.g. from MotorHAL_Feedback.v_bus.
 * @param dt             Loop period (s) -- should equal 1/sample_freq_hz passed to _init();
 *                        passed explicitly rather than assumed, so a jittered/measured loop
 *                        period can be used if the caller has one.
 */
void CurrentController_update(CurrentController *controller,
                               float i_a, float i_b, float i_c,
                               float theta_e, float omega_e, float v_bus,
                               float dt);

#ifdef __cplusplus
}
#endif

#endif /* INC_CURRENT_CONTROLLER_H_ */
