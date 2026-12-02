# Bench test plan, week of 2026-10-26 (CKE, D-KB-2026-10-23-02, rev 2 after full check against the fw records)

Phase: firmware testing, find and fix bugs (D-FW-2026-10-21-02). Board 2 unless stated. Basis: fw master aa97e2a, fw `decisions/2026-10.md`, HW index, `bench_test_plan_2026-10-19.md` (fw).

Index checked: fw docs/decisions_index.md, docs/hardware_validation_issues_index.md and docs/test_index.md @ 161c0d6, 2026-10-23

## Equipment limits
DMMs, oscilloscope (5 VDC max), ST-LINK V3SET + OpenOCD, current-limited supply, board 1 as CAN host (Saleae Logic Pro 16 appears in the fw records; 3.3 V signals only). No thermal camera: no thermal result this week, KGR-20260830-04 stays open. No scope on the 22 V bus or gate nodes (DMM at board terminals). Global rules as 2026-10-19: no load, rotor 20 rad/s or less for UV runs, bus 26.0 V max, 0.3 A PWM off / 1.0 A spin, abort PWM off first, restore plain build and compare config page 0x0801F800 after any hook image.

## Already tested, do not repeat (checked 2026-10-23)
Bus gain and thresholds (D-FW-2026-10-10-01/-02/-04, UV latch, ramp, refusal and release at 20 rad/s); rails idle (-19-02); TIM1 pins (-19-01); CAN burst, two-node, termination (-10-08, -20-01); HW-012 race velocity, position, torque, both orders (-10-09/-11, -20-02); I2C hang fix and watchdog phase (-21-05/-06, merge equals tested branch); encoder gaps 2 to 9 ms and 25 min soak at 95 rad/s (-09-36/-37); 28 min host soak (-09-28); overcurrent and overspeed trips (-09-12/-13/-32); torn, blank, CRC-bad config to defaults (-09-30); IWDG reset (-09-26); watchdog trip in position mode (-09-25); RX-fault 17/17 cases (-21-04); HW-003 reject cases (-21-01).
"UV latch with PWM off" in STATE is an Owner spec question, not a test: the latch is not reachable with the bridge off (-10-02), and was tested at 20 rad/s (-10-04).

## Genuinely untested, in priority order
1. **CAN bus-off recovery** (D-FW-2026-10-09-29). Recovery was never exercised: no second node existed then. Two boards exist now. Method needs Claude Code and the Owner to agree first (shorting CANH-CANL needs the transceiver datasheet; bit-rate mismatch from board 1 is the safer idea). Pass (proposed): bus-off seen (PSR.BO), CAN_ERROR_TX_FAULT latched, node rejoins after 128 x 11 recessive bits, traffic resumes, no uncommanded output.
2. **Watchdog trip in torque and current modes**, plus the DAMPING release window on MCU pins in those modes (only velocity measured, position by state only). Likely the same ISR path, so low expected yield. Pass (proposed): DAMPING with 0x40 about 1.0 s after the last frame; window recorded as a finding.
3. **HW-012 remaining**: current and damping modes and FUNC_FLASH load. Needs the `host_race` template extended for those modes (Claude Code). Same criteria as 2026-10-10.
4. **HW-003 second independent failure case** on board 2 (index says untested), e.g. a different failure than forced and weak-field.
5. **Code review: DONE 2026-10-23** (`reviews/code_review_T-2026-10-24-03.md`). New bench candidate from it: RX-fault reason 13 with an Extended-ID or Remote frame from board 1, after reading RXGFC over SWD (expect 0). SW-008/019/020/027/036 still wait on Owner fault-policy decisions.

## Suggested week
Mon: baseline smoke after flashing plain master (verify_image halted, config page identical, DMM vs SDO 0x100 at 20/22/25 V, SDO 0x240..0x248 zero, one energized `host_wdtphase`), then item 5 review. Tue: item 1 method agreed, then run. Wed: item 1 finish, item 4. Thu: item 3 once the template is extended, item 2. Fri: close-out (plain image, config page compare, D-FW entry per test, fw_inbox lines, STATE).

## Not possible this week
HW-001 (KGR-20260830-01), HW-005 gate-node scope, OV regen cut under real regen, any loaded run, thermal.

## Drift found while checking
fw `open_gaps.md` last bullet says the encoder gap fix (wip/encoder-gap-coast) is "not yet bench verified", but D-FW-2026-10-09-36/-37 record it tested and in master. Claude Code to correct (fw-owned).

Confidence: 85% (High) that the "already tested" list matches the fw decision index (read from the index rows and entries); 60% (Moderate) on items 1 to 4 method and every "proposed" criterion.
