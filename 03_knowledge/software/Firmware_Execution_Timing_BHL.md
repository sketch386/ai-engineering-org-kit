# Software/Firmware — Motor Controller Execution Timing (Berkeley Humanoid Lite)

Status: Promoted knowledge, CKE-approved 2026-08-24. **KGR-20260824-01 CLOSED 2026-08-24.**
Sources: `Sources/Web/BHL/2026-08-24_foc_firmware_timing.md` (E2, official docs, Tier 2); `Sources/Web/BHL/Recoil/motor_controller.c` and `motor_controller_conf.h` (Owner-pasted official Recoil firmware source, Tier 2).
Cross-ref: `03_knowledge/software/Firmware_RTOS.md` (JD-based evidence leaf); [[BHL_Stack_Map]] (`04_projects/Berkeley_Humanoid_Lite/stack_map.md`); `00_company/kgrs/KGR-20260824-01.md` (status: **Closed**).

## What is known
- Firmware name: **Recoil**, running on BHL's motor-controller board — STM32G4 / B-G431B-ESC1 target (confirmed by both official docs and the firmware source itself).
- Profiling method (BHL team, official docs): Siglent SDS 1202X-E oscilloscope on a GPIO header.
- System clock: 160 MHz; compiled with `-O2`, Release mode.
- **Confirmed control-loop rate: `MotorController_update()` runs at 10 kHz** (`motor_controller.c` comment: "10kHz refresh rate requirements," CPU budget 20.6 µs max / 20.3% of the loop period, requiring `-O2`, Release mode, "10kHz I2C transaction rate," float32 math) — this is the function that performs the full sensor-read → FOC → PWM-output cycle each call. Matches `COMMUTATION_FREQ = 10000.f` in `motor_controller_conf.h` exactly (see `03_knowledge/controls/FOC_Current_Loop_BHL.md`).
- **Per-block CPU time budget within `MotorController_update()`, from the firmware's own inline comments:**
  - Phase current read (`PowerStage_updatePhaseCurrent`): 1.5 µs (3%) — "the most time-sensitive"
  - Encoder update (`Encoder_update`): 1.4 µs (3%) if issuing a new I2C frame, else 1.1 µs (2%)
  - Position/velocity/torque bookkeeping: 0.5 µs (1%)
  - `PositionController_update`: 1.3 µs (3%)
  - Mode-dependent torque-target block: 0.5 µs (1%)
  - Bus voltage update (`PowerStage_updateBusVoltage`): 0.7 µs (1%)
  - Rotor angle (theta) computation + `CurrentController_update` (FOC math): 6 µs (12%)
  - PWM output stage: 1.8 µs (4%)
  - Total: 20.3% / 20.6 µs maximum, consistent with a 100 µs (10 kHz) period budget.
- Encoder-read CPU execution time (1.1–1.4 µs, above) is distinct from the previously-filed 78 µs I2C peripheral round-trip latency figure from the official docs — the two are different, non-contradictory measurements (CPU time to issue/process the call vs. hardware I2C transaction latency).
- FOC loop execution order (both official docs and firmware source agree): encoder read → Clarke transform → Park transform → Vd/Vq target calc → overmodulation → inverse Park transform → SVPWM.
- A separate CAN telemetry broadcast rate (`fast_frame_frequency`, driving a different timer, `htim8`) is runtime-configurable and explicitly distinct from the current-loop rate — not to be conflated with it.

## Addendum (2026-08-24 — `powerstage.c` and `main.c` reviewed)
- `PowerStage_start()` confirms PWM + complementary PWM (`HAL_TIM_PWM_Start`/`HAL_TIMEx_PWMN_Start`) are enabled on 3 channels of the motor-phase timer (`htim`, passed in as `&htim1` per `motor_controller.c`'s `PowerStage_init(&controller->powerstage, &htim1, ...)`), and `PowerStage_setOutputVoltage()` computes duty cycle from `__HAL_TIM_GET_AUTORELOAD(powerstage->htim)` read at runtime.
- `PowerStage_calibratePhaseCurrentOffset()` runs a one-time "sample for 100 ms" calibration loop (10 × `HAL_Delay(10)`, i.e. ~10 samples over ~100 ms) — explicitly a startup calibration routine, distinct from and not part of the continuous 10 kHz control loop. Noted for completeness, not treated as a control-loop rate.
- **`main.c` (CubeMX-generated, pasted after `powerstage.c`) resolved the `htim1` register gap and the "20 kHz loop" discrepancy.** `MX_TIM1_Init()`: `htim1.Init.Prescaler = 0; CounterMode = TIM_COUNTERMODE_CENTERALIGNED1; Period = 3999; RepetitionCounter = 3;` — literal register values, exactly matching the config header's own `TIM_AAR=4000`/`TIM_REPTITION=4` derivation for the 10 kHz update rate. Additionally, `MasterOutputTrigger = TIM_TRGO_OC4REF` (Channel 4, `Pulse=3998`) and both `MX_ADC1_Init()`/`MX_ADC2_Init()` set their injected-channel trigger to `ADC_EXTERNALTRIGINJEC_T1_TRGO` — i.e. the phase-current and bus-voltage ADC injected reads are hardware-triggered directly off `htim1`. Using the standard STM32 center-aligned-PWM formula (**CKE-computed from the explicit register values above, not a literal source quote**): PWM carrier frequency = 160 MHz / (2×(3999+1)) = 20,000 Hz — an exact match to the `powerstage.c` comment's "20 kHz loop." **Resolution: the 10 kHz software update rate (`MotorController_update()`) and the 20 kHz PWM-carrier/ADC-trigger rate are both real and self-consistent — the same `htim1`, with `RepetitionCounter=3` gating the update ISR to fire once per 2 PWM periods.** Full derivation in `KGR-20260824-02` (Closed, 85% confidence on this specific interpretation).

## What is still missing
- Individual per-stage transform timing (how long Clarke/Park/overmodulation/inverse-Park/SVPWM each take standalone) — still only in unreadable figures on the official docs page; the firmware source's block-level timings (above) are a coarser breakdown than that, not a full substitute.
- `current_controller.c` (FOC PI-loop implementation) was not included in any paste to date.
- Independent verification of the pasted documents against the public repo — still unreachable this session.

## Classification & Confidence
Classification: **TRUSTED REFERENCE (Tier 2)** — official Recoil firmware source and CubeMX-generated init code, Owner-provided document (Charter §6 Phase 1 acquisition path), corroborated by official BHL docs (also Tier 2).
Confidence: **93% (Very High)** on the 10 kHz control-loop rate and its CPU-time budget breakdown — now backed by a literal register dump (`main.c`) in addition to the two independent, mutually-consistent comments in the official firmware source itself (raised from 90%). 0% on individual per-stage (Clarke/Park/etc.) standalone timings — not retrieved.

No design recommendation is made in this file — knowledge only, per Charter §4/§12 and explicit CKE-mode instruction.
