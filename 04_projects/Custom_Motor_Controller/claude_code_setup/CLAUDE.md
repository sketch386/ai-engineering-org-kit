# Custom Motor Controller Firmware (STM32G431CBU6)

Clean-sheet FOC motor controller firmware for a custom board. NOT a port of the BHL/Recoil
reference firmware — original implementation, FOC as the control concept only. Full sourced
hardware/protocol reference: see `docs/firmware_design_kickoff.md` in this repo (copy it in from
the HumanoidSkillLibrary project folder before starting real work) — read it before writing any
driver, PWM, current-sense, or CAN code.

## Hardware quick reference
- MCU: STM32G431CBU6
- Gate driver: STDRIVE101TR, 6 independent input lines (UH/VH/WH, UL/VL/WL) — UL is on PC13,
  verify timer alternate-function capability before assuming standard TIM1 complementary PWM.
- Current sense: 3x 0.003 ohm shunts through STDRIVE101TR's own sense amps; gain chain not
  finalized — do not hardcode a current-scaling constant without checking
  `docs/firmware_design_kickoff.md` section 5.
- Encoder: AS5600L over I2C1.
- CAN: FDCAN1, Standard ID, Classic CAN, ~1 Mbps (verify on real bus).
- Debug probe: STLINK-V3SET.

## CAN protocol (fully specified, implement as-is)
`CAN_ID = (FrameFunction << 7) | DeviceID`. Standard 11-bit ID. FrameFunction and Parameter
table definitions: see `docs/firmware_design_kickoff.md` section 3. Host is an NVIDIA Jetson
Orin Nano Super over SocketCAN (`can0`).

## Build & flash
<!-- Fill these in once the project/build system is chosen (STM32CubeIDE project or CMake +
     arm-none-eabi-gcc). Example placeholders: -->
- Build: `TODO`
- Flash (STM32CubeProgrammer via STLINK-V3SET): `TODO`
- Debug: `TODO` (OpenOCD or STM32CubeIDE debugger)

## Constraints
- Do not assume any Recoil/reference-firmware constant (gain, timing, thresholds) is correct for
  this board without checking `docs/firmware_design_kickoff.md` — several are explicitly flagged
  as unconfirmed for this hardware.
- Safety/fault philosophy is a fresh design decision for this board, not inherited from the
  reference — flag any fault-handling change for review rather than assuming a default.
- Two hardware specs are still open (motor current rating, battery voltage/chemistry) — don't
  hardcode final current-loop or bus-voltage-threshold numbers until those are confirmed;
  placeholder/conservative values with a clear TODO are fine in the meantime.
