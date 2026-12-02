/*
 * motion_controller.c
 *
 * See motion_controller.h and design_notes.md for full context, gain caveat, and citations.
 * DRAFT: not compiled against real HAL/CMSIS headers, not bench-tested.
 */

#include "motion_controller.h"
#include "foc_math.h"

/*
 * PLACEHOLDER GAINS -- see motion_controller.h file header and design_notes.md
 * "Velocity/position loop gains -- genuine knowledge gap". These are intentionally small/gentle
 * starting values for manual bench tuning (increase gain gradually while step-testing, back off
 * at the first sign of oscillation/overshoot -- standard commissioning practice, Tier 3), NOT a
 * calculated design the way the current loop's gains are. Do not treat these numbers as
 * validated for this or any actuator.
 */
#define MOTION_PLACEHOLDER_POSITION_KP   5.0f     /* (rad/s) per rad of position error */
#define MOTION_PLACEHOLDER_POSITION_KI   0.0f     /* start with pure P on the outer loop */
#define MOTION_PLACEHOLDER_VELOCITY_KP   0.05f    /* (N*m) per (rad/s) of velocity error */
#define MOTION_PLACEHOLDER_VELOCITY_KI   0.5f     /* (N*m) per (rad) of accumulated vel. error */
#define MOTION_PLACEHOLDER_TORQUE_LIMIT_NM   1.0f /* N*m -- CURRENT_LIMIT_PLACEHOLDER_A * Kt is
                                                       the current-loop-derived ceiling
                                                       (8A * 0.08958 N*m/A ~= 0.72 N*m); this is
                                                       set slightly above that on purpose so the
                                                       CURRENT loop's i_limit clamp (a hard,
                                                       calculated limit) is what actually binds
                                                       first, not this torque_limit guess. */
#define MOTION_PLACEHOLDER_VELOCITY_LIMIT_RADS 10.0f /* rad/s, output-shaft -- arbitrary
                                                          conservative starting cap, not derived
                                                          from any actuator spec on file */
#define MOTION_PLACEHOLDER_TORQUE_FILTER_ALPHA 0.1f

void MotionController_init(MotionController *controller) {
  controller->gear_ratio = 1.0f;

  controller->position_kp = MOTION_PLACEHOLDER_POSITION_KP;
  controller->position_ki = MOTION_PLACEHOLDER_POSITION_KI;
  controller->velocity_kp = MOTION_PLACEHOLDER_VELOCITY_KP;
  controller->velocity_ki = MOTION_PLACEHOLDER_VELOCITY_KI;

  controller->torque_limit = MOTION_PLACEHOLDER_TORQUE_LIMIT_NM;
  controller->velocity_limit = MOTION_PLACEHOLDER_VELOCITY_LIMIT_RADS;
  /* No joint travel-limit data on file for this project's actuator; default to "no limit"
   * (+-a large number) rather than fabricating a range. Caller/Owner MUST set real values
   * before MODE_POSITION is used on hardware that can hit a mechanical end stop. */
  controller->position_limit_lower = -1.0e6f;
  controller->position_limit_upper =  1.0e6f;

  controller->torque_filter_alpha = MOTION_PLACEHOLDER_TORQUE_FILTER_ALPHA;

  controller->torque_target = 0.f;
  controller->velocity_target = 0.f;
  controller->position_target = 0.f;
  controller->torque_measured = 0.f;
  controller->velocity_measured = 0.f;
  controller->position_measured = 0.f;

  MotionController_reset(controller);
}

void MotionController_reset(MotionController *controller) {
  controller->position_setpoint = controller->position_measured;
  controller->velocity_setpoint = controller->velocity_measured;
  controller->position_integrator = 0.f;
  controller->velocity_integrator = 0.f;
  controller->torque_setpoint = 0.f;
  controller->position_loop_saturated = 0U;
  controller->velocity_loop_saturated = 0U;
}

void MotionController_update(MotionController *controller, MotionControllerMode mode, float dt) {
  if (mode == MOTION_MODE_POSITION) {
    controller->position_setpoint = FOC_clampf(controller->position_target,
                                                controller->position_limit_lower,
                                                controller->position_limit_upper);
    float pos_error = controller->position_setpoint - controller->position_measured;

    if (!controller->position_loop_saturated) {
      controller->position_integrator += pos_error * controller->position_ki * dt;
    }

    float vel_cmd = controller->position_kp * pos_error + controller->position_integrator;
    if (vel_cmd > controller->velocity_limit) {
      controller->velocity_setpoint = controller->velocity_limit;
      controller->position_loop_saturated = 1U;
    } else if (vel_cmd < -controller->velocity_limit) {
      controller->velocity_setpoint = -controller->velocity_limit;
      controller->position_loop_saturated = 1U;
    } else {
      controller->velocity_setpoint = vel_cmd;
      controller->position_loop_saturated = 0U;
    }
  } else if (mode == MOTION_MODE_VELOCITY) {
    controller->velocity_setpoint = FOC_clampf(controller->velocity_target,
                                                -controller->velocity_limit,
                                                controller->velocity_limit);
    /* keep position_setpoint tracking measured position so re-entering MODE_POSITION later
     * doesn't see a stale, far-away setpoint and lurch -- matches BHL's own
     * PositionController_reset pattern of seeding setpoint from the current measurement. */
    controller->position_setpoint = controller->position_measured;
    controller->position_integrator = 0.f;
    controller->position_loop_saturated = 0U;
  }

  if (mode == MOTION_MODE_POSITION || mode == MOTION_MODE_VELOCITY) {
    float vel_error = controller->velocity_setpoint - controller->velocity_measured;

    if (!controller->velocity_loop_saturated) {
      controller->velocity_integrator += vel_error * controller->velocity_ki * dt;
    }

    float torque_cmd = controller->velocity_kp * vel_error + controller->velocity_integrator;
    if (torque_cmd > controller->torque_limit) {
      controller->torque_setpoint = controller->torque_limit;
      controller->velocity_loop_saturated = 1U;
    } else if (torque_cmd < -controller->torque_limit) {
      controller->torque_setpoint = -controller->torque_limit;
      controller->velocity_loop_saturated = 1U;
    } else {
      controller->torque_setpoint = torque_cmd;
      controller->velocity_loop_saturated = 0U;
    }
  } else if (mode == MOTION_MODE_TORQUE) {
    controller->torque_setpoint = FOC_clampf(controller->torque_target,
                                              -controller->torque_limit,
                                              controller->torque_limit);
    controller->velocity_loop_saturated = 0U;
  }
}
