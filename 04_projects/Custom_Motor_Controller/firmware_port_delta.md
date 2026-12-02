# Firmware Port Delta — Recoil (B-G431B-ESC1 reference) vs. Custom Motor Controller

Owner: Embedded Firmware Engineer (implementation), Motor Controls Engineer (control-loop
constants), consult Electrical/Power Engineer for current-sense/voltage-sense math.
Filed by: Chief Knowledge Engineer, 2026-09-01. Evidence-gathering/delta pass only — CKE's
mandate does not include making the actual architecture/control-loop decisions below; this
document hands them to the roles who own that.

## Sources
- Reference firmware: `Sources/Web/BHL/Recoil/*.c,*.h` (Recoil Motor Controller BESC,
  T-K-233/Recoil-Motor-Controller-BESC, STM32G4 / B-G431B-ESC1 target — provenance per each
  file's header comment; NOT independently verified against the public GitHub repo this
  session, see that repo's own note).
- Custom board: `04_projects/Custom_Motor_Controller/design/incoming/Motor Driver.NET`
  (OrCAD netlist, Owner-supplied) and `Motor Driver_G431CBU6_Schematic.PDF` (not yet read line
  by line this pass — findings below are netlist-only unless noted).

## Why this matters
The Owner asked to get the firmware team working on adapting Recoil to this board. Before any
control-loop or driver code is written, the actual hardware wiring needs to be confirmed against
the firmware's baked-in assumptions — guessing at pin mapping or current-sense scaling on a
60-120A power stage is not an acceptable substitute for checking.

## Subsystems that look structurally portable (same architecture, different pin numbers/constants)

**Encoder (I2C).** Reference uses I2C1 (SDA/SCL) for the AS5600 encoder, 12-bit precision.
Custom board's U3 (AS5600L-ASOM) connects SDA/SCL directly to U8 pins 45/46. Same peripheral,
same encoder family. Likely the most portable subsystem — pin AF remap only.

**CAN bus.** Reference uses FDCAN1 + a CAN transceiver. Custom board: U8 pins 33 (CAN_RX) / 47
(CAN_TX) to U2 (TCAN330DCNT). Same peripheral choice. Needs only an alternate-function/pin
verification pass, not a redesign.

**VCP RX/TX swap.** Already an open item (see open_gaps.md, "Resolved 2026-08-30" section) —
netlist confirms U8 pins 39/40 (VCP_RX/VCP_TX) map to what the reference firmware treats as
USART2. This is exactly the item already flagged as "firmware-fixable via USART SWAP register" —
this pass just confirms the pin identity, doesn't change the fix.

**PWM commutation loop rate.** Reference TIM1 config (Period=3999, RepetitionCounter=3 ->
10 kHz commutation per motor_controller_conf.h's own comment) is a clock-math constant, not
wiring-dependent — portable in principle, but Motor Controls Engineer should confirm 10 kHz is
still the right target for this board's actual switching devices (STL220N6F7) and Owner's
current spec once KGR-20260830-01 closes.

## Subsystems with a real architecture difference — need engineering work, not a copy-paste

**Gate driver interface is 6 independent lines, not 3 complementary-PWM channels.**
Reference firmware drives the power stage with TIM1's 3 channels + their hardware-complementary
outputs (CH1/CH1N, CH2/CH2N, CH3/CH3N) — 3 timer channels producing 6 physical signals with
dead-time inserted by the timer itself. This custom board's U4 (STDRIVE101TR) instead has 6
distinct MCU input pins: UH/VH/WH (U8 pins 30/31/32) and UL/VL/WL (U8 pin 2/PC13, 34, 18). Note
UL lands on **PC13** — worth an explicit datasheet check, since PC13 is a restricted-function
pin on many STM32 packages (limited/no timer alternate-function in some parts, different drive
strength, sometimes on a separate power domain) and may not support being a TIM1-complementary
output at all. **Open question for Embedded Firmware Engineer, with datasheet in hand:** does
this board's chosen pin set actually support the reference's "3 complementary timer channels"
PWM generation scheme, or does the driver architecture (6 independent inputs) mean dead-time
must be generated in firmware/GPIO rather than relying on TIM1's hardware complementary-output
feature? This changes the PWM init code, not just pin numbers.

**Current sensing is likely two-stage, not the reference's single internal-opamp stage.**
Reference: shunt -> STM32G4 internal OPAMP1/2/3 (PGA gain, referenced in
motor_controller_conf.h as gain=16) -> ADC1/ADC2 injected channels. Custom board: shunt (R54/
R55/R56, KRL6432E-M-R003-F-T1, confirmed 0.003 ohm, matches the reference's R=0.003 constant)
feeds U4 (STDRIVE101TR)'s own internal current-sense amplifiers first — its OUT1/OUT2/OUT3 pins
connect through a resistor network (R34/R38/R40/R43/R47/R50 and related) — and *separately*,
U8's Curr_fdbk1/2/3_OPAmp+/- pins (9/11, 13/15, 17/19) appear to feed the STM32G431's own
internal opamps as well. Whether this is genuinely a two-stage gain chain (STDRIVE101TR gain
first, MCU opamp second) or the MCU opamp pins are just buffering/level-shifting STDRIVE101TR's
already-scaled output needs the STDRIVE101TR datasheet's current-sense-amp gain equation (it's
in `design/incoming/stdrive101.pdf`, not yet read against this specific question) plus the
actual R34/R38/etc. resistor values from the BOM, worked through together. **This is the single
highest-consequence unresolved item in this whole delta** — `ADC_OPAMP_CURRENT_COEFFICIENT`
directly sets the scale between raw ADC counts and measured phase current; getting it wrong
either desensitizes overcurrent protection or makes the current loop wildly mis-tuned. Do not
carry over gain=16 from the reference without recomputing it for this board's actual chain.

**Bus voltage sense pin is confirmed, but the divider ratio is not.**
PA0 is explicitly labeled "PA0 - BUSV" in the netlist and lands on U8 pin 8 — dedicated ADC
pin, good. But the reference's `ADC_BUS_VOLTAGE_COEFFICIENT` divider ratio ((18+169)/18) is
specific to the B-G431B-ESC1's own resistor values for its 12V-nominal design. This pass didn't
trace which R# resistors form this board's actual divider (needs a schematic read, not just the
netlist's per-component pin list) — needed before `NOMINAL_BUS_VOLTAGE`,
`ADC_BUS_VOLTAGE_COEFFICIENT`, and the over/undervoltage thresholds can be set correctly. Also
gated on KGR-20260830-02 (actual battery voltage still unconfirmed) — the divider ratio and the
threshold values are two separate things that both need real numbers.

## Genuinely unresolved — flagging for Owner/EE, not guessing

**CAN termination control path is unclear from the netlist alone.** U1 (still shown in the
netlist as AS11P2TLRQ — the schematic hasn't been updated to NLAS5123MUR2G yet, only the BOM/
cart; see D-2026-08-31-06) has pin 4 labeled "S1" — almost certainly the switch's digital
select/control input — but nothing in U8's 49-pin list is named "S1" or anything that obviously
reads as its GPIO driver. Separately, U1 pin 3 ("CAN_TERM") ties through a 0-ohm resistor (R26)
to U8 pin 3 — but CAN_TERM itself looks like the analog termination-resistor node (part of the
switched 120-ohm path on the CAN bus), not a logic control signal, which makes a direct MCU GPIO
tie there an odd reading. This needs either the actual schematic drawing (not just the netlist's
per-pin list) or a direct answer from whoever laid this out: which MCU pin, if any, drives U1's
S1 (termination enable/disable), and what does U8 pin 3's connection into the CAN_TERM node
actually do? This is directly relevant to the CAN-termination work already done in
D-2026-08-31-05/06 and should be resolved before firmware writes to whatever pin actually
controls it.

**LAN9252 (SPI EtherCAT PHY) signals — role unclear.** U8 has a full SPI + control-signal set
(PHY_nCS/SCK/MISO/MOSI/nINT/RST/SYNC0/SYNC1, pins 14/22/25-29/38) with no equivalent anywhere in
the reference firmware (which talks to the outside world over CAN only, per BHL's own stack
documentation). The original design review flagged "LAN9252/off-board-module theory for J9/J10
headers" as "confirmed correct" — if that's right, this SPI interface may be driving an
off-board module rather than something this board's own firmware needs to run an EtherCAT stack
for. Needs an explicit Owner/EE answer before deciding whether this is in scope for the firmware
port at all, since it would be a substantial new subsystem, not an adaptation.

**BEMF1/2/3, GPIO_BEMF, STATUS pins — no reference-firmware equivalent found.** Grepped the
entire reference source tree for "bemf"/"back emf"/"sensorless" — zero matches. The reference
firmware has no back-EMF sensing code path at all (makes sense — it has a real position
encoder). These pins exist on this board with no obvious counterpart to port from. Possible
explanations: diagnostic/stall-detection use, a design feature not yet exercised by any existing
firmware, or something else — genuinely don't know. Flagging rather than guessing at what code
should do with them.

**GPIO_BUTTON_Pin — reference-board-only, safe to strip.** The reference firmware configures a
physical pushbutton GPIO that has no equivalent component in this board's BOM or netlist as far
as this pass found. Low-risk item, but should be explicitly removed/stubbed rather than left as
dead code referencing a pin that doesn't exist on this board.

## Recommended next step
Two of the unresolved items (CAN termination control, current-sense gain chain) are exactly the
kind of thing that should be nailed down with real numbers/schematic evidence before any control
or driver code gets written, not discovered by testing on a populated board. Suggest: (1) Owner
or EE confirms the CAN_TERM/S1 control path and the bus-voltage-divider resistor identities from
the schematic (a fast lookup with the drawing open); (2) CKE or Embedded Firmware Engineer pulls
the STDRIVE101TR current-sense gain equation from its datasheet and works it through with the
R34/R38/etc. values already in the BOM; (3) once those two are closed, the well-understood
subsystems (encoder, CAN peripheral choice, PWM loop-rate math) are ready for an Embedded
Firmware Engineer to start the actual port, with the PC13/UL timer-capability question resolved
alongside.
