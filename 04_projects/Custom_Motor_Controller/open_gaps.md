# Open Gaps — Custom Motor Controller

> Closed entries moved to `open_gaps_archive.md` on 2026-09-26 (context_budget.md S4). Search either file by ID.
> Condensed 2026-09-28 (context_budget.md S4 item 5, D-KB-2026-09-28-01): open sections are summaries; full text in the archive under the same heading + [full text, condensed 2026-09-28].

> Tombstones for resolved items (removed after 30 days) are in `open_gaps_tombstones.md` (context_budget.md S4 items 1-2).

## Formal KGRs (see 00_company/kgrs/)
- KGR-20260830-01 (High; register: Researching since 2026-09-07, D-2026-09-07-04): per-phase continuous/peak current. EXPERIMENTAL
  estimate only. Blocks final current limits, PGA coefficient, KGR-20260830-04. Closes by Owner spec or bench characterization.
- KGR-20260830-04 (Medium, Owner 2026-09-28, D-KB-2026-09-28-03): is 1oz copper + via stitching under
  Q2-Q7/shunts sufficient. Stitching to inner plane confirmed (D-2026-09-01-03/04/05). Gated on KGR-20260830-01; closes by thermal camera at first loaded power-up.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## Lower-priority open items (not filed as full KGRs)
Open, low priority, blocks nothing: upstream BMS/fuse documentation for the daisy-chain power bus; exact AS11P2TLRQ datasheet
(NLASB3157-D.pdf on file is a same-category reference only); Murata resonator part-number mismatch (netlist CSTCE vs BOM CSTNE).
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28]; prior summary: same heading + [summary superseded 2026-09-28, D-KB-2026-09-28-08].

## Relationship to BHL

Unchanged from `scope.md` — this remains a candidate design under review, not an
adopted BHL component. See `04_projects/Berkeley_Humanoid_Lite/open_gaps.md` for the
cross-reference.

