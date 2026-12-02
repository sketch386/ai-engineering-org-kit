/*
 * motor_control.c
 *
 * See motor_control.h and design_notes.md for full context, the HAL coordination note, and
 * citations. DRAFT: not compiled against real HAL/CMSIS headers, not bench-tested.
 */

#include "motor_control.h"
#include "foc_math.h"
#include "motor_profile.h"

/* Default motion:current loop rate ratio, matching the BHL-derived reference (10kHz:2kHz = 5:1),
 * firmware_design_kickoff.md Section 4 -- a starting-point default, overridable via the
 * motion_loop_divider argument to MotorControl_init(), not hardcoded elsewhere in this file. */
#define MOTOR_CONTROL_DEFAULT_VELOCITY_FILTER_ALPHA 0.1f

static void MotorControl_estimateMotion(MotorControl *mc, float theta_e, float dt) {
  if (!mc->estimator_initialized) {
    mc->theta_e_prev = theta_e;
    mc->theta_e_unwrapped_accum = 0.f;
    mc->omega_e_filtered = 0.f;
    mc->estimator_initialized = 1U;
    return;
  }

  /* Wrap-aware delta: safe as long as the true rotation-per-tick stays under pi rad electrical.
   * See motor_control.h HAL COORDINATION NOTE for the ~5.7x margin analysis at this motor's
   * estimated max speed. */
  float delta = FOC_wrapToPi(theta_e - mc->theta_e_prev);
  mc->theta_e_prev = theta_e;
  mc->theta_e_unwrapped_accum += delta;

  float omega_e_raw = delta / dt;
  mc->omega_e_filtered = mc->velocity_filter_alpha * omega_e_raw
                         + (1.f - mc->velocity_filter_alpha) * mc->omega_e_filtered;

  float omega_m = mc->omega_e_filtered / (float)MOTOR_POLE_PAIRS;
  float theta_m = mc->theta_e_unwrapped_accum / (float)MOTOR_POLE_PAIRS;

  mc->motion_controller.velocity_measured = omega_m / mc->motion_controller.gear_ratio;
  mc->motion_controller.position_measured = theta_m / mc->motion_controller.gear_ratio;
}

void MotorControl_init(MotorControl *mc, float current_loop_hz, uint32_t motion_loop_divider) {
  CurrentController_init(&mc->current_controller, current_loop_hz);
  MotionController_init(&mc->motion_controller);

  mc->mode = MOTOR_CONTROL_MODE_DISABLED;

  mc->theta_e_prev = 0.f;
  mc->estimator_initialized = 0U;
  mc->omega_e_filtered = 0.f;
  mc->theta_e_unwrapped_accum = 0.f;
  mc->velocity_filter_alpha = MOTOR_CONTROL_DEFAULT_VELOCITY_FILTER_ALPHA;

  mc->current_loop_dt = 1.f / current_loop_hz;
  mc->motion_loop_divider = (motion_loop_divider >= 1U) ? motion_loop_divider : 1U;
  mc->motion_loop_dt = mc->current_loop_dt * (float)mc->motion_loop_divider;
  mc->motion_loop_counter = 0U;
}

void MotorControl_reset(MotorControl *mc) {
  CurrentController_reset(&mc->current_controller);
  MotionController_reset(&mc->motion_controller);
  mc->estimator_initialized = 0U;
  mc->motion_loop_counter = 0U;
}

void MotorControl_setMode(MotorControl *mc, MotorControlMode mode) {
  if (mode != mc->mode) {
    MotorControl_reset(mc);
  }
  mc->mode = mode;
}

void MotorControl_setTorqueTarget(MotorControl *mc, float torque_nm) {
  mc->motion_controller.torque_target = torque_nm;
}

void MotorControl_setVelocityTarget(MotorControl *mc, float velocity_rad_s) {
  mc->motion_controller.velocity_target = velocity_rad_s;
}

void MotorControl_setPositionTarget(MotorControl *mc, float position_rad) {
  mc->motion_controller.position_target = position_rad;
}

void MotorControl_setCurrentTarget(MotorControl *mc, float i_d_a, float i_q_a) {
  mc->current_controller.i_d_target = i_d_a;
  mc->current_controller.i_q_target = i_q_a;
}

void MotorControl_update(MotorControl *mc) {
  if (mc->mode == MOTOR_CONTROL_MODE_DISABLED) {
    MotorHAL_setPhaseDuty(0.5f, 0.5f, 0.5f); /* zero differential duty = zero applied voltage */
    return;
  }

  MotorHAL_Feedback fb;
  MotorHAL_getFeedback(&fb);

  MotorControl_estimateMotion(mc, fb.theta_e, mc->current_loop_dt);

  /* torque -> Iq measurement, EMA-filtered, matching PositionController's torque_filter_alpha
   * field/purpose (position_controller.h, Sources/Web/BHL/Recoil) */
  float torque_instant = MOTOR_TORQUE_CONSTANT * mc->current_controller.i_q_measured;
  mc->motion_controller.torque_measured =
      mc->motion_controller.torque_filter_alpha * torque_instant
      + (1.f - mc->motion_controller.torque_filter_alpha) * mc->motion_controller.torque_measured;

  float i_d_target = 0.f;
  float i_q_target = mc->current_controller.i_q_target; /* MOTOR_CONTROL_MODE_CURRENT default:
                                                              whatever was set directly */

  if (mc->mode == MOTOR_CONTROL_MODE_TORQUE
      || mc->mode == MOTOR_CONTROL_MODE_VELOCITY
      || mc->mode == MOTOR_CONTROL_MODE_POSITION) {
    MotionControllerMode motion_mode;
    switch (mc->mode) {
      case MOTOR_CONTROL_MODE_POSITION: motion_mode = MOTION_MODE_POSITION; break;
      case MOTOR_CONTROL_MODE_VELOCITY: motion_mode = MOTION_MODE_VELOCITY; break;
      default:                          motion_mode = MOTION_MODE_TORQUE;   break;
    }

    if (mc->motion_loop_counter == 0U) {
      MotionController_update(&mc->motion_controller, motion_mode, mc->motion_loop_dt);
    }
    mc->motion_loop_counter++;
    if (mc->motion_loop_counter >= mc->motion_loop_divider) {
      mc->motion_loop_counter = 0U;
    }

    /* MTPA-simplified: all torque commanded via i_q, i_d held at 0. Standard simplification for
     * an assumed non-salient/low-saliency SPMSM (Tier 3) -- see motor_control.h. */
    i_d_target = 0.f;
    i_q_target = mc->motion_controller.torque_setpoint / MOTOR_TORQUE_CONSTANT;
  }

  mc->current_controller.i_d_target = i_d_target;
  mc->current_controller.i_q_target = i_q_target;

  CurrentController_update(&mc->current_controller,
                            fb.i_a, fb.i_b, fb.i_c,
                            fb.theta_e, mc->omega_e_filtered, fb.v_bus,
                            mc->current_loop_dt);

  float duty_a, duty_b, duty_c;
  FOC_voltagesToDuty(mc->current_controller.v_a_setpoint,
                      mc->current_controller.v_b_setpoint,
                      mc->current_controller.v_c_setpoint,
                      fb.v_bus,
                      &duty_a, &duty_b, &duty_c);

  MotorHAL_setPhaseDuty(duty_a, duty_b, duty_c);
}
