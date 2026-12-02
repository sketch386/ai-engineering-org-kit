# Bench test plan, weekend 2026-10-24 and 2026-10-25 (CKE, D-KB-2026-10-23-04, rev 2)

Slice of `bench_test_plan_2026-10-26.md`. Board 2 only, no load, firmware testing phase (D-FW-2026-10-21-02). Test names follow `02_standards/test_planning.md`.

Index checked: fw docs/decisions_index.md, docs/hardware_validation_issues_index.md and docs/test_index.md @ 161c0d6, 2026-10-23 (hash reconfirmed as latest by Owner 2026-10-24 10:24)

## Status (2026-10-23 22:11)
Owner said T-2026-10-24-01, -02, -03 were run. Claude Code answered on -01: not run as a combined test. Done separately and recorded: plain master 72168 B flashed 2026-10-21, halted verify, config page identical (gain 0.9842, flux word 0x3fa5c602), error 0, DISABLED, encoder raw 0x05f4 STATUS 0x67, all read over SWD. DMM vs bus reading was done at 20.5, 22, 25 V idle on the 10-19 build (D-FW-2026-10-19-02). Not done: DMM points at 20 V on the current build, a fresh RX-fault SDO read (0x240/0x244/0x248) after a plain flash, any SDO-based smoke from a host, and a file backup of the config page. No result is filed for -02 or -03. T-02 was measured on the branch only; T-03 not done. Treat all three as NOT RUN until results are filed (Charter S15). HW-003 testing closed by the Owner.
T-2026-10-24-01 reading path: SWD no-halt reads are acceptable; an SDO read needs a host (board 1) and counts as an extra check.

## Equipment limits
DMMs, oscilloscope (5 VDC max, not needed this weekend), ST-LINK V3SET + OpenOCD, current-limited supply. No thermal camera. Bus read with the DMM at the board terminals. Rules as 2026-10-19: rotor free, bus 26.0 V max, 0.3 A PWM off / 1.0 A spin, abort PWM off first, restore the plain build and compare config page 0x0801F800 after any hook image. Never `verify_image` on a running target (D-FW-2026-10-21-03).

## Already tested, do not repeat
Bus gain and thresholds (D-FW-2026-10-10-01/-04); rails idle (D-FW-2026-10-19-02); HW-003 good, forced-threshold and weak-field cases (D-FW-2026-10-21-01); I2C hang fix, stuck-bus matrix 7/7 on the merged build (D-FW-2026-10-21-06); watchdog phase 16/16 on the branch (D-FW-2026-10-21-05).

## Untested per index (from the "Not tested" lines of D-FW-2026-10-21-01 and -05)
- Energized watchdog phase on the merged master build (-05: the merged image only had the stuck-bus matrix).
- RX-fault reasons 13 and 14, code-read only (D-FW-2026-10-21-04).

## Saturday 2026-10-24
**T-2026-10-24-01 Baseline smoke (about 30 min).** Back up config page 0x0801F800 first (expect gain 0.9842, flux offset word 0x3fa5c602). Flash plain master, `halt`, `verify_image`, `resume`. DMM at the board terminals vs SDO 0x100 at 20, 22, 25 V. Read the error word, RX-fault SDOs 0x240/0x244/0x248, encoder raw and status (expect STATUS 0x67). Pass: config page identical, error 0, RX-fault count 0, encoder healthy, DMM and SDO within 0.1% (proposed, matches D-FW-2026-10-19-02).

**T-2026-10-24-02 Energized watchdog phase on merged master (about 45 min).** Status 2026-10-23 (Claude Code): the measurement was run 2026-10-21 on branch `wdt-phase-at-entry` (16 old, 16 fixed), not on merged master. Re-run `host_wdtphase` on the merged master hook build: `mkhook.sh`, flash, 16 trials, board already running and DISABLED or IDLE (the template does not reset the target; a reset mid-I2C read can hang the encoder bus), then restore the plain image and compare the config page. Supply 22 V, current limit 1.0 A (as -05), shaft free. The template aborts on 3-tick phase current over 3 A, bus outside 21.5 to 25.0 V, or abort.flag. Pass: first window 998 to 1004 ms in all 16, mode 0x02, error 0x40. Peak current is a sanity figure, not a limit: the CSV (`watchdog_phase_board2_2026-10-21.csv`) shows 3-tick peak 0.29 to 0.35 A on the fixed branch and 0.29 to 0.41 A on the old code; expect the same order.

**T-2026-10-24-03 Code review, no bench. DONE 2026-10-23 (CKE), findings in `reviews/code_review_T-2026-10-24-03.md`: no defects; reason 13 reachable with an Extended-ID or Remote frame (bench test proposed); reason 14 effectively unreachable; ML-flag item can close; frame ID missing for 13/14 (observability).** Original scope: Status 2026-10-23 (Claude Code): not done; Claude Code only read these paths while writing them, which is not an independent review. Reasons 13 and 14 are the Rx callback read-fail and format cases, never exercised on hardware. RX-fault reasons 13 and 14 in the Rx callback path, and the HW-003 ML flag left over from an earlier poll (backlog, D-FW-2026-10-21-02). Output: findings list, no fw edits.

## Sunday 2026-10-25
No bench test planned. T-2026-10-25-01 (HW-003 at the intermediate gap with the checks) was dropped on the Owner's word that HW-003 testing is complete. Basis: ten calibrations at that gap (AGC 127, STATUS 0x27, resultant 0.770 to 0.782) are already in D-FW-2026-10-21-01 and sit inside the accept range of both checks. The fw entry still lists it as "not tested", so Claude Code should record the Owner's closure of HW-003 in the HW index.
T-2026-10-24-03 (code review) is already done (2026-10-23), so Sunday is a spare day for Saturday overruns. Optional only if time and the method is agreed with Claude Code: RX-fault reason 13 with an Extended-ID or Remote frame from board 1, after reading RXGFC over SWD (expect 0); not planned, no ID assigned.

## Not this weekend
CAN bus-off recovery (method not agreed), watchdog trip in torque/current modes, HW-012 current/damping (template extension), a second resultant-below-0.5 failure case (no controlled method; do not stall the shaft by hand), HW-001, HW-005 gate scope, loaded runs, thermal.

## Close-out
Plain image on board 2, config page compared with the Saturday backup, one D-FW entry per test, HW index rows, fw_inbox line per item, STATE refresh by the next CKE run.

Confidence: 85% (High) the untested list matches the fw entries; 60% (Moderate) on the proposed criteria and the time estimates.
