/*
 * motor_control.h
 *
 * Top-level FOC control-loop orchestrator for the Custom Motor Controller project. Ties the
 * given MotorHAL interface to CurrentController + MotionController, and implements electrical-
 * angle-derived velocity/relative-position estimation (see "HAL COORDINATION NOTE" below).
 *
 * This module OWNS: mode dispatch (current/torque/velocity/position), the two loops, and
 * commutation math. It does NOT own: PWM peripheral init, ADC/OPAMP configuration, encoder I2C
 * driver, CAN protocol, flux-angle/encoder-offset calibration sequence, or fault/safety state
 * machine (Section 5 Item 4 of firmware_design_kickoff.md, still partially open per
 * decisions.md D-2026-09-10-01/02/03) -- those remain the Embedded Firmware Engineer's mandate
 * per 01_roles/Motor_Controls_Engineer.md ("does not... select mechanical gearboxes or redesign
 * power stages outside mandate" / coordinate on interfaces rather than write driver code).
 *
 * ===================================================================================
 * HAL COORDINATION NOTE -- read before wiring this into the real firmware
 * ===================================================================================
 * The interface as given,
 *   typedef struct { float i_a, i_b, i_c; float v_bus; float theta_e; } MotorHAL_Feedback;
 * exposes only the ELECTRICAL angle (already pole-pair-multiplied and wrapped, presumably by the
 * Embedded Firmware Engineer's encoder-to-theta_e computation). It does not expose a mechanical
 * position or velocity directly. That is sufficient for the current loop (needs only theta_e),
 * but the velocity and position loops need mechanical-frame feedback.
 *
 * This module derives both from theta_e in software (MotorControl_estimateMotion(), below):
 *   - velocity: wrap-aware finite difference of theta_e divided by MOTOR_POLE_PAIRS, EMA-filtered
 *     (mirrors the *purpose* of Sources/Web/BHL/Recoil/encoder.h's Encoder.velocity_filter_alpha
 *     field/PARAM_ENCODER_VELOCITY_FILTER_ALPHA -- same technique, computed from a different
 *     input signal since that is what this HAL provides).
 *   - position: continuous software unwrap-and-accumulate of theta_e deltas, divided by
 *     MOTOR_POLE_PAIRS. Verified safe against sample-to-sample aliasing: at this motor's
 *     estimated max unloaded speed (~3780 RPM at 25.2V pack max, 150KV/14 pole-pairs -- see
 *     design_notes.md), one 10kHz tick covers ~0.55 rad electrical, comfortably under the pi-rad
 *     (180 deg) ambiguity limit of a wrap-aware diff (~5.7x margin).
 *
 * LIMITATION, EXPLICITLY FLAGGED: this reconstructed position is relative to wherever theta_e
 * happened to be when this module was reset/initialized -- it is NOT an absolute, homed joint
 * position that survives a power cycle, and it can drift out of sync with the true joint angle if
 * theta_e's own reference ever changes discontinuously mid-operation (e.g. a flux-offset
 * recalibration event). BHL's own Encoder module (encoder.h: position, n_rotations fields) has
 * the same fundamental power-cycle-reset limitation unless paired with external absolute-homing
 * logic not shown in any file this project has -- so this is not a regression relative to BHL,
 * but it is a real limitation worth fixing properly.
 *
 * RECOMMENDED FIX (coordination item for the Embedded Firmware Engineer, not implemented here
 * per this role's charter -- "coordinate... rather than writing driver code"): extend
 * MotorHAL_Feedback with an explicit unwrapped mechanical position field, e.g.
 *   float theta_m;      // unwrapped mechanical angle (rad), continuous since encoder init
 *   float omega_m;       // mechanical angular velocity (rad/s), if the encoder driver already
 *                         // computes it (e.g. from AS5600L raw-angle deltas at the I2C update
 *                         // rate) -- likely lower-noise than a theta_e-derived estimate, since
 *                         // it comes from the sensor directly rather than through the pole-pair
 *                         // multiplication and commutation-angle math.
 * This mirrors the fields BHL's own Encoder struct (encoder.h) already carries (position,
 * n_rotations, velocity), so it is "check BHL first, adopt its pattern" (per the 2026-09-10
 * standing instruction, decisions.md D-2026-09-10-04) rather than a novel ask. Until that
 * extension lands, this module's software-estimated theta_m/omega_m are used as a functional
 * stand-in -- flagged Moderate confidence, not a blocking gap.
 *
 * Author: Motor Controls Engineer role, 2026-09-10.
 */
