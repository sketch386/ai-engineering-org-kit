/*
 * motion_controller.h
 *
 * Velocity and position control loops for the Custom Motor Controller project. Struct field
 * names mirror Sources/Web/BHL/Recoil/position_controller.h (position_kp/ki, velocity_kp/ki,
 * torque/velocity/position limits, targets/measured/setpoints, integrators, torque_filter_alpha)
 * for CAN Parameter-table compatibility (PARAM_POSITION_CONTROLLER_* IDs, motor_controller_conf.h)
 * -- same naming-compatibility rationale as current_controller.h, not a code port.
 *
 * IMPORTANT DIFFERENCE FROM BHL: BHL's own position_controller.h docstring for
 * PositionController_update states, verbatim: "If mode is MODE_VELOCITY (not implemented in this
 * function): TODO: Implement velocity control loop." (lines 140-141 of that header, direct read,
 * Tier 1). BHL's shipped reference therefore does NOT give this project a working velocity-loop
 * implementation to adopt -- there is nothing to port for that mode. MotionController_update()
 * below implements MODE_VELOCITY fully, as a deliberate completion of a gap BHL itself left open,
 * per this project's standing pattern of flagging and adopting improvements over BHL where BHL's
 * own source has a real, cited gap (decisions.md D-2026-09-07-15..19 precedent).
 *
 * GAIN CAVEAT (read before tuning): unlike the current loop, velocity/position loop gains
 * CANNOT be computed from any plant data currently in this project's knowledge base -- rotor and
 * reflected-load inertia are not on file anywhere (motor_profile.h has only electrical
 * parameters). See KGR-20260910-01 and design_notes.md "Velocity/position loop gains -- genuine
 * knowledge gap". The starting values in MotionController_init() are conservative, small,
 * PLACEHOLDER values meant for careful manual step-response tuning on the bench, not a
 * calculated design.
 *
 * Author: Motor Controls Engineer role, 2026-09-10.
 */
#ifndef INC_MOTION_CONTROLLER_H_
#define INC_MOTION_CONTROLLER_H_

#include <stdint.h>

#ifdef __cplusplus
extern "C" {
#endif

typedef enum {
  MOTION_MODE_TORQUE = 0,
  MOTION_MODE_VELOCITY = 1,
  MOTION_MODE_POSITION = 2,
} MotionControllerMode;

typedef struct {
  /* gear ratio between motor-shaft (electrical-angle-derived) mechanical angle and the
   * output/joint angle this controller's position/velocity targets are expressed in. 1.0f if
   * this controller is commanding motor-shaft position directly (e.g. no gearbox, or gearbox
   * ratio handled by a higher-level joint-space controller instead). PARAM_POSITION_CONTROLLER_
   * GEAR_RATIO. Not assumed here -- set explicitly by the caller/Owner per actuator. */
  float gear_ratio;

  /* gains (PARAM_POSITION_CONTROLLER_POSITION/VELOCITY_KP/KI) -- see file header, PLACEHOLDER */
  float position_kp;
  float position_ki;
  float velocity_kp;
  float velocity_ki;

  /* limits (PARAM_POSITION_CONTROLLER_TORQUE/VELOCITY/POSITION_LIMIT_*) */
  float torque_limit;          /* N*m */
  float velocity_limit;        /* rad/s, output-shaft */
  float position_limit_lower;  /* rad, output-shaft */
  float position_limit_upper;  /* rad, output-shaft */

  /* torque measurement low-pass filter, EMA form: y[n] = a*x[n] + (1-a)*y[n-1].
   * PARAM_POSITION_CONTROLLER_TORQUE_FILTER_ALPHA. */
  float torque_filter_alpha;

  /* targets (set by whatever mode dispatch/CAN SDO layer owns this controller) */
  float torque_target;
  float velocity_target;
  float position_target;

  /* measured (set by the caller from position/velocity estimation each tick -- see
   * motor_control.c's electrical-angle-derived estimator, and design_notes.md /
   * KGR-... for the HAL-extension coordination note re: true absolute mechanical position) */
  float torque_measured;
  float velocity_measured;
  float position_measured;

  /* setpoints/integrators/outputs */
  float velocity_setpoint;
  float position_setpoint;
  float position_integrator;
  float velocity_integrator;
  float torque_setpoint;   /* final output of this module: feed to i_q_target = torque/Kt */

  uint8_t position_loop_saturated;
  uint8_t velocity_loop_saturated;
} MotionController;

/** Initialize to conservative placeholder gains/limits. See file header re: gain caveat. */
void MotionController_init(MotionController *controller);

/** Reset setpoints to current measured state and clear integrators (call on mode entry). */
void MotionController_reset(MotionController *controller);

/**
 * Run one motion-loop tick. Call at the position-loop update rate (this board's currently
 * planned 2 kHz reference rate, firmware_design_kickoff.md Section 4 -- itself only a
 * reference/starting point per that section, not yet independently validated for this board).
 *
 * @param controller  Pointer to the MotionController struct. torque_measured/velocity_measured/
 *                     position_measured must already be updated by the caller before calling
 *                     this function (this module does not read hardware/HAL directly).
 * @param mode         Which control mode is active.
 * @param dt           Loop period (s).
 */
void MotionController_update(MotionController *controller, MotionControllerMode mode, float dt);

#ifdef __cplusplus
}
#endif

#endif /* INC_MOTION_CONTROLLER_H_ */
