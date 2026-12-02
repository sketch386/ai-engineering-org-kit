# Bench session brief, 2026-10-10 (Owner at the bench, Claude Code at the PC)

Source: bench test plan rev 2 (Claude Doc "Custom Motor Controller: Bench Test Plan 2026-10-10"), decisions D-KB-2026-10-10-07 and -08. Claude Code cannot open that doc; this file is what it needs. Board 2 only. No loaded runs. Bus 26.0 V maximum (D20 TVS standoff 26 V, bulk caps 35 V). Supply current limit 0.3 A with PWM off, 1.0 A for spin runs. Motor MAD 5010 110KV, no load, 20 rad/s or less.

## Roles
- Owner: sets the supply, reads the DMM on the board's bus terminals (not at the supply), tells Claude Code each reading.
- Claude Code: reads the board over SWD/OpenOCD (or CAN SDO if a host exists), logs, computes, flags anything unexpected. Do not flash, change firmware, or command motion without telling the Owner first.

## Test 1 Part A: per-board bus calibration
1. Supply 22.0 V, motor idle, PWM off. Confirm SDO 0x200 (bus gain) reads 1.0. Read SDO 0x100 (bus voltage).
2. Owner gives the DMM reading. Gain = DMM / SDO 0x100 reading. Must be 0.9 to 1.1 (writable range). Report it to the Owner before writing.
3. Write the gain to SDO 0x200 and store it. Method is yours (CAN SDO via a host board if one exists, else OpenOCD RAM write plus the existing flash-store path). Tell the Owner which before doing it.
4. Power cycle. Confirm the gain persisted and SDO 0x100 now matches the DMM.
5. Check the corrected reading against the DMM at 20 V and 25 V. Report the error at each.

## Test 1 Part B: threshold sweep, PWM off
Owner steps the supply 0.1 V near each threshold, 0.5 V elsewhere. Poll bus reading, error flags, warning/fault state and current-limit scale about every 100 ms and write a CSV with timestamps; Owner calls out each DMM value. Expected (fw D-FW-2026-10-09-21, library D-KB-2026-10-02-02): UV warning below 21.0 V (clears 21.2 V, limit x0.5); UV fault below 20.0 V held 300 ms (latched, entry refused); latch releases above about 21 V with fault cleared; OV above 25.6 V (clears 25.4 V, regen cut, flag 0x80, no trip). Also check entry refusal below 20.0 V and while latched at 21.0 V or lower. Report each crossing as DMM volts against the expected value.

## Part C (only on the Owner's go)
Motor free at 20 rad/s, supply limit 1.0 A, lower the supply through 21.0 V then 20.0 V. Watch the warning limit, the 500 ms ramp and outputs off. A bench supply cannot sink regen; OV flags during braking are a supply limit.

## Session end
- fw: one D-FW ID per decision; update HW-002 status in `docs/hardware_validation_issues_index.md`.
- Library: append one line per item to `fw_inbox.md` (calibration gain per board, threshold crossings against DMM, anything unexpected).
- fw `CLAUDE.md` Constraints still say overcurrent philosophy is open and current-loop limits are placeholders. Library D-KB-2026-10-10-08 and -07 now decide: test first then add limits; software trip only until a hardware path is added before loaded or M6C12 runs. Update those lines.

## Queued for Claude Code after Test 1 (D-KB-2026-10-10-08)
1. Host units output side: `gear_ratio` with sign stored.
2. CAN_TERM: default off, stored flag, SDO-settable.
3. CAN burst host build for the second controller, plus an Rx drain-cap counter on board 2 (Test 4, HW-011/012).
