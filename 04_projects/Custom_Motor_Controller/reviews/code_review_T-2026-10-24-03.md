# Code review T-2026-10-24-03: RX-fault reasons 13 and 14, HW-003 ML flag (CKE, 2026-10-23)

Read-only review of fw master aa97e2a (`Core/Src/main.c` Rx callback, `can_dispatch.c`, `foc_controller.c`, `motor_hal.c`, `as5600.c`, HAL `stm32g4xx_hal_fdcan.c`). No bench, no fw edits. Findings are for Claude Code and the Owner. Not an independent review in the strict sense: same reader family as the author; it adds a second read of the paths, nothing more.

## A. Reason 13 (CAN_RXF_RX_FORMAT), main.c ~1460
- The check rejects non-Standard-ID, Remote and non-Classic frames, then `continue`s (the loop counter still advances, FIFO keeps draining). Logic is correct.
- Reachability: the firmware never calls `HAL_FDCAN_ConfigGlobalFilter` and HAL init does not write RXGFC; `ExtFiltersNbr = 0`; the one standard filter is mask 0/0 (accept all). If RXGFC is at its reset value (0, from the reference manual as I recall it, not verified in the files read), non-matching extended frames go to FIFO0 and remote frames pass the accept-all filter, so an Extended-ID or Remote frame reaches reason 13. An FD frame cannot: `FrameFormat = CLASSIC`, `ProtocolException = DISABLE`, so FD frames are bus errors, not deliveries.
- Confidence: 75% (Moderate-High) on reachability (code plus recalled reset value).
- Bench test (T proposed): read RXGFC over SWD no-halt (expect 0). Then send one Extended-ID frame and one Remote frame from board 1 (needs a host image that can send them) and read SDO 0x240/0x244/0x248: expect reason 13, count 1 per frame, and no mode change or uncommanded output. Board 2 plain image is enough on the target side.
- Observability gap (low): `CANDispatch_reportRxFault` passes frame info 0, so SDO 0x248 shows 0 for reasons 13 and 14. Passing `rx_header.Identifier` (and DLC) for 13 would say which frame; matches the Owner's "more information, easier to troubleshoot" rule (D-FW-2026-10-21-01).

## B. Reason 14 (CAN_RXF_RX_READ_FAIL), main.c ~1448
- `HAL_FDCAN_GetRxMessage` returns an error only if `hfdcan->State != BUSY` or the FIFO is empty. The loop condition checks fill level > 0 immediately before, inside the ISR, and nothing else pops FIFO0. So the failure path is effectively unreachable in normal operation; it is defensive code.
- Consequence if it did occur: `break` leaves the FIFO non-empty and no further notification fires until the next new frame, then the same failure repeats, the FIFO fills and frames are lost (RF0L counted). The fault bit is set, so the host can see it. Acceptable for a defensive path.
- Bench test (proposed, optional): force it by writing `hfdcan1.State` to READY over SWD (no halt), send one frame, expect reason 14 and `break`, then restore State to BUSY and verify normal reception. Risk: if State is not restored the CAN Rx path stays dead until reset; do it with the board DISABLED. Confidence 60% (Moderate) the injection behaves as read.

## C. HW-003 ML flag "left over from an earlier poll" (backlog, D-FW-2026-10-21-02)
- `s_cal_magnet_weak_seen` is cleared at the start of `runCalibrationSequence` and set by `pollEncoderAndCheckFresh` from `MotorHAL_getEncoderStatus()`, which returns the cached `s_encoder.status`. STATUS is read only every 8th poll (`AS5600_STATUS_EVERY_N_POLLS`), and the main loop polls the encoder continuously before calibration starts, so the cached byte at the first calibration poll is at most 8 polls old (about 4 ms at the 2 kHz rate in D-FW-2026-10-09-05). A real leftover from a previous calibration is not possible: the flag is reset per run.
- What does exist: the flag is sticky for the whole run (about 4.6 s). One ML reading anywhere in the sweep rejects it. At a marginal gap (AGC at 127), ML flickering would reject calibrations intermittently. That is the Owner's decision (2026-10-21), not a defect, but it should be known when a rejection appears with a resultant above 0.7.
- Low: `(1U << 4)` at foc_controller.c:292 duplicates `AS5600_STATUS_ML_BIT` in as5600.h (bit 4, matches the 0x33 = ML set record). Magic number, no functional effect.
- Verdict: the backlog candidate can be closed as "not a defect; stale window at most 8 polls". Confidence 80% (High) (code read plus the as5600.c polling logic; no bench).

## Summary for the Owner
No defects found. One observability improvement (frame ID for reasons 13/14), one reachable-but-untested path (13, testable with an Extended-ID or Remote frame from board 1), one effectively unreachable path (14), and one backlog item that can close.