## UPDATED (2026-09-01): Owner's next-revision plan for obsolete/long-lead-time parts
Open (design-level, next PCB rev, D-2026-09-01-03): replace obsolete/long-lead parts rather than re-source them: STM32G431CBU6,
SMM4F26A-TR, AS5600L-ASOM, XT30(2+2)PB-M.G.B. U3 moves to an SPI ams OSRAM angle sensor (AS5047P/AS5048A class; new footprint + I2C-to-SPI
firmware change; no part selected). LED LNJ347W83RA: Owner sources replacement; recheck series resistor before assembly (carried from the
closed procurement section, D-KB-2026-09-28-02). Blocks nothing in the current 10-board build.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## NEW (2026-09-01): Firmware port delta — reference Recoil firmware vs. this board's actual wiring
Recoil-vs-board wiring delta (D-2026-09-01-07); pin findings in `firmware_port_delta.md` stay valid reference. Still open from this list:
purpose of BEMF1/2/3, GPIO_BEMF, STATUS pins (no Recoil equivalent). Other items: CAN termination resolved and LAN9252 deferred
(D-2026-09-01-08), current-sense and bus-voltage items tracked in later sections and the archive.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## UPDATED (2026-09-01): Firmware direction changed to clean-sheet rewrite; two of the three port-delta items resolved/deferred
Decided (D-2026-09-01-08): clean-sheet FOC firmware, not a Recoil derivative. CAN termination control RESOLVED (Owner); LAN9252 DEFERRED.
Still open: BEMF/STATUS pin purpose. Jetson Orin Nano Super host-protocol question RESOLVED 2026-09-28 (D-KB-2026-09-28-05):
D-2026-09-03-01 keeps BHL's CAN protocol with the Jetson as host.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## UPDATED (2026-09-07): Current-sense gain chain — topology corrected, still not closed; new sub-item: OPAMP Mode likely needs to change from Standalone to PGA
Only gain stage is the MCU's OPAMP1/2/3 via R64/67/80 level-shift off shunts R54/55/56 (D-2026-09-07-02). Open: (1) CubeMX OPAMP Mode
Standalone vs PGA (netlist has VINM grounded; Owner's CubeMX change, not actioned as of entry); (2) PGA gain and ADC-to-amps coefficient,
tied to KGR-20260830-01. Blocks trusted current-loop scaling.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## UPDATED (2026-09-07): KGR-20260830-01 (motor current rating) — Owner-directed estimate now available; OPAMP PGA gain selection unblocked (still needs bench validation to fully close)
Owner-directed estimate (D-2026-09-07-04): ~10-15 A continuous / ~25-35 A peak per phase, MAD M6C12 150KV, EXPERIMENTAL. KGR stays
Researching. Enough to pick a PGA gain for ~30 A full scale (D-2026-09-07-02/03). Close via bench thermal test on hardware.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## NEW (2026-09-07): D20 TVS standoff margin now thin (~3.1%), not exceeded — spun off from the now-closed KGR-20260830-02
D20 (SMM4F26A, 26 V standoff) vs 6S1P 25.2 V max (D-2026-09-07-08): margin ~3.1%, not exceeded. Needs Independent Design Reviewer:
accept, or upsize next rev. Not a bring-up blocker. Minor: bus-voltage divider ~34.3 V full scale is 1.36x oversized.
2026-10-02 (D-KB-2026-10-02-02): SMM4F26A VBR 28.5 V min at 1 mA (ST datasheet Rev 6); OV trip 25.6 V stays under 26 V VRM. Reviewer call still open.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## NEW (2026-09-10): FOC current/velocity/position control loops designed and implemented (clean-sheet) — two new coordination/knowledge items surfaced
FOC loops implemented (D-2026-09-10-05, `firmware_drafts/2026-09-10_foc_control_loop/`). Open: KGR-20260910-01 rotor+load inertia
(gates velocity/position gains; placeholders shipped); `MotorHAL_Feedback` lacks mechanical position/velocity (software stand-in, not power-cycle
persistent); voltage-limited base speed ~2049-2326 RPM vs naive ~3780 RPM, relevance depends on an actuator speed requirement not on file.
2026-10-09 cross-ref (D-KB-2026-10-09-01): fw D-FW-2026-10-01-01 identified rotor J and measured Kt, retuned velocity gains; load inertia still open.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## UPDATED (2026-10-02): Item 4 sub-decision 2 — bus OV/UV thresholds + response DECIDED (D-KB-2026-10-02-02); fw implementation and calibration open
DECIDED 2026-10-02 (Owner, D-KB-2026-10-02-02): OV 25.6 V trip / 25.4 V clear, regen cut; UV 21.0 V warning, 20.0 V debounced latched fault, ramp down.
Open: fw implementation (SW-008/SW-019/SW-020 OV/UV parts, fw-owned) and HW-002 test; per-board bus-voltage gain calibration (R68/R76 tolerance not on file).
2026-10-09 (D-KB-2026-10-09-01): fw D-FW-2026-10-01-01 has the trip mechanism with thresholds 0 (not yet set to these values).
2026-10-30 (D-KB-2026-10-30-01): fw D-FW-2026-10-09-21 implemented OV/UV; HW-002 energized OV regen cut tested at 25.8 V on board 2 (fw D-FW-2026-10-30-06); board-1 bus gain calibration still open.
History: D-2026-09-10-03; 2026-09-28 D20 window line (D-KB-2026-09-28-07). Full text: `open_gaps_archive.md`, same original heading + [full text, condensed 2026-09-28].

## OPEN (2026-09-11): firmware_design_kickoff.md stale copy — fixed this pass, recurrence still possible
Stale fw copy fixed (D-KB-2026-09-11-04) and re-checked identical 2026-09-12 (D-KB-2026-09-12-02). Kept OPEN as a standing reminder
until `firmware_design_kickoff.md` drift has an automated check, as `decisions.md` IDs do.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## NEW (2026-09-12): Cross-reference — firmware repo's second/third/fourth independent verification passes and two new issue-log files post-date this file's last firmware-side pointer
Pointer (D-KB-2026-09-12-04): fw D-FW-2026-09-11-14..D-FW-2026-09-12-04, ~30 defects fixed incl. AS5600L I2C address 0x36 to 0x40
and CAN error-bit collision (D-FW-2026-09-12-02). New fw logs `software_issues.md`, `hardware_validation_issues.md`. Open: `knowledge_sync.md`
ownership map omits them (low). Owner-pending fw items SW-008/SW-019/SW-020, tracked in fw repo.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## NEW (2026-09-23): Cross-reference — firmware repo's fifth independent verification pass and 19 follow-up fixes post-date this file's last firmware-side pointer
Pointer (D-KB-2026-09-23-01): fw through D-FW-2026-09-13-08; SW-023..SW-053 RESOLVED except Owner-pending SW-008/SW-019/SW-020;
HW-012..HW-016 await bench testing. Detail in fw `docs/decisions.md`, `software_issues.md`, `hardware_validation_issues.md`.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].

