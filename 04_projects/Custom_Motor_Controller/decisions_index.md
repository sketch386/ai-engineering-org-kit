# Decisions index: Decisions: Custom Motor Controller (library)

One line per entry, built 2026-09-26. Find the ID here, then read only that entry (search its heading) in the listed file. Status: read the entry. New entries: add a row here and the entry to the current month file.

| ID | Date | Title | File |
|---|---|---|---|
| D-2026-08-30-01 | 2026-08-30 | Project opened; Owner-authorized CKE Phase 2 external access | decisions/2026-08.md |
| D-2026-08-30-02 | 2026-08-30 | Design package received; first Design Review Report completed | decisions/2026-08.md |
| D-2026-08-30-03 | 2026-08-30 | Owner responses to Design Review Report; updated bring-up confidence assessment | decisions/2026-08.md |
| D-2026-08-31-01 | 2026-08-31 | 25-unit procurement pass (Mouser primary, Digi-Key fallback) | decisions/2026-08.md |
| D-2026-08-31-02 | 2026-08-31 | Backup BOM: backorder resolution + cost-reduction pass | decisions/2026-08.md |
| D-2026-08-31-03 | 2026-08-31 | STL220N6F7 confirmed as STL180N6F7 replacement (Owner-sourced) | decisions/2026-08.md |
| D-2026-08-31-04 | 2026-08-31 | AS11P2TLRQ / NLASB3157MTR2G: pinout mismatch found (corrects D-2026-08-31-02) | decisions/2026-08.md |
| D-2026-08-31-05 | 2026-08-31 | AS11P2TLRQ replacement: NLASB3157MTR2G has no small-quantity buy path; NLAS5123MUR2G identified and pinout-che | decisions/2026-08.md |
| D-2026-08-31-06 | 2026-08-31 | AS11P2TLRQ replacement APPROVED and ordered: NLAS5123MUR2G, confirmed with primary datasheets (supersedes the  | decisions/2026-08.md |
| D-2026-08-31-07 | 2026-08-31 | Backup BOM extended to 5-board and 10-board low-volume run pricing | decisions/2026-08.md |
| D-2026-08-31-08 | 2026-08-31 | LPS4018-333MRC (L2) replacement candidate identified: Vishay/Dale IFSC1515AHER330M01 — Owner decision requeste | decisions/2026-08.md |
| D-2026-08-31-09 | 2026-08-31 | LPS4018-333MRC (L2) replacement APPROVED by Owner: Vishay/Dale IFSC1515AHER330M01 | decisions/2026-08.md |
| D-2026-08-31-10 | 2026-08-31 | 10-assembly production carts built (DigiKey + Mouser), not checked out | decisions/2026-08.md |
| D-2026-09-01-01 | 2026-09-01 | GRM155R61E105KA12D (C25) replacement APPROVED and purchased by Owner: Taiyo Yuden MSASU105CB5105MFNA01 | decisions/2026-09.md |
| D-2026-09-01-02 | 2026-09-01 | 10-assembly production order PLACED by Owner (DigiKey + Mouser) | decisions/2026-09.md |
| D-2026-09-01-03 | 2026-09-01 | Owner responses to open-issues review: thermal mitigation, next-rev sourcing plan, LED | decisions/2026-09.md |
| D-2026-09-01-04 | 2026-09-01 | KGR-20260830-04: Owner supplied a layout screenshot of Q2-Q7 thermal via stitching | decisions/2026-09.md |
| D-2026-09-01-05 | 2026-09-01 | KGR-20260830-04: Layer 1 + Layer 5 views confirm via stitching lands on a real inner plane; 1oz/1oz copper not | decisions/2026-09.md |
| D-2026-09-01-06 | 2026-09-01 | Owner purchased STLINK-V3SET (SWD debug/programming probe) | decisions/2026-09.md |
| D-2026-09-01-07 | 2026-09-01 | Firmware port delta analysis: Recoil reference firmware vs. Custom Motor Controller | decisions/2026-09.md |
| D-2026-09-01-08 | 2026-09-01 | Firmware direction changed: clean-sheet rewrite (FOC concept only, not a Recoil port); CAN-termination pin con | decisions/2026-09.md |
| D-2026-09-03-01 | 2026-09-03 | CAN protocol decision: keep BHL's protocol, target NVIDIA Jetson Orin Nano Super | decisions/2026-09.md |
| D-2026-09-03-02 | 2026-09-03 | Owner supplied can.c: confirms Standard ID + Classic CAN, but ID bit-packing formula still not located | decisions/2026-09.md |
| D-2026-09-03-03 | 2026-09-03 | Owner supplied can.h: confirms driver interface/types, no new resolution on ID bit-packing | decisions/2026-09.md |
| D-2026-09-03-04 | 2026-09-03 | main.c re-supplied (identical, already on file); two new findings from its FDCAN register values | decisions/2026-09.md |
| D-2026-09-03-05 | 2026-09-03 | RESOLVED: CAN ID bit-packing formula found — CAN_ID = (FrameFunction << 7) / DeviceID | decisions/2026-09.md |
| D-2026-09-03-06 | 2026-09-03 | Claude Code setup delivered; firmware design phase begins (Embedded Firmware Engineer / Motor Controls Enginee | decisions/2026-09.md |
| D-2026-09-03-07 | 2026-09-03 | Build system chosen: STM32CubeIDE built-in (managed build) | decisions/2026-09.md |
| D-2026-09-04-01 | 2026-09-04 | LAN9252 (EtherCAT PHY) pins mapped in CubeMX, unconfigured/reserved; one real conflict flagged (PA6); found a  | decisions/2026-09.md |
| D-2026-09-04-02 | 2026-09-04 | RESOLVED: toolchain is CMake (supersedes D-2026-09-03-07); PA6/OPAMP2 conflict resolved by Owner; full pin swe | decisions/2026-09.md |
| D-2026-09-05-01 | 2026-09-05 | Reserved-pin sweep completed (LAN9252_RST + six BEMF/STATUS/SWO reservations); OPAMP3 found disabled mid-sweep | decisions/2026-09.md |
| D-2026-09-05-02 | 2026-09-05 | RCC/clock: PG10-NRST and PF0/PF1-HSE reviewed; decision to follow BHL/Recoil's exact clock tree (HSI+PLL, HSE  | decisions/2026-09.md |
| D-2026-09-05-03 | 2026-09-05 | SPI2 (LAN9252) invalid parameters found and fixed against LAN9252 datasheet; clock config regenerated clean | decisions/2026-09.md |
| D-2026-09-05-04 | 2026-09-05 | FDCAN1 bit-timing set to match BHL/Recoil reference; exact 1 Mbps confirmed at 160MHz PCLK1 | decisions/2026-09.md |
| D-2026-09-07-01 | 2026-09-07 | Task handoff: current-sense gain chain analysis and OPAMP PGA settings assigned to Embedded Firmware Engineer  | decisions/2026-09.md |
| D-2026-09-07-02 | 2026-09-07 | Current-sense signal chain corrected: STDRIVE101TR has NO internal current-sense amplifier; real gain stage is | decisions/2026-09.md |
| D-2026-09-07-03 | 2026-09-07 | BHL/Recoil's actual OPAMP1/2/3 init code pulled as reference: confirms PGA mode + bias-connect pattern recomme | decisions/2026-09.md |
| D-2026-09-07-04 | 2026-09-07 | KGR-20260830-01 (motor current rating): Owner-directed estimate produced from BHL motor-characterization docs  | decisions/2026-09.md |
| D-2026-09-07-05 | 2026-09-07 | OPAMP1/2/3 PGA gain recommendation computed: G=16, using the D-2026-09-07-04 current estimate against the D-20 | decisions/2026-09.md |
| D-2026-09-07-06 | 2026-09-07 | OPAMP1/2/3 applied in CubeMX: Mode = "PGA Internally connected_IO0_BIAS", Gain = 16 — closes the D-2026-09-07- | decisions/2026-09.md |
| D-2026-09-07-07 | 2026-09-07 | Code generation confirmed clean after OPAMP1/2/3 PGA change (closes the open item flagged in D-2026-09-07-06) | decisions/2026-09.md |
| D-2026-09-07-08 | 2026-09-07 | KGR-20260830-02 (battery chemistry/cell count): Owner-supplied battery confirmed as 6S1P LiPo; D20 TVS margin  | decisions/2026-09.md |
| D-2026-09-07-09 | 2026-09-07 | FDCAN1 message filters: corrected scope (this is not a CubeMX GUI task) + BHL's actual real filter config pull | decisions/2026-09.md |
| D-2026-09-07-10 | 2026-09-07 | StdFiltersNbr=1 applied in CubeMX, code regenerated clean — closes the CubeMX-side prerequisite from D-2026-09 | decisions/2026-09.md |
| D-2026-09-07-11 | 2026-09-07 | Code review of generated `.c`/`.h` files: current-sense signal path has no ADC consumer; FDCAN1 has no NVIC in | decisions/2026-09.md |
| D-2026-09-07-12 | 2026-09-07 | ADC2 enabled and injected-conversion groups added to ADC1/ADC2, closing the current-sense ADC gap from D-2026- | decisions/2026-09.md |
| D-2026-09-07-13 | 2026-09-07 | Second code review pass finds a real gap: TIM1 has no PWM period/trigger configured, so the new ADC injected-c | decisions/2026-09.md |
| D-2026-09-07-14 | 2026-09-07 | TIM1 reconfigured to match BHL's PWM/trigger scheme exactly, closes D-2026-09-07-13's gap | decisions/2026-09.md |
| D-2026-09-07-15 | 2026-09-07 | CAN dispatch architecture (Section 5 Item 5), Part 1/5: hardware filter stays accept-all; all device-ID/broadc | decisions/2026-09.md |
| D-2026-09-07-16 | 2026-09-07 | CAN dispatch architecture (Section 5 Item 5), Part 2/5: SDO read/write kept protocol-compatible with BHL, but  | decisions/2026-09.md |
| D-2026-09-07-17 | 2026-09-07 | CAN dispatch architecture (Section 5 Item 5), Part 3/5: unrecognized FrameFunction values will set the same er | decisions/2026-09.md |
| D-2026-09-07-18 | 2026-09-07 | CAN dispatch architecture (Section 5 Item 5), Part 4/5: dispatch stays in the FDCAN ISR for everything except  | decisions/2026-09.md |
| D-2026-09-07-19 | 2026-09-07 | CAN dispatch architecture (Section 5 Item 5), Part 5/5 (final): current-sense tie-in requires no new protocol  | decisions/2026-09.md |
| D-2026-09-07-20 | 2026-09-07 | RM0440 (Owner-supplied) confirms the Part 4 flash-stall concern with primary-source certainty; STM32G431.pdf's | decisions/2026-09.md |
| D-2026-09-07-21 | 2026-09-07 | Section 5 Item 3 (bus-voltage divider ratio) closed: R68=169k/R76=18k independently re-verified directly again | decisions/2026-09.md |
| D-2026-09-07-22 | 2026-09-07 | : Overnight CAN-dispatch/current-sense draft — syntax-check-only verification, not integration-tested | decisions/2026-09.md |
| D-2026-09-10-01 | 2026-09-10 | : Item 4 sub-decision 1 (watchdog timeout) — adopt BHL's actual mechanism (Option A), more precisely character | decisions/2026-09.md |
| D-2026-09-10-02 | 2026-09-10 | : Item 4 sub-decision 3 (active fault reporting) — stays passive; reserved FrameFunction placeholder added at  | decisions/2026-09.md |
| D-2026-09-10-03 | 2026-09-10 | : Item 4 sub-decision 2 (bus over/undervoltage response) — genuinely still open, no BHL pattern exists to adop | decisions/2026-09.md |
| D-2026-09-10-04 | 2026-09-10 | : PWM generation scheme (Section 5 Item 1) was already resolved 2026-09-07 — correcting an error in my own 202 | decisions/2026-09.md |
| D-2026-09-10-05 | 2026-09-10 | : FOC current/velocity/position control loops and commutation math designed and implemented (clean-sheet), aga | decisions/2026-09.md |
| D-2026-09-11-01 | 2026-09-11 | FOC firmware draft superseded by real-repo integration; parameter divergence logged, not yet reconciled | decisions/2026-09.md |
| D-KB-2026-09-11-02 | 2026-09-11 | FOC draft-vs-integrated divergence (D-2026-09-11-01) confirmed Tier 1; also surfaces a decisions.md/open_gaps. | decisions/2026-09.md |
| D-KB-2026-09-11-03 | 2026-09-11 | Knowledge-sync split confirmed by Owner, with two amendments | decisions/2026-09.md |
| D-KB-2026-09-11-04 | 2026-09-11 | First sync-checklist run (Owner granted `<FW_REPO_PARENT>` folder access); pre-commit hook impleme | decisions/2026-09.md |
| D-KB-2026-09-11-05 | 2026-09-11 | RESTORED 2026-09-12: PCB fab board arrival confirmed (R5 correctly unpopulated); logged seven days after the f | decisions/2026-09.md |
| D-KB-2026-09-11-06 | 2026-09-11 | RESTORED 2026-09-12: firmware repo's open_gaps.md OPEN item for pre-commit-hook activation was overwritten rat | decisions/2026-09.md |
| D-KB-2026-09-11-07 | 2026-09-11 | RESTORED 2026-09-12: "Daily knowledge-log reconciliation" scheduled task confirmed non-functional (cloud-only, | decisions/2026-09.md |
| D-KB-2026-09-11-08 | 2026-09-11 | Cross-reference: firmware repo's post-D-KB-2026-09-11-04 code-review chain fixed ~20 real bugs in the integrat | decisions/2026-09.md |
| D-KB-2026-09-12-01 | 2026-09-12 | Daily cross-repo sync check: blocked again (firmware-repo folder still unreachable, device_bash down); knowled | decisions/2026-09.md |
| D-KB-2026-09-12-02 | 2026-09-12 | Firmware repo now connected; full cross-repo sync checklist run against live firmware repo; hook activation re | decisions/2026-09.md |
| D-KB-2026-09-12-03 | 2026-09-12 | Third pass today: genuine unattended scheduled fire confirms firmware-repo folder still not reachable; root ca | decisions/2026-09.md |
| D-KB-2026-09-12-04 | 2026-09-12 | Full cross-repo sync checklist run, live Owner-initiated ("run it now") after `<FW_REPO_PARENT>` w | decisions/2026-09.md |
| D-KB-2026-09-14-01 | 2026-09-14 | Daily cross-repo sync check: firmware repo still unreachable (same root cause, unresolved since 2026-09-12); l | decisions/2026-09.md |
| D-KB-2026-09-22-01 | 2026-09-22 | Daily cross-repo sync check: firmware repo still unreachable (same root cause); 8-day silent logging gap disco | decisions/2026-09.md |
| D-KB-2026-09-23-01 | 2026-09-23 | Daily cross-repo sync check: first genuine unattended fire to reach both folders — root cause corrected (`perm | decisions/2026-09.md |
| D-KB-2026-09-24-01 | 2026-09-24 | Daily cross-repo sync check: clean pass, both folders reachable without any live-session help, no drift found | decisions/2026-09.md |
| D-KB-2026-09-26-01 | 2026-09-26 | Context-budget restructure approved and executed (both repos) | decisions/2026-09.md |
| D-KB-2026-09-28-01 | 2026-09-28 | context_budget.md S4 amended (condense to summary plus pointer); library open_gaps.md condensed | decisions/2026-09.md |
| D-KB-2026-09-28-02 | 2026-09-28 | XT30 connectors and STM32G431CBU6 MCUs for 10-board build ordered from Amazon (Owner); procurement gaps closed | decisions/2026-09.md |
| D-KB-2026-09-28-03 | 2026-09-28 | Owner: first board assembled, MCU checks pass; 20x Amass XT30(2+2)PB-M.G.B ordered; KGR-20260830-04 set to Medium | decisions/2026-09.md |
| D-KB-2026-09-28-04 | 2026-09-28 | Catch-up log: library open_gaps.md triage (commit 79a6032), recorded after the fact | decisions/2026-09.md |
| D-KB-2026-09-28-05 | 2026-09-28 | Three open items closed on committed fw code / D-2026-09-03-01 (FDCAN filter, FDCAN NVIC, Jetson protocol) | decisions/2026-09.md |
| D-KB-2026-09-28-06 | 2026-09-28 | Cross-ref: fw open_gaps.md library-owned copies (7 sections) replaced with pointers to library (fw D-FW-2026-09-28-01) | decisions/2026-09.md |
| D-KB-2026-09-28-07 | 2026-09-28 | fw/library open_gaps de-dup finished: 6 library-owned fw copies to cross-refs, FDCAN/SPI2 moved to fw-owned, U1 pin 4 + OV/UV D20 lines (fw D-FW-2026-09-28-02) | decisions/2026-09.md |
| D-KB-2026-09-28-08 | 2026-09-28 | nBOOT_SEL item closed on fw HW-017 (STM32G4 bit is nSWBOOT0); "Firmware-owned items" heading renamed; fw open_gaps condensed (fw D-FW-2026-09-28-03) | decisions/2026-09.md |
| D-KB-2026-09-28-09 | 2026-09-28 | Cross-ref check after fw closed 6 open_gaps sections (fw D-FW-2026-09-28-04): no library cross-ref affected; STATE safety next action | decisions/2026-09.md |
| D-KB-2026-09-28-10 | 2026-09-28 | Library design-phase list + gain handoff closed; D-2026-09-10-04 "missing" note withdrawn (fw D-FW-2026-09-28-05); size finding | decisions/2026-09.md |
| D-KB-2026-09-28-11 | 2026-09-28 | context_budget.md S4 amended: short open_gaps cross-ref format, tombstones in open_gaps_tombstones.md, shorter tombstone life held in reserve (fw D-FW-2026-09-28-06) | decisions/2026-09.md |
| D-KB-2026-09-28-12 | 2026-09-28 | Weekly token-efficiency/file-size metrics (measure.py, weekly_metrics.md) and efficiency suggestions added to Friday report; S9 amended | decisions/2026-09.md |
| D-KB-2026-09-29-01 | 2026-09-29 | Owner: KGR-20260912-01 closed (daily sync task retired); one housekeeping decision entry per session per repo (context_budget.md S6 item 6) | decisions/2026-09.md |
| D-KB-2026-09-29-02 | 2026-09-29 | Board 1 bring-up: J1 SWD pinout, NRST/3V3 measured, D4=PB6 active-high, D5=3V3 LED, bad USB cable; PB8-BOOT0 root-cause item opened | decisions/2026-09.md |
| D-KB-2026-10-02-01 | 2026-10-02 | Weekly sync: cross-refs fw D-FW-2026-09-29-01/-10-01-01; CAN_TERM polarity, termination, 3V3 rail facts logged; U1 S1 sub-item closed | decisions/2026-10.md |
| D-KB-2026-10-02-02 | 2026-10-02 | Owner decides D-2026-09-10-03: OV 25.6/25.4 V regen cut; UV 21.0 V warn, 20.0 V debounced latched fault; per-board bus cal; D20 VBR 28.5 V min; BMS item opened | decisions/2026-10.md |
| D-KB-2026-10-09-01 | 2026-10-09 | Weekly sync: cross-refs fw D-FW-2026-10-01-01 motor bring-up; OV/UV decision cross-ref added to fw open_gaps; library-owned U4/SCREF/PC13 facts pointed | decisions/2026-10.md |
| D-KB-2026-10-09-02 | 2026-10-09 | Owner accepts all fw D-FW-2026-10-01-01 firmware decisions; Claude Code <-> library sync via fw CLAUDE.md + fw_inbox.md | decisions/2026-10.md |
| D-KB-2026-10-09-03 | 2026-10-09 | Owner accepts KGR-20260830-01 residual risk for no-load motor runs only (Charter S7); loaded power-up still blocked | decisions/2026-10.md |
| D-KB-2026-10-10-01 | 2026-10-10 | Housekeeping: two root files ingested to Sources/Owner_Chats, agent review-loop proposal filed (EXPERIMENTAL), BHL STATE KGR-20260824-02 drift fixed | decisions/2026-10.md |
| D-KB-2026-10-10-02 | 2026-10-10 | README in filing roles Tier 0 (CKE, Librarian; "README read (rev)" first line); Sources/Owner_Chats and 00_incoming defined | decisions/2026-10.md |
| D-KB-2026-10-10-03 | 2026-10-10 | README-read instruction moved to top of CKE / Knowledge Librarian role files ("Start of every chat") | decisions/2026-10.md |
| D-KB-2026-10-10-04 | 2026-10-10 | Owner bench notes/to-dos home: 04_projects/<project>/owner_notes.md (README Rules line); README-read retest passed | decisions/2026-10.md |
| D-KB-2026-10-10-05 | 2026-10-10 | STATE refresh from fw repo: image f87a90a, HW test statuses, OV/UV implemented in fw (next action now bench cal + HW-002 sweep) | decisions/2026-10.md |
| D-KB-2026-10-10-06 | 2026-10-10 | fw_inbox processed (28 lines); motor mismatch flagged: KGR-20260830-01 estimate names MAD M6C12 150KV, bench motor is MAD 5010 110KV | decisions/2026-10.md |
| D-KB-2026-10-10-07 | 2026-10-10 | Owner: BHL uses MAD 5010 110KV and M6C12 150KV, KGR-20260830-01 estimate is for M6C12, tests on 5010; test first then add limits; BHL firmware works output side (gear_ratio -15) | decisions/2026-10.md |
| D-KB-2026-10-10-08 | 2026-10-10 | Owner accepts CKE recs: output-side host units, CAN_TERM default off + stored flag, SW-only overcurrent now with HW path (VDS monitor + nFAULT) before loaded runs, OV/UV choices | decisions/2026-10.md |
| D-KB-2026-10-10-09 | 2026-10-10 | Bench session brief for Claude Code (bench_session_2026-10-10.md); STATE next action points to it | decisions/2026-10.md |
| D-KB-2026-10-10-10 | 2026-10-10 | Bench results confirmed from fw repo (Test 1 A/B/C, HW-011 pass, fw items 1-3 done); fw_inbox processed; open: UV latch with PWM off, watchdog kick at entry | decisions/2026-10.md |
| D-KB-2026-10-16-01 | 2026-10-16 | Weekly sync: fw D-FW-2026-10-10-09..11 cross-referenced (HW-012 race both orders, 2.0 A peak = sense noise tail); fw_inbox processed (7 lines); Owner questions carried | decisions/2026-10.md |
| D-KB-2026-10-16-02 | 2026-10-16 | Owner: keep 3-tick peak-current rule; board 1 inspected good, plain image after all tests; fw_inbox Processed archived; sync verified; commit both repos | decisions/2026-10.md |
| D-KB-2026-10-23-01 | 2026-10-23 | Weekly sync: fw D-FW-2026-10-19-01..10-21-06 cross-referenced (hardware series closed, HW-003, watchdog phase and I2C fixes merged); fw_inbox processed (15 lines); stale fw open_gaps watchdog line flagged | decisions/2026-10.md |
| D-KB-2026-10-23-02 | 2026-10-23 | Status check and bench test plan, week of 2026-10-26 (no thermal, scope 5 V max) | decisions/2026-10.md |
| D-KB-2026-10-23-03 | 2026-10-23 | Test-planning standard (02_standards/test_planning.md), role pointers, check_test_plans.py; fw test_index.md requested from Claude Code | decisions/2026-10.md |
| D-KB-2026-10-23-04 | 2026-10-23 | Weekend bench plan 2026-10-24/25 filed (baseline, energized watchdog phase on master, code review, HW-003 intermediate gap) | decisions/2026-10.md |
| D-KB-2026-10-23-05 | 2026-10-23 | fw docs/test_index.md created (fw 161c0d6, local); push not possible from this session | decisions/2026-10.md |
| D-KB-2026-10-24-01 | 2026-10-24 | Owner: weekly run may mechanically edit fw docs/ (knowledge_sync.md amended); fw test_index hook and sync_status.ps1 drafted, not installed; 161c0d6 already on origin (report corrected) | decisions/2026-10.md |
| D-KB-2026-10-24-02 | 2026-10-24 | Weekend plan corrected (stale Sunday line, 161c0d6 on origin); index hash reconfirmed by Owner, checker OK | decisions/2026-10.md |
| D-KB-2026-10-30-01 | 2026-10-30 | Weekly housekeeping: 45 fw inbox lines, OV/board-1 cross-refs, tombstone pruning (19 lib, 34 fw) | decisions/2026-10.md |
| D-KB-2026-10-30-02 | 2026-10-30 | Owner accepts merged FAULT-POLICY commits; stall pose-hold and IDLE-vs-DAMPING decisions still open | decisions/2026-10.md |
| D-KB-2026-10-30-03 | 2026-10-30 | Owner: keep stall trip (bench phase), reaction IDLE, loaded runs on bench fixture at 70 % or less of limit | decisions/2026-10.md |
| D-KB-2026-10-30-04 | 2026-10-30 | Bench test plan 2026-10-30 filed (index @ 5ea69a9 confirmed); KGR-20260830-01 and KGR-20261030-01 updated; -11/-12 held on them | decisions/2026-10.md |
| D-KB-2026-10-31-01 | 2026-10-31 | Role routing via subagents and fw_outbox.md; Owner gates defined (role_workflow.md); O1-O4 queued | decisions/2026-10.md |
| D-KB-2026-10-31-02 | 2026-10-31 | Owner delegates decisions to team (owner_delegation.md); open_questions_for_owner.md; testing never waits on Owner | decisions/2026-10.md |
| D-KB-2026-10-31-03 | 2026-10-31 | Delegation safeguards loosened: concurrence advisory, envelope = defaults (owner_delegation.md) | decisions/2026-10.md |
| D-KB-2026-11-01-01 | 2026-11-01 | Housekeeping: fw_inbox 12 lines processed; -02,-04..-09 pass, -03 partly; OB-01 closed, OB-02..05 queued; Owner list updated | decisions/2026-11.md |
| D-KB-2026-11-01-02 | 2026-11-01 | Chief Engineer: keep_pi accepted (conditional); -03 abort rule; SW overcurrent trip must scale with limit before clamped runs (G2); -11 interim abort 60 C / +20 C, CE-2 for -11 only; -12 held; KGR-20261030-01 research | decisions/2026-11.md |
| D-KB-2026-11-01-03 | 2026-11-01 | Chief Engineer approves -10 gate limits, -11 step 0 (1.0 rad/s), -09 scope rule (stop 25.6 V, no step-up 26.0 V, 30 rad/s first), probe spec; corrects 25.8 V 'OV cut' wording; KGR-20261101-01 filed | decisions/2026-11.md |
| D-KB-2026-11-01-04 | 2026-11-01 | Housekeeping: fw_inbox 7 lines processed (OB-02..06 done: trip scales with limit, stall params runtime, keep_pi in tested image, step-0 free-rotor 1.395 rad/s); outbox closed | decisions/2026-11.md |
| D-KB-2026-11-01-05 | 2026-11-01 | Chief Engineer: G2 met; -11 step 0 = at most 2 counts (1.395 rad/s), 3 counts fail; -10 proceeds without FET marking; -11 release conditions; OB-07..10 queued | decisions/2026-11.md |
| D-KB-2026-11-01-06 | 2026-11-01 | Housekeeping: Owner confirms STL220N6F7 installed on board 2 (BOM stale); -10 limits unchanged | decisions/2026-11.md |
| D-KB-2026-11-01-07 | 2026-11-01 | Housekeeping: fw_inbox 5 lines processed (OB-07..10 done: stall unfiltered, torque-limit term verified, 0.35 A hold mode, Owner session kit); outbox closed | decisions/2026-11.md |
| D-KB-2026-11-01-08 | 2026-11-01 | Chief Engineer: stall limitation accepted; SWD limit with 0x254 = 1.000 A go/no-go; step 0 records rest angle; OB-11; plan waits on Owner scope session; fw push stays with Owner | decisions/2026-11.md |
| D-KB-2026-11-01-09 | 2026-11-01 | Housekeeping: fw_inbox 2 lines (OB-11 scripts done: 0x254 go/no-go, reboot abort, step-0 rest angle; fw 5831c44/d46fe58 pushed by Owner); Q4 answered; queue empty | decisions/2026-11.md |
| D-KB-2026-11-01-10 | 2026-11-01 | Chief Engineer: Owner's 90 degree hard stop accepted as an addition to the rotor clamp (-11b/-12b if no clamp); first-contact characterization gate; torque-unit scale to confirm; OB-12..14 | decisions/2026-11.md |
| D-KB-2026-11-01-11 | 2026-11-01 | Housekeeping: fw_inbox 4 lines (OB-12..14 done: no position limit, torque units trap, stop scripts dry run); outbox closed | decisions/2026-11.md |
| D-KB-2026-11-01-12 | 2026-11-01 | Chief Engineer: stop step 0 unpressed (64 counts provisional), no position limit for bench, units table, gearbox rating rule (datasheet or Owner statement >= 1.23 Nm); OB-15 | decisions/2026-11.md |
| D-KB-2026-11-01-13 | 2026-11-01 | Housekeeping: fw_inbox 1 line (OB-15 done: integrator resets on mode entry, boot no-drive confirmed, unpressed stop step 0, units table); queue empty; gearbox may be 3D-printed (no datasheet) | decisions/2026-11.md |
| D-KB-2026-11-01-15 | 2026-11-01 | Stop current-ramp plan filed as DRAFT (bench_test_plan_2026-11-01_stop_current_ramp.md); CE: ceiling 1.0 A, L table 0.5..1.5 A for -03, rating basis, housing 45 C / winding 50 C aborts, -11b soak first; OB-16..19; KGR-20261101-02 updated | decisions/2026-11.md |
| D-KB-2026-11-01-16 | 2026-11-01 | Housekeeping: Owner states mounting (housing clamped, output tab hits the stop); bracket flex minor; contact radius still needed | decisions/2026-11.md |
| D-KB-2026-11-01-17 | 2026-11-01 | Housekeeping: fw_inbox 5 lines (OB-16..19 done: 0x254 table 5/5, stoprun S1..S4, runlog columns); stop plan Rev 1, index hash filled | decisions/2026-11.md |
| D-KB-2026-11-01-18 | 2026-11-01 | Chief Engineer adopts Failure Analysis changes: stop plan Rev 2 (stiffness/creep/fast iq/permanent set/poll aborts, one end, go/no-go points); OB-20..23; -01 blocker list | decisions/2026-11.md |
| D-KB-2026-11-01-19 | 2026-11-01 | Chief Engineer approves free-travel test T-2026-11-01-00 between the stops (hand end-mapping, 2 rad/s, 5 deg hard abort); -10/-09 need rotor free of gearbox; OB-24..27; plan Rev 3 | decisions/2026-11.md |
| D-KB-2026-11-02-01 | 2026-11-02 | Housekeeping: fw_inbox 5 lines (OB-20..23 done: abort latency 209 ms, torque held 983 ms then DAMPING/0x40 latch, guards live, stopramp Rev 2); outbox updated | decisions/2026-11.md |
| D-KB-2026-11-02-02 | 2026-11-02 | Chief Engineer: fast iq band 0.075..0.20 A + instant guards, 10 Hz poll, -00 in POSITION mode only, power-cycle rule after watchdog; stop plan Rev 4; OB-28, OB-29 | decisions/2026-11.md |
| D-KB-2026-11-02-03 | 2026-11-02 | Housekeeping: fw_inbox 8 lines (OB-24,25,27,29 done: hand-turn travel 89.6 deg, freetravel.py, guard sigma, latency 171 ms; coupled 0.35 A pulse does not move output); OB-26/28 pending | decisions/2026-11.md |
| D-KB-2026-11-02-04 | 2026-11-02 | Chief Engineer: -00 ramp cap 1.5 rad/s and speed aborts, 8-row guard, breakaway pulse ladder and -00 iq rungs, session order A/B/C; stop plan Rev 5; OB-30..32 | decisions/2026-11.md |
| D-KB-2026-11-02-06 | 2026-11-02 | Housekeeping: Owner photos of the stop fixture (adapter arm swings into the black stop blocks; motor label 110KV); photos not yet filed | decisions/2026-11.md |
| D-KB-2026-11-02-07 | 2026-11-02 | Housekeeping: Owner photos filed in Sources/Owner_Photos/ (new folder, README rule); adapter fixed by six screws; blocks hold the actuator and act as stops; screw check added | decisions/2026-11.md |
| D-KB-2026-11-02-08 | 2026-11-02 | Housekeeping: fw_inbox 8 lines re-appended after a lost write (OB-30..32 done: 8-row guard, replay 0 false trips, breakaway ladder script, Session A checklist draft); fw commit 5c04998; outbox header corrected | decisions/2026-11.md |
| D-KB-2026-11-02-09 | 2026-11-02 | Chief Engineer: 26 ms guard exposure accepted; replay gap closed in Session A; ladder thresholds (0.1 deg motion, 1.0/3 deg stops); checklist review incl. shutdown order; OB-33..35; plan Rev 6 | decisions/2026-11.md |
| D-KB-2026-11-02-10 | 2026-11-02 | Housekeeping: fw_inbox 5 lines (OB-33 ladder/freetravel thresholds, OB-35 checklist draft; fw 164aec7 local); outbox updated; checklist filed | decisions/2026-11.md |
| D-KB-2026-11-02-11 | 2026-11-02 | Chief Engineer: checklist approved with edits (emergency override, 0.8 A spin limit), SAFE TO POWER DOWN first, no second hand map (new -00 start check), dry run first; OB-36, OB-37; plan Rev 7 | decisions/2026-11.md |
| D-KB-2026-11-02-12 | 2026-11-02 | Housekeeping: Owner says the supply may stay at 22 V / 1 A with relays open for dry runs (state now unconfirmed); L11 answered | decisions/2026-11.md |
| D-KB-2026-11-02-13 | 2026-11-02 | Owner scope change: no thermal testing, witness marks or labelled ends; Chief Engineer re-plan (time budgets, touch check, -11/-11b dropped, -12 time-capped exception, build yes/no question); OB-38..40; stop plan Rev 8 | decisions/2026-11.md |
| D-KB-2026-11-02-14 | 2026-11-02 | Chief Engineer adopts Failure Analysis changes (persisted caps, slip checks, cold 5010 resistance, -12 guard variant, -03 release); residual-risk acceptance recorded; OB-41..44; stop plan Rev 9 | decisions/2026-11.md |
