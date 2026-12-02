/*
 * test_current_loop_sim.c
 *
 * Closed-loop numerical verification of current_controller.c against a synthesized d-q RL
 * plant model (standard PMSM electrical model, Tier 3), run through the SAME Clarke/Park/
 * inverse-Park/inverse-Clarke code paths the real controller uses (round-tripped through
 * phase-domain quantities each tick, not a d-q-only shortcut) -- this is a software-only
 * verification of the control LAW and code, not a substitute for bench validation of the real
 * plant (R/L values are still the Moderate-confidence BHL-sourced stand-in, motor_profile.h).
 *
 * Not part of the delivered firmware -- a design-time verification tool only. Build:
 *   gcc -O2 -std=c11 -Wall -Wextra -o test_current_loop_sim \
 *       test_current_loop_sim.c current_controller.c -lm
 */
#include <math.h>
#include <stdio.h>

#include "current_controller.h"
#include "foc_math.h"
#include "motor_profile.h"

int main(void) {
  CurrentController cc;
  float fs = 10000.f;
  float dt = 1.f / fs;
  CurrentController_init(&cc, fs);

  printf("Kp = %.6f V/A, Ki = %.6f V/A/s (bandwidth = %.1f Hz)\n",
         cc.i_kp, cc.i_ki, cc.i_kp / MOTOR_PHASE_INDUCTANCE / FOC_TWO_PI);

  /* True plant state, d-q frame (separate from the controller's own *_measured fields, which are
   * derived FROM this via a full Clarke/Park round trip each tick, exactly like real hardware
   * feedback would be). */
  float i_d_true = 0.f, i_q_true = 0.f;
  float v_bus = 22.2f;          /* nominal 6S1P pack, decisions.md D-2026-09-07-08 */
  float omega_e = 300.f;         /* rad/s electrical, arbitrary mid-speed test point */
  float theta_e = 0.f;

  /* Step command: i_q_target = 5A (well under the 8A placeholder limit), i_d_target = 0 */
  cc.i_d_target = 0.f;
  cc.i_q_target = 5.f;

  int n_ticks = 2000; /* 200 ms */
  float settle_time_s = -1.f;
  int printed_header = 0;

  for (int k = 0; k < n_ticks; k++) {
    /* Synthesize phase currents from the TRUE d-q state via inverse Park + inverse Clarke --
     * exercises the exact same math the controller will run in the opposite direction. */
    float sin_t = sinf(theta_e), cos_t = cosf(theta_e);
    float i_alpha, i_beta;
    FOC_invParkTransform(i_d_true, i_q_true, sin_t, cos_t, &i_alpha, &i_beta);
    /* inverse Clarke for currents (same form as FOC_invClarke, reused for currents here) */
    float i_a = i_alpha;
    float i_b = -0.5f * i_alpha + (FOC_SQRT3 * 0.5f) * i_beta;
    float i_c = -0.5f * i_alpha - (FOC_SQRT3 * 0.5f) * i_beta;

    CurrentController_update(&cc, i_a, i_b, i_c, theta_e, omega_e, v_bus, dt);

    /* Advance the TRUE plant with the controller's commanded v_d/v_q (i.e. assume the
     * inverter/PWM stage reproduces v_d_setpoint/v_q_setpoint exactly -- a standard
     * average-model simplification, ignores PWM ripple/deadtime, adequate for control-law
     * verification). Explicit forward-Euler integration, dt small enough relative to L/R
     * (~220us, motor_profile.h) that this is numerically stable at fs=10kHz (dt=100us < tau). */
    float lambda_pm = (2.f / (3.f * (float)MOTOR_POLE_PAIRS)) * MOTOR_TORQUE_CONSTANT;
    float didt_d = (cc.v_d_setpoint - MOTOR_PHASE_RESISTANCE * i_d_true
                    + omega_e * MOTOR_PHASE_INDUCTANCE * i_q_true) / MOTOR_PHASE_INDUCTANCE;
    float didt_q = (cc.v_q_setpoint - MOTOR_PHASE_RESISTANCE * i_q_true
                    - omega_e * MOTOR_PHASE_INDUCTANCE * i_d_true
                    - omega_e * lambda_pm) / MOTOR_PHASE_INDUCTANCE;
    i_d_true += didt_d * dt;
    i_q_true += didt_q * dt;

    theta_e = FOC_wrapTo2Pi(theta_e + omega_e * dt);

    float err = fabsf(i_q_true - cc.i_q_target);
    if (settle_time_s < 0.f && err < 0.02f * cc.i_q_target) {  /* within 2% */
      settle_time_s = (float)k * dt;
    }

    if (k < 20 || (k % 200) == 0) {
      if (!printed_header) {
        printf("%8s %10s %10s %10s %10s %10s\n",
               "t_ms", "i_d_true", "i_q_true", "v_d_cmd", "v_q_cmd", "sat");
        printed_header = 1;
      }
      printf("%8.3f %10.4f %10.4f %10.4f %10.4f %10u\n",
             k * dt * 1000.f, i_d_true, i_q_true, cc.v_d_setpoint, cc.v_q_setpoint,
             cc.voltage_saturated);
    }

    if (!isfinite(i_d_true) || !isfinite(i_q_true)) {
      printf("DIVERGED at tick %d\n", k);
      return 1;
    }
  }

  printf("\nFinal: i_d_true=%.4f A (target 0), i_q_true=%.4f A (target %.1f A)\n",
         i_d_true, i_q_true, cc.i_q_target);
  float f_bw = fs / 10.f;
  float tau_ms = 1000.f / (FOC_TWO_PI * f_bw);
  printf("2%% settle time: %.3f ms (theoretical 1st-order ~3.9*tau ~= %.3f ms at bw=%.0fHz, "
         "tau=%.3f ms)\n",
         settle_time_s * 1000.f, 3.9f * tau_ms, f_bw, tau_ms);

  return 0;
}