#ifndef INC_MOTOR_CONTROL_H_
#define INC_MOTOR_CONTROL_H_

#include <stdint.h>

#include "current_controller.h"
#include "motion_controller.h"

#ifdef __cplusplus
extern "C" {
#endif

/* ---- Given HAL interface (implemented by the Embedded Firmware Engineer elsewhere) ---- */
typedef struct {
  float i_a, i_b, i_c;
  float v_bus;
  float theta_e;
} MotorHAL_Feedback;

void MotorHAL_getFeedback(MotorHAL_Feedback *out);
void MotorHAL_setPhaseDuty(float duty_a, float duty_b, float duty_c);
/* ---------------------------------------------------------------------------------------- */

typedef enum {
  MOTOR_CONTROL_MODE_DISABLED = 0,
  MOTOR_CONTROL_MODE_CURRENT,
  MOTOR_CONTROL_MODE_TORQUE,
  MOTOR_CONTROL_MODE_VELOCITY,
  MOTOR_CONTROL_MODE_POSITION,
} MotorControlMode;

typedef struct {
  CurrentController current_controller;
  MotionController motion_controller;

  MotorControlMode mode;

  /* electrical-angle-derived motion estimation state -- see HAL COORDINATION NOTE above */
  float theta_e_prev;
  uint8_t estimator_initialized;
  float omega_e_filtered;
  float theta_e_unwrapped_accum;   /* relative to estimator init/reset, NOT absolute */

  float velocity_filter_alpha;     /* EMA coefficient, matching BHL's PARAM_ENCODER_VELOCITY_
                                       FILTER_ALPHA naming convention/purpose */

  float current_loop_dt;   /* s, = 1/current loop sample rate passed to _init() */
  float motion_loop_dt;    /* s, = 1/motion loop sample rate passed to _init() */

  /* Motion loop runs slower than the current loop (matching the BHL-derived reference ratio,
   * 10kHz : 2kHz = 5:1 -- firmware_design_kickoff.md Section 4, itself flagged there as a
   * reference/starting point, not yet validated for this board). Implemented as a simple tick
   * divider rather than a second hardware timer, to avoid presuming firmware/RTOS structure
   * that is the Embedded Firmware Engineer's call, not this module's. */
  uint32_t motion_loop_divider;
  uint32_t motion_loop_counter;
} MotorControl;

/**
 * @param current_loop_hz  Current-loop call rate (Hz) this module will actually be ticked at --
 *                          NOT hardcoded to 10000.f, so it stays correct if the Embedded Firmware
 *                          Engineer's TIM1 configuration changes. Passed through to
 *                          CurrentController_init() for gain calculation.
 * @param motion_loop_divider  How many current-loop ticks per motion-loop update (e.g. 5 for
 *                               10kHz:2kHz). Must be >= 1.
 */
void MotorControl_init(MotorControl *mc, float current_loop_hz, uint32_t motion_loop_divider);

/** Call on any transition into/out of MOTOR_CONTROL_MODE_DISABLED, or after a fault clears. */
void MotorControl_reset(MotorControl *mc);

void MotorControl_setMode(MotorControl *mc, MotorControlMode mode);

/* Target setters -- thin wrappers so callers (CAN SDO/PDO handlers, a calibration sequence, etc.)
 * don't need to know MotionController's/CurrentController's internal field layout. */
void MotorControl_setTorqueTarget(MotorControl *mc, float torque_nm);
void MotorControl_setVelocityTarget(MotorControl *mc, float velocity_rad_s);
void MotorControl_setPositionTarget(MotorControl *mc, float position_rad);
void MotorControl_setCurrentTarget(MotorControl *mc, float i_d_a, float i_q_a);

/**
 * Call once per current-loop tick (this board's TIM1-triggered ISR). Internally: reads
 * MotorHAL_getFeedback(), updates the motion estimator, runs the motion loop every
 * motion_loop_divider ticks, converts its torque_setpoint to i_q_target (i_d_target held at 0 --
 * MTPA-simplified control, standard for an assumed-non-salient/low-saliency SPMSM, Tier 3;
 * revisit if this motor turns out to have significant saliency), runs the current loop, and
 * calls MotorHAL_setPhaseDuty() with the result. No-ops (commands zero duty) in
 * MOTOR_CONTROL_MODE_DISABLED.
 */
void MotorControl_update(MotorControl *mc);

#ifdef __cplusplus
}
#endif

#endif /* INC_MOTOR_CONTROL_H_ */
