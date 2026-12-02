/*
 * test_current_loop_sim2.c -- two additional scenarios beyond the nominal step response in
 * test_current_loop_sim.c: (1) an over-limit current command, to verify the i_limit vector clamp
 * actually holds i_q at the placeholder ceiling rather than tracking the raw target; (2) a
 * high-speed operating point (near this motor's estimated max electrical frequency at pack-max
 * voltage) to verify the loop stays stable and bounded when voltage saturation is expected and
 * sustained, rather than winding up or diverging. Build:
 *   gcc -O2 -std=c11 -Wall -Wextra -o test_current_loop_sim2 \
 *       test_current_loop_sim2.c current_controller.c -lm
 */
#include <math.h>
#include <stdio.h>

#include "current_controller.h"
#include "foc_math.h"
#include "motor_profile.h"

static int run_scenario(const char *name, float i_q_target_cmd, float omega_e, float v_bus,
                         int n_ticks) {
  CurrentController cc;
  float fs = 10000.f, dt = 1.f / fs;
  CurrentController_init(&cc, fs);
  cc.i_d_target = 0.f;
  cc.i_q_target = i_q_target_cmd;

  float i_d_true = 0.f, i_q_true = 0.f, theta_e = 0.f;
  float max_abs_iq = 0.f;

  for (int k = 0; k < n_ticks; k++) {
    float sin_t = sinf(theta_e), cos_t = cosf(theta_e);
    float i_alpha, i_beta;
    FOC_invParkTransform(i_d_true, i_q_true, sin_t, cos_t, &i_alpha, &i_beta);
    float i_a = i_alpha;
    float i_b = -0.5f * i_alpha + (FOC_SQRT3 * 0.5f) * i_beta;
    float i_c = -0.5f * i_alpha - (FOC_SQRT3 * 0.5f) * i_beta;

    CurrentController_update(&cc, i_a, i_b, i_c, theta_e, omega_e, v_bus, dt);

    float lambda_pm = (2.f / (3.f * (float)MOTOR_POLE_PAIRS)) * MOTOR_TORQUE_CONSTANT;
    float didt_d = (cc.v_d_setpoint - MOTOR_PHASE_RESISTANCE * i_d_true
                    + omega_e * MOTOR_PHASE_INDUCTANCE * i_q_true) / MOTOR_PHASE_INDUCTANCE;
    float didt_q = (cc.v_q_setpoint - MOTOR_PHASE_RESISTANCE * i_q_true
                    - omega_e * MOTOR_PHASE_INDUCTANCE * i_d_true
                    - omega_e * lambda_pm) / MOTOR_PHASE_INDUCTANCE;
    i_d_true += didt_d * dt;
    i_q_true += didt_q * dt;
    theta_e = FOC_wrapTo2Pi(theta_e + omega_e * dt);

    if (fabsf(i_q_true) > max_abs_iq) max_abs_iq = fabsf(i_q_true);

    if (!isfinite(i_d_true) || !isfinite(i_q_true)) {
      printf("[%s] DIVERGED at tick %d (i_d=%.3f i_q=%.3f)\n", name, k, i_d_true, i_q_true);
      return 1;
    }
  }

  printf("[%s] requested i_q_target=%.1fA (i_limit=%.1fA) -> i_q_setpoint clamped to %.4fA, "
         "final i_q_true=%.4fA, max|i_q_true| over run=%.4fA, sat=%u\n",
         name, i_q_target_cmd, cc.i_limit, cc.i_q_setpoint, i_q_true, max_abs_iq,
         cc.voltage_saturated);
  return 0;
}

int main(void) {
  int rc = 0;
  /* Scenario 1: command 20A i_q against an 8A i_limit -- verify the vector clamp holds. */
  rc |= run_scenario("over-limit-current", 20.f, 300.f, 22.2f, 5000);

  /* Scenario 2: near-max electrical speed at pack-max voltage (25.2V) -- expect sustained
   * voltage saturation (large back-EMF eating most of the available bus voltage) but a bounded,
   * non-diverging response. omega_e = 2*pi*882 Hz (design_notes.md max-speed calc). */
  float omega_e_max = FOC_TWO_PI * 882.f;
  rc |= run_scenario("near-max-speed", 5.f, omega_e_max, 25.2f, 5000);

  /* Scenario 3: same near-max speed, but requesting the full i_limit (8A) -- worst case
   * combination of speed and current within the design's stated limits. */
  rc |= run_scenario("near-max-speed-full-current", 8.f, omega_e_max, 25.2f, 5000);

  return rc;
}