## OPEN (2026-09-29): PB8-BOOT0 state at reset — why factory option bytes booted system memory (D-KB-2026-09-29-02)
- Default nSWBOOT0=1 samples PB8-BOOT0; board 1 booted 0x1FFF4B14/0x20000000 until option bytes set (HW-017). Check PB8 net on Rev A schematic; Rev B pull-down candidate. Workaround: set option bytes on every chip. Owner.
- Cross-refs (D-KB-2026-10-02-01): fw D-FW-2026-09-29-01 (HAL_Delay stall was the boot source); fw D-FW-2026-10-01-01 (board 2 already had HW-017 option bytes; PB8 net still unchecked).

## OPEN (2026-10-02): Pack cell-level protection — bus-only sensing cannot see a weak cell (D-KB-2026-10-02-02)
6S 5000 mAh LiPo. Controller UV is pack-level; a weak cell can be under 3.2 V at 20 V bus. Owner: does the pack have a BMS? If not, cell monitor or pack protection. Owner.
2026-10-02 Owner: pack has NO BMS (bare LiPo). Nothing upstream limits pack fault current (board has no fuse/PTC, Design Review 2026-08-30 item 6). Open: Owner to pick protection (CKE options in chat: inline pack fuse + balance-lead alarm now; BMS or cell monitor sized after KGR-20260830-01).
2026-10-02 Owner: noted as open, NOT a testing blocker. Candidates: (1) inline pack fuse near battery, bench-sized now, resize after KGR-20260830-01; (2) 6S balance-lead cell alarm; (3) balance-charge, LiPo bag, ~3.8 V/cell storage; (4) later BMS that warns before disconnect, or CAN cell monitor (abrupt disconnect leaves regen no sink).

## Firmware-owned items (cross-references to the firmware repo)

> Paths: `fw:` = `<FW_REPO_ROOT>\docs\` (context_budget.md S4 item 6).

- D-2026-09-03-05 RESOLVED in firmware repo -> fw:open_gaps_archive.md "UPDATED (2026-09-03): CAN protocol carryover decided; new op..."; cites D-2026-09-03-01
- D-2026-09-03-05 RESOLVED in firmware repo -> fw:open_gaps_archive.md "UPDATED (2026-09-03): CAN ID bit-packing — partially resolve..."; cites D-2026-09-03-02
- D-2026-09-03-05 RESOLVED in firmware repo -> fw:open_gaps_archive.md "UPDATED (2026-09-03): can.h supplied — interface confirmed, ..."; cites D-2026-09-03-02, D-2026-09-03-03
- D-2026-09-07-12 RESOLVED in firmware repo -> fw:open_gaps_archive.md "NEW (2026-09-07): Current-sense signal path has no ADC consu..."; cites D-2026-09-07-02, D-2026-09-07-11
- D-2026-09-07-14 RESOLVED in firmware repo -> fw:open_gaps_archive.md "NEW (2026-09-07): TIM1 has no real PWM period/trigger config..."; cites D-2026-09-07-12, D-2026-09-07-13

- D-2026-09-03-04, D-2026-09-01-08, D-2026-09-03-02 OPEN in firmware repo -> fw:open_gaps.md "UPDATED (2026-09-03): FDCAN bitrate computed (1 Mbps); CAN_T..."; lib summary in lib:open_gaps_archive.md [summary, moved to fw 2026-09-28]
- D-2026-09-05-03, D-2026-09-03-01 OPEN in firmware repo -> fw:open_gaps.md "NEW (2026-09-05): SPI2/LAN9252 configuration deferred — curr..."; lib summary in lib:open_gaps_archive.md [summary, moved to fw 2026-09-28]
- 2026-10-30 cross-ref (D-KB-2026-10-30-01), library-owned hardware: fw D-FW-2026-10-28-01 board 1 AS5600 reports no magnet (STATUS 0x13) at every cold start; Owner to check magnet/motor, relates to U4 rework item.
