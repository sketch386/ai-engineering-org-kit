<!-- Open Gaps: Custom Motor Controller (library) split 2026-09-26 per 02_standards/context_budget.md. Closed entries, moved in full. Append only; immutable. -->

# Open Gaps: Custom Motor Controller (library): archive

## Resolved 2026-08-30 (Owner responses, see decisions.md D-2026-08-30-03)
- AS5600L DIR-pin populate/DNP conflict — resolved (R4 populated/R5 DNP; BOM line 30
  still needs the corresponding line-item fix before assembly). **Physical-board follow-up
  RESOLVED 2026-09-11:** Owner confirmed the fab board arrived 2026-09-04 and R5 is not
  populated on it, matching this intended state (see decisions.md D-KB-2026-09-11-05). Whether
  the assembly BOM *document*'s line 30 was itself corrected (vs. R5 simply left unpopulated at
  assembly time) is a separate, still-unconfirmed sub-question — not blocking, since the physical
  part state is what actually matters for bring-up.
- STDRIVE101 CP/SCREF/nFAULT hardware protection — confirmed intentional
  (software/shunt-based fault detection this rev; hardware protection planned for
  rev 2). Risk-accepted by Owner, not an open question.
- PB8/BOOT0 vs I2C1_SCL — confirmed firmware-configurable via `nBOOT_SEL` option
  byte; not a bricking risk (SWD recovers regardless). Action: make option-byte
  programming a mandatory first-flash step.
- VCP RX/TX swap — confirmed likely firmware-fixable via USART `SWAP` register;
  Embedded Firmware Engineer follow-up needed to implement; does not block bring-up
  (SWD/programming path unaffected).
- Sheet numbering/revision-label inconsistency — Owner will correct.
- JP1/JP2/JP3 — confirmed deliberately DNP by default.
- Missing 24LC014 EEPROM — disregard; not applicable to this design.
- LAN9252/off-board-module theory for J9/J10 headers — confirmed correct in the
  original review pass.

## RESOLVED (2026-08-31): STL180N6F7 MOSFET backorder
Owner supplied and CKE verified STL220N6F7 as a same-package/same-pinout, spec-meeting-or-better
replacement — In-Stock 6,026 at DigiKey. See D-2026-08-31-03 in decisions.md. This closes the
"largest dollar-value line at risk" item raised in the prior entry. Remaining Owner decisions are
unchanged: STM32G431CBU6 sourcing path, XT30(2+2)PB-M.G.B connector, and AS11P2TLRQ Ron caveat.

## RESOLVED (2026-08-31): AS11P2TLRQ (U1 analog switch) replacement approved and ordered
Owner supplied primary datasheets for both AS11P2TLRQ's sibling (AS11P2TLR) and the NLAS5123MUR2G
candidate, closing the evidence-tier gap noted above. Both parts' pinouts are now confirmed
against their own manufacturer datasheets and cross-checked against this board's netlist: a
180-degree-rotated placement of NLAS5123MUR2G aligns every pin function and matches the
CAN_TERM control-logic polarity. Ron at the board's 3.3V rail is a close match. 25 units (Cut
Tape, DigiKey DK# 488-NLAS5123MUR2GCT-ND, $19.09) added to the live DigiKey cart — not checked
out. Backup BOM spreadsheet U1 row updated to "Approved" (green) with a 180-degree installation
note for assembly. See D-2026-08-31-06 in decisions.md. This closes the AS11P2TLRQ item; remaining
open items are unchanged: STM32G431CBU6 sourcing path and XT30(2+2)PB-M.G.B connector.

## RESOLVED (2026-09-03): CAN ID bit-packing formula
Owner supplied app.c/app.h, closing the item opened in D-2026-09-03-01 and tracked through
D-2026-09-03-02/03/04. Confirmed formula, sourced directly from app.c's TIM8 telemetry-broadcast
code: **CAN_ID = (FrameFunction << 7) | DeviceID** — standard CANopen COB-ID convention, 4-bit
function code high, 7-bit device ID field low, within the already-confirmed 11-bit Standard ID.
The full CAN protocol spec needed to reimplement "BHL's CAN protocol" on new clean-sheet firmware
is now complete and Tier 1 sourced: FrameFunction codes + Parameter table (motor_controller_conf.h),
Standard ID + Classic CAN (can.c), ~1 Mbps nominal bitrate (computed from main.c's FDCAN register
values), and now the ID packing formula (app.c). See D-2026-09-03-05 in decisions.md. Remaining
optional reference (not a blocker): motor_controller.c/.h, which contains the actual SDO/NMT
dispatch and FOC control loop — Owner's direction is to write that logic fresh regardless, so
this is nice-to-have context, not a gap.

## RESOLVED (2026-09-07): FDCAN1 StdFiltersNbr applied in CubeMX
Per decisions.md D-2026-09-07-10: `StdFiltersNbr` raised from 0 to 1, code regenerated clean.
Closes the CubeMX-side prerequisite noted in the item above. The actual filter content
(application code, accept-all pattern) remains deferred with Section 5 Item 5, unchanged.

## RESOLVED (2026-09-07): Current-sense ADC path added — OPAMP1/2/3 outputs now have an ADC consumer
Per decisions.md D-2026-09-07-12: ADC2 enabled, injected-conversion groups added to both ADC1
(Vopamp1) and ADC2 (Vopamp2, Vopamp3), all triggered by Timer 1's TRGO event on the rising edge,
matching BHL's proven pattern. Code regenerated clean. Closes the gap raised in the item above.
Still open, deferred (not a defect): whether the injected-conversion-complete interrupt needs
enabling in NVIC, an application-code decision belonging with the not-yet-written current-sense
read logic.

## RESOLVED (2026-09-07): TIM1 PWM period/trigger scheme now matches BHL, unblocks the ADC injected-conversion sync
Per decisions.md D-2026-09-07-14: Counter Mode -> Center Aligned mode1, Period -> 3999,
Repetition Counter -> 3, Channel4 -> Output Compare No Output (Pulse=3998, no physical pin,
avoids the PA11/FDCAN1_RX conflict), Trigger Event Selection TRGO -> Output Compare (OC4REF).
Matches BHL's working values exactly. Code regenerated clean. Closes the item above. The full
current-sense chain (OPAMP gain -> ADC injected conversion -> PWM-synced trigger) is now
internally consistent end to end at the CubeMX-configuration level; only application-code
read/scale logic and the still-EXPERIMENTAL current rating (KGR-20260830-01) remain.

## RESOLVED (2026-09-07): CAN task/dispatch architecture (Section 5 Item 5) closed at the design-decision level; ADC injected-conversion-complete NVIC question closed with real sourced evidence; one new item surfaced (RM0440 verification needed)
Per decisions.md D-2026-09-07-15 through -19 (design walkthrough with Owner, no firmware code
written — implementation happens in a separate local Claude Code session against the firmware git
repo): all five sub-questions from the 2026-09-03 firmware design phase list's item 5 are now
resolved as design decisions. Summary: hardware FDCAN filter stays accept-all (software does
device-ID/broadcast/FrameFunction dispatch, matching BHL); SDO read/write stays wire-compatible
with BHL but uses an explicit parameter lookup table instead of BHL's raw struct-byte-offset
dereference (flagged improvement); unrecognized FrameFunction values now set an error flag BHL
leaves silent (flagged improvement); dispatch runs in the FDCAN ISR except `FUNC_FLASH`, which
defers to the main loop; current-sense ties into the existing Parameter table IDs with no new
protocol work, stays SDO-poll-only (no proactive broadcast), matching BHL.

**This also resolves, with real evidence, the open question carried since D-2026-09-07-12/14 and
restated in firmware_design_kickoff.md Sections 9/11** ("whether the injected-conversion-complete
interrupt needs enabling in NVIC"): sourced directly from BHL's `powerstage.c`
(`PowerStage_updatePhaseCurrent`), the answer is no — BHL polls `HAL_ADCEx_InjectedGetValue()`
directly inside the same TIM1 10kHz periodic ISR that runs the FOC loop, with no separate NVIC
interrupt for ADC injected-conversion-complete anywhere in the source. Our design will do the same.

**New item, not previously on file:** whether the STM32G431 (believed Category-2, single-bank
flash) stalls code execution MCU-wide during a flash erase/program operation. This matters because
the CAN dispatch design (D-2026-09-07-18) defers `FUNC_FLASH` handling to the main loop specifically
to keep a potential flash-erase stall away from the 10kHz current-loop ISR — a real safety-relevant
design choice, but the underlying claim (single-bank stall behavior, actual erase/program timing for
this exact part) is Moderate confidence, general STM32G4-family knowledge, **not sourced from the
on-file STM32G431 datasheet or RM0440** (RM0440 is not currently in the knowledge base, per
firmware_design_kickoff.md Sections 7/10's existing note that the on-file PDF is the datasheet, not
the reference manual). **Recommend filing a Knowledge Gap Request to CKE for RM0440 access (or
specifically the Flash/embedded-flash-memory section)** to confirm single-bank architecture and real
erase/program timing before this is treated as a closed technical fact — the main-loop-deferral
decision itself is sound regardless of the exact mechanism, but the specific stall claim motivating
its urgency should not stay unverified indefinitely.

## RESOLVED (2026-09-07): RM0440 flash-stall Knowledge Gap Request — Owner supplied RM0440 directly; single-bank stall behavior confirmed with real timing numbers
Per decisions.md D-2026-09-07-20: Owner added `rm0440 stm32g4.pdf` (STM32G4 series reference
manual, Rev 9) to `design/incoming/`. Confirmed directly from the primary source: STM32G431/G441 are
Category 2 devices, single-bank flash only, no read-while-write capability under any configuration.
RM0440's Category-2 chapter (Section 5.3.5) states "any attempt to read the flash memory stalls the
bus" during a program/erase operation — this is a family-wide behavior (identical wording appears in
the Category 3 chapter), not a Category-2-specific quirk, and it applies to code execution itself
since instructions are fetched from flash. The on-file `STM32G431.pdf` datasheet's own Table 46
("Flash memory characteristics") gives the real numbers: page (2 KB) erase 22.02 ms typ / 24.47 ms
max, mass erase 22.13 ms typ / 24.6 ms max, single 64-bit programming 81.7 µs typ / 83.35 µs max.
This closes the KGR recommended in the entry below with Very High confidence (Tier 1, primary
source, quantified) — the design decision it informs (defer `FUNC_FLASH` handling from the FDCAN ISR
to the main loop, per D-2026-09-07-18) is unchanged, now on confirmed evidentiary footing rather
than a flagged general-knowledge inference.

## RESOLVED (2026-09-07): Bus-voltage divider ratio (Section 5 Item 3) independently re-verified against the netlist
Per decisions.md D-2026-09-07-21: R68=169k/R76=18k re-confirmed directly from `Motor Driver.NET`
(not just cited from KGR-20260830-02), topology confirmed (V+ -> R68 -> PA0/BUSV -> R76 -> GND).
ADC scaling math is fully known: full-scale 3.3V ADC = ~34.3V bus. This closes the "not yet traced
from the schematic" item. Does not decide fault/threshold behavior — that remains Section 5 Item 4
(safety/fault philosophy), still open.

## RESOLVED (2026-09-11): FOC draft-vs-integrated parameter divergence — Tier 1 confirmed, no correction needed
The 2026-09-11 open item requesting the integrated `Core/Src` FOC version's actual source/rationale
is closed: this session was granted direct access to the real firmware repo and read
`current_controller.h`/`config_store.c`/`mode_state_machine.h` directly. All previously-secondhand
figures confirmed exactly (500Hz current-loop bandwidth @ 10kHz, 5000mA current-limit placeholder,
three override modes). See decisions.md D-KB-2026-09-11-02.

## RESOLVED (2026-09-11): decisions.md/open_gaps.md ID collision between this project and the firmware repo's own docs/ — CKE proposal confirmed by Owner, with two amendments
Owner confirmed the split (firmware repo's `docs/decisions.md`/`open_gaps.md` authoritative for
firmware-implementation decisions; this project's authoritative for everything else; `D-FW-`/`D-KB-`
ID prefixes from 2026-09-11 forward, no renumbering of history), after asking the CKE to assess it
first. Two amendments made before confirming: the split criterion was rewritten from a temporal
"pre-implementation vs. implementation" description into a bright-line test (any decision changing
firmware source/build config/a compiled parameter is FW's, full stop, regardless of origin or
phase; everything else is KB's for the project's life), and a drift-detection backstop was added
alongside the existing cross-reference habit. See decisions.md D-KB-2026-09-11-03 and the updated
`02_standards/knowledge_sync.md`.

## RESOLVED (2026-09-11): firmware-repo pre-commit check for decisions.md ID format — written AND activated
Owner granted this session access to `<FW_REPO_PARENT>`. `hooks/pre-commit` and
`hooks/README.md` written into `custom-motor-controller-fw`, enforcing `D-FW-YYYY-MM-DD-NN` on new
`docs/decisions.md` entries (existing history never flagged, only newly-added lines are checked).
See decisions.md D-KB-2026-09-11-04 for the full sync-checklist run this came out of. **Residual
item from this entry's first pass (the hook was written but not yet live on any clone, since
`device_bash` was down for this device at the time) is now closed:** a later session with a working
shell in `custom-motor-controller-fw` ran `git config core.hooksPath hooks` and confirmed it stuck
(`git config core.hooksPath` now reads back `hooks`). The hook is live on that clone.

## RESOLVED (2026-09-11): PCB fab arrival — logged, seven days after the fact
The 2026-09-10 and 2026-09-11 Weekly Knowledge & Organizational Health Reports both flagged that
the fab board (expected ~2026-09-09) had no arrival/inspection log entry anywhere. Owner confirmed
directly: the board **arrived 2026-09-04** (earlier than the estimated date, not later) and R5 is
not populated (see decisions.md D-KB-2026-09-11-05, and the BOM line-30 entry above). Closing the
"untracked" status; the underlying delay was purely in logging, not in the hardware milestone
itself. Still open, separately: any formal inspection-against-ordered-revision step, and the
first-power-up bench procedure (thermal-camera check, staged voltage ramp) that both KGR-20260830-01
and KGR-20260830-04 are waiting on to close.

## RESOLVED (2026-09-23, OPEN since 2026-09-11): "Daily knowledge-log reconciliation" scheduled task now reaches both repo folders on a genuine unattended fire
Confirmed non-functional across one scheduled cron fire and three manual test fires -- see
`decisions.md` D-KB-2026-09-11-07 for the full finding. Direct evidence: a runtime message on the
third manual fire, "run not approved for LAPTOP-H2BPPPNT -- this run uses the cloud only
(no_signed_approval)." A contrasting task (the Weekly Knowledge & Org Health Report) created the
same day by the same account succeeded on its first scheduled fire, so this is task-specific, not
device-wide. Needs Owner to check the Claude desktop app for a pending device/folder-access
approval tied to this specific task; no tool in this session can grant or inspect that approval.
Do not treat a `SUCCEEDED` status on this task as evidence it actually ran the checklist -- it has
now reported `SUCCEEDED` on a run confirmed to be cloud-only and a no-op.

**Update, 2026-09-12 (today's scheduled run):** partial improvement, still not resolved. This
run's session shows the knowledge library folder (`HumanoidSkillLibrary`) now connected and
reachable (`device_list_dir`/`device_stage_files` worked normally) — a change from the 2026-09-11
finding of a fully cloud-only, no-op run. However, `<FW_REPO_PARENT>` (the firmware
repo's parent folder) is still NOT connected to this task — `device_list_dir` on it returned only a
names-only skeleton listing, confirming no folder-access approval has been granted for that path
specifically. Separately and independently, `device_bash` itself failed outright this run with a
Windows-mount error unconnected to folder access ("A Windows update released September 8 prevents
Claude's workspace from reaching your files") — even the connected library folder could not be
reached by shell commands this run, only by the metadata/file-copy tools. Net effect: zero
firmware-repo checks were possible again today, for two separate and independently-blocking
reasons. See `decisions.md` D-KB-2026-09-12-01. Owner action still needed: grant
`<FW_REPO_PARENT>` folder access to this scheduled task specifically (per the
2026-09-11 finding above), and separately track the Windows-mount `device_bash` issue (already
reported to Anthropic per the tool's own error text, not fixable from this session).

**Update, 2026-09-12 (later same day):** the Owner manually connected
`<FW_REPO_PARENT>` to this session mid-conversation, and the firmware repo was then
fully reachable (real directory listings, not a skeleton) — see decisions.md D-KB-2026-09-12-02 for
the full checklist run this enabled. Leaving this item OPEN rather than RESOLVED: today's access
was granted by a person, live, during a conversation — it is not yet evidence that the scheduled
task's own unattended daily fire can reach the folder on its own. Close this only after an actual
unattended scheduled fire reaches both folders without manual help.

**Update, 2026-09-12 (genuine unattended fire, no live user involved):** confirmed still blocked —
same result as the first 2026-09-12 update above, this time on an actual cron-triggered fire with
zero live-session assistance (distinguishing it from the Owner's manual mid-conversation grant that
enabled D-KB-2026-09-12-02). Root cause now identified: `list_triggers` shows this task's own stored
`derived_state.folders` contains only the library folder — the Owner's earlier live-session grant
attached to that conversation, not to the trigger's persistent folder binding, so it did not carry
forward. See decisions.md D-KB-2026-09-12-03. Still leaving this item OPEN: closing it needs the
trigger's own folder binding updated (Owner action — no tool available to this session can do it)
and then one more unattended fire to confirm.

**Update, 2026-09-12 (live Owner-initiated re-run, "run it now"):** Owner connected
`<FW_REPO_PARENT>` directly and asked for an immediate re-run; full checklist completed
successfully (see decisions.md D-KB-2026-09-12-04). Leaving this item OPEN for the same reason as the
prior update: a live-session grant proves the checklist logic works, not that the trigger's own
unattended fire can reach the folder — the trigger's stored folder binding (per D-KB-2026-09-12-03)
is still library-only. Close only after an actual scheduled fire succeeds without any live-session
help.

**Update, 2026-09-14 (scheduled fire):** still blocked, same cause. `list_triggers` confirms the
trigger's own `derived_state.folders` remains library-only (`updated_at` unchanged since
2026-09-12T03:06 UTC) — the Owner has not yet updated the trigger's folder binding per
D-KB-2026-09-12-03's Next action. `device_bash` still fails with the same Windows-mount error.
Separately: no decisions.md/open_gaps.md entry exists for 2026-09-13 in this library — see
decisions.md D-KB-2026-09-14-01 item 4 for the two possible explanations (task didn't fire, or fired
without logging); flagging for Owner check, not resolved by this session. See decisions.md
D-KB-2026-09-14-01 for the full pass.

**Update, 2026-09-23 (scheduled fire, RESOLVED):** this run's `get_device_info.connectedFolders`
again started library-only, and `device_request_folder_access` for `<FW_REPO_PARENT>`
returned an immediate grant with no pending prompt -- the firmware repo was fully reachable
(real listings, not a skeleton) for the rest of this run, on a genuine unattended cron fire with no
live user. Root cause corrected from the 2026-09-22 update's hypothesis: `list_triggers` shows
this trigger's `derived_state.folders` is STILL library-only, so the earlier theory (an
Owner-answered prompt persisting to the trigger's own folder binding) is not what happened. The
actual mechanism is `derived_state.permission_mode: "auto"` on this trigger -- with
skip-all-approvals set, `device_request_folder_access` grants fresh on every fire regardless of
the stored folder list. Separately, the `device_bash` Windows-mount error that blocked every
check from roughly 2026-09-12 through 2026-09-22 also did not recur this run -- confirmed by many
direct `device_bash` calls against both folders. Closing this item: an actual unattended fire
reached both folders and completed the full checklist with zero live-session assistance, satisfying
the closure criterion stated above. Residual watch item, not blocking closure: this depends on the
Owner not changing `permission_mode` away from `auto` on this trigger, and on today not being a
one-off -- see decisions.md D-KB-2026-09-23-01 for full findings and confidence levels. The separate
2026-09-13/14 logging-gap question (D-KB-2026-09-14-01) and the 8-day 2026-09-15..21 gap
(D-KB-2026-09-22-01) remain their own open questions, not resolved by this update.


<!-- Moved 2026-09-28 by Chief Knowledge Engineer triage, full text unchanged except the appended RESOLVED line. -->

## KGR-20260830-02 (bullet moved from "Formal KGRs")
- KGR-20260830-02 (High, RESEARCHING) — battery pack chemistry/cell count. Owner
  believes 24V nominal, chemistry unconfirmed. Worst plausible case (7S Li-ion,
  ~29.4V full charge) still exceeds D20 TVS's 26V standoff by ~13%. Mitigate with a
  staged bring-up at reduced voltage until confirmed.
RESOLVED 2026-09-28, D-2026-09-07-08 (register: Closed 2026-09-07)

## KGR-20260830-03 (bullet moved from "Formal KGRs")
- KGR-20260830-03 (Medium-High, **CLOSED** 2026-08-30) — L7986TR abs-max VIN=45V,
  quiescent 2.4mA/20-30uA confirmed from Owner-supplied full ST datasheet. Margin
  concern resolved.
RESOLVED 2026-09-28, D-2026-08-30-03 (register: Closed 2026-08-30)

## D-2026-09-01-01 (bullet moved from "Lower-priority open items")
- **RESOLVED (2026-09-01): C25 GRM155R61E105KA12D backorder.** Owner selected and
  purchased Taiyo Yuden MSASU105CB5105MFNA01 in its place (1uF/50V/+-20%/X5R/0402 — same
  capacitance/case/dielectric as the original, better voltage margin, only tolerance
  differs and is low-risk for this part class). In stock at Mouser (13,647) while the
  exact-tolerance sibling part is itself backordered. BOM updated. See D-2026-09-01-01 in
  decisions.md.
RESOLVED 2026-09-28, D-2026-09-01-01

## D-2026-08-31-06 (bullet moved from "Procurement pass open items (2026-08-31)")
- AS11P2TLRQ (U1, CAN-termination analog switch) is now confirmed Obsolete at Mouser (ST
  Product Discontinuance Notification). No active same-footprint (DFN-6) replacement located at
  Mouser/Digi-Key/Avnet. Same-function replacements exist only in other footprints (MicroPak-6,
  SC-88-6, SC70-6), each requiring a PCB land-pattern change. **Owner decision needed**: pick a
  replacement package and accept a footprint change, or provide a DFN-6 part CKE hasn't found.
RESOLVED 2026-09-28, D-2026-08-31-06

## D-2026-08-31-06 (bullet moved from "Backup BOM pass open items (2026-08-31, update)")
- AS11P2TLRQ: a candidate was found this pass — onsemi NLASB3157MTR2G, same 1.2x1.0mm DFN body
  size, In Stock 540,995 (DigiKey Marketplace) — but it is itself EOL (Sep 2023 notice) and its
  On-Resistance is 7Ω max vs. the original's 1.2Ω max (5.8x higher). Package question may be
  resolved; the Ron delta is a new open question. **Owner decision still needed**: accept the
  Ron increase (verify against the actual signal path budget), keep searching, or accept a
  footprint change to one of the other-package options noted in the prior entry.
RESOLVED 2026-09-28, D-2026-08-31-06

## D-2026-08-31-03 (bullet moved from "Backup BOM pass open items (2026-08-31, update)")
- STL180N6F7 (Q2-Q7, main phase MOSFETs, qty150, $208.50 at risk): now confirmed backordered at
  Digi-Key too, only buyable at 3,000-pc MOQ / 26-week lead direct from ST. The only in-stock
  DigiKey-listed substitute (Toshiba TPH2R306NH,L1Q) is a different package (8SOP, not
  PowerFlat5x6) rated 60A vs. the 120A this design needs. **New, high-priority Owner decision
  needed** — this is the single largest dollar-value line at risk in the entire BOM and has no
  resolvable path within the three authorized distributors.
RESOLVED 2026-09-28, D-2026-08-31-03

## CORRECTED (2026-08-31): AS11P2TLRQ candidate has a pinout mismatch, not just a Ron delta
The NLASB3157MTR2G candidate flagged as "package likely compatible, verify Ron" in the prior
entry is more serious than that framing suggested: this board's netlist confirms VCC and GND
land on swapped pins (pin2/pin5) versus the new part's real datasheet pinout. A blind
pin-1-to-pin-1 substitution is NOT safe. A 180-degree rotated placement may resolve this (pin
functions line up in that orientation per package-convention inference) but is unconfirmed
against AS11P2TLRQ's own physical pin diagram — ST's datasheet could not be located. See
D-2026-08-31-04 in decisions.md for the full pin-by-pin evidence. **Owner/PCB designer decision
still required** before this part is purchased or populated.
RESOLVED 2026-09-28, D-2026-08-31-06

## UPDATED (2026-08-31): AS11P2TLRQ replacement — NLASB3157MTR2G has no small-qty buy path
NLASB3157MTR2G (the part approved with a 180-degree rotation note) turns out to be purchasable
only in full-reel multiples (2,570 or 9,000 units) via DigiKey Marketplace resellers — no 25-unit
option exists. Owner chose to hold off and search for a smaller-quantity source rather than buy
a full reel. Candidate found: onsemi NLAS5123MUR2G — real DigiKey small-quantity stock (25pc =
$19.09), better Ron (1 ohm max) than NLASB3157MTR2G, same package. Pinout checked against the
same 180-degree-rotation logic that resolved NLASB3157MTR2G and appears to align correctly, but
the only pinout source available was DigiKey's CAD library (its primary onsemi datasheet is no
longer published) — one evidence tier weaker than the NLASB3157MTR2G finding. See
D-2026-08-31-05 in decisions.md for full detail. **Owner decision still required**: accept
NLAS5123MUR2G on this evidence, request a further physical confirmation first, or proceed with
the NLASB3157MTR2G full-reel purchase instead. Nothing has been added to a cart yet for either
part.
RESOLVED 2026-09-28, D-2026-08-31-06

## NEW (2026-08-31): Backup BOM extended with 5-board and 10-board pricing; three new availability risks surfaced
Added Qty5/Qty10 tabs to the Backup BOM workbook per Owner request (5-board total $253.92,
10-board total $407.47, both excluding shipping/tariffs). While re-pricing, three parts showed
new availability changes since the original 25-board pass, worth tracking even though none
block a low-volume order right now: AS5600L-ASOM (U3) is now "Discontinued at DigiKey" with
only 68 units left and no backorders accepted; SMM4F26A-TR (D20) has a manufacturer EOL notice;
LPS4018-333MRC (L2) is now 0-stock/backorder-only at Mouser. See D-2026-08-31-07 in decisions.md.
**Owner decision needed eventually** (not urgent for 5/10-board runs): find replacement sourcing
for AS5600L-ASOM and SMM4F26A-TR before ordering at a volume that would exhaust current stock.
RESOLVED 2026-09-28, D-2026-09-01-03 (AS5600L-ASOM, SMM4F26A-TR to next rev; next-rev work stays open under UPDATED (2026-09-01)) and D-2026-08-31-09 (L2)

## NEW (2026-08-31): LPS4018-333MRC (L2) replacement candidate found, Owner decision needed before purchase
Vishay/Dale IFSC1515AHER330M01 identified as a strong same-case-size (4x4x1.8mm), spec-meeting
(33uH, matching saturation current, slightly higher max DCR at 486 vs 420 mOhm), significantly
cheaper (~72% lower at 25pc) candidate, cross-checked against both Mouser's live listing and
Vishay's own datasheet electrical table. One gap remains: the exact physical terminal/land
pattern shape could not be confirmed to match Coilcraft's own bracket-style recommended land
pattern for LPS4018 (coilcraft.com is unreachable from this session's network) — Vishay's
datasheet gives simple-rectangle pad dimensions that fit within Coilcraft's footprint envelope
but aren't a proven identical shape. See D-2026-08-31-08 in decisions.md for full detail.
**RESOLVED (2026-08-31):** Owner approved IFSC1515AHER330M01 despite the pad-shape
difference (Owner's own engineering judgment as PCB designer). See D-2026-08-31-09 in
decisions.md. BOM updated; cart top-up for a 10-assembly run in progress.
RESOLVED 2026-09-28, D-2026-08-31-09

## OPEN (2026-09-11): FOC draft-vs-integrated parameter divergence — needs source/rationale for the Core/Src version

`firmware_drafts/2026-09-10_foc_control_loop/` (fs/10 bandwidth, 8A current-limit placeholder,
D-2026-09-10-05) has been superseded by a fully-integrated FOC implementation already committed to
the real firmware repo's `Core/Src/` (fs/20 bandwidth, 5A current-limit, calibration sequence,
override modes), per Motor Controls Engineer report relayed by Owner, D-2026-09-11-01. This
session cannot reach `Core/Src/` directly, so the integrated version's numeric choices and
rationale are unverified (Tier 4, secondhand). Needs: the actual integrated source or an
equivalent design write-up, so CKE can confirm the current-limit/bandwidth choices were deliberate
(and reconcile against KGR-20260830-01's still-open ~10-15A continuous target) and can update
03_knowledge/ if a durable pattern should be extracted. Not currently blocking (integrated firmware
already exists and presumably compiles/runs), but the knowledge library's written record is behind
what's actually running until this is supplied.
RESOLVED 2026-09-28, D-KB-2026-09-11-02

## NEW (2026-09-11): Cross-reference — firmware repo's FOC code-review/bugfix chain post-dates this file's last integrated-FOC status entry
See decisions.md D-KB-2026-09-11-08. The "RESOLVED (2026-09-11): FOC draft-vs-integrated parameter
divergence" entry above reflects a Tier-1 source read that predates roughly 20 bug fixes since made
to that same integrated code (`custom-motor-controller-fw/docs/decisions.md` D-FW-2026-09-11-02
through -13, `docs/open_gaps.md`'s matching entries) — not a correction to that entry's facts, just
later firmware-side history this file had no pointer to yet. One item remains open on the firmware
side only (`s_encoder` `volatile` qualification).

**Update, 2026-09-22 (scheduled fire):** still blocked, same cause — `<FW_REPO_PARENT>`
not connected to this trigger (`get_device_info`/`device_list_dir` confirm library-only). New this
pass: (a) discovered no `decisions.md`/`open_gaps.md` entries exist for 2026-09-15 through
2026-09-21 (8 days) — this session cannot tell whether the task failed to fire or fired and failed
to log each day; flagging for Owner to check the scheduled-task run history directly. (b) Called
`device_request_folder_access` for the source folder; the tool's response states that an Owner
approval of that prompt would grant the folder "for the rest of this run and for every later run,
with no further prompt" — a more specific mechanism than D-KB-2026-09-12-03's conclusion that no
tool could persist a folder grant to the trigger. Prompt was left open on the computer (~2 hour
window from this run); not yet approved as of this entry. See decisions.md D-KB-2026-09-22-01 for
the full pass. Still leaving this item OPEN: close only once an unattended fire reaches both folders
without live-session help AND resumes daily logging without gaps.
RESOLVED 2026-09-28, D-KB-2026-09-23-01 (unattended fire reached both folders; D-KB-2026-09-24-01 clean repeat; daily task folded into weekly check by D-KB-2026-09-26-01) and D-FW-2026-09-11-14 (s_encoder volatile, firmware repo)


<!-- Moved 2026-09-28 by Chief Knowledge Engineer (condense + procurement close, D-KB-2026-09-28-01/-02). Full text unchanged except appended RESOLVED lines. -->

## Formal KGRs (see 00_company/kgrs/) [full text, condensed 2026-09-28]
- KGR-20260830-01 (High, OPEN) — target motor/actuator continuous+peak per-phase
  current. Checked BHL knowledge base + BHL's official Motor Characterization docs
  2026-08-30 — neither states a current rating. Genuine gap; only closeable by Owner
  spec or bench characterization once the board arrives.
  Register status (authoritative, checked 2026-09-28): Researching since 2026-09-07, see D-2026-09-07-04.
- KGR-20260830-04 (Medium, 2026-09-01) — PCB layout copper pour/thermal vias under
  Q2-Q7 and shunts. Owner supplied Layer 1 (top) and Layer 5 (inner, unmasked copper)
  views plus copper weight (1oz on both layers). Layer 5 reads as a real internal
  copper plane in this area (thermal-relief spoke patterns on the three large
  through-hole pads only make sense against a broad flooded plane), and the Layer-1
  stitching vias line up positionally with it — the "do vias reach a real
  heatsinking plane" question is now resolved (yes). Archived:
  reviews/thermal_layer1_top_Q2-Q7_2026-09-01.png,
  reviews/thermal_layer5_inner_plane_Q2-Q7_2026-09-01.png (see also
  reviews/thermal_via_stitching_Q2-Q7_2026-09-01.png from D-2026-09-01-04). Residual
  open question is no longer "was stitching done" but whether 1oz copper + this via
  density is *sufficient* — which is gated on the still-unknown motor/actuator current
  spec (KGR-20260830-01). Stays Medium; closing step is unchanged: a thermal-camera
  check on Q2-Q7/shunts at first power-up under real load. See
  D-2026-09-01-03/04/05 in decisions.md.

## Lower-priority open items (not filed as full KGRs) [full text, condensed 2026-09-28]
- Upstream BMS/fuse documentation for the daisy-chain power bus — still open.
- AS11P2TLRQ (CAN-termination analog switch, U1) exact datasheet — Owner added
  NLASB3157-D.pdf (ON Semi SPDT CMOS switch) to incoming/, which is NOT the same
  part (different manufacturer/family) but is a same-category cross-reference
  confirming generic SPDT-switch behavior (select pin must not float; standard CMOS
  logic levels). Useful context, not a substitute for the actual AS11P2TLRQ
  datasheet. Still low priority/low risk.
- RM0440 confirmation of this specific STM32G431CBU6 die revision's `nBOOT_SEL`
  default — superseded in practice: Owner confirmed 2026-08-30 that explicit
  option-byte programming at first flash is the plan regardless of default: this
  will be handled procedurally as a mandatory production step rather than resolved
  by further research.
- Murata resonator part-number mismatch (netlist CSTCE vs BOM CSTNE) — still open,
  low priority.

## Procurement pass open items (2026-08-31)
- XT30(2+2)PB-M.G.B (Amass daisy-chain power+CAN connector) is not carried by Mouser, Digi-Key,
  or Avnet. **Owner decision needed**: source through Amass's own channel or a specialty
  connector/hobbyist retailer (outside the three distributors used this pass), or confirm an
  alternate connector family if one is acceptable given the rest of the harness.
- LNJ347W83RA (status LED) replacement added to cart (ams OSRAM LT QH9G-Q2OO-25-2Z4Y) has a
  materially different Vf (2.85V vs. 1.95V) and color (True Green 530nm vs. yellow-green 572nm)
  than the original. Low risk (non-critical indicator, Owner-confirmed 2026-09-01) — Owner
  will find a better-matched replacement themselves; no CKE sourcing action needed. Series-
  resistor value should still be rechecked before assembly regardless of which LED is used.
RESOLVED 2026-09-28, D-KB-2026-09-28-02 (Owner statement 2026-09-28, Tier 1). XT30(2+2)PB-M.G.B sourcing decision closed: Owner ordered XT30 connectors from Amazon for the 10-board build. LED bullet carried forward to the next-revision section summary.

## Backup BOM pass open items (2026-08-31, update)
- XT30(2+2)PB-M.G.B: unchanged, still not carried by Mouser/Digi-Key/Avnet. **Owner decision
  still needed.**
- STM32G431CBU6 (U8, main MCU): now confirmed 0 stock at Digi-Key as well as Mouser (52-week
  lead, no ETA — global shortage part). Farnell/Newark has the same exact part on order with a
  real ~10-day-lead ETA (~Sep 2026). A same-die, same-pinout in-family alternative
  (STM32G441CBU6) exists per ST's own documentation but only broker-sourced stock was found —
  not a confirmed authorized-distributor path. **Owner decision needed**: approve the Farnell
  order path for the real part, or authorize sourcing the G441 variant through a verified
  broker.

See `Backup_BOM_Motor_Controller_25x.xlsx` in this folder for full line-by-line evidence,
pricing, and distributor links on every item above and on the rest of the 56-line BOM.
RESOLVED 2026-09-28, D-KB-2026-09-28-02 (Owner statement 2026-09-28, Tier 1). XT30 and STM32G431CBU6 sourcing decisions closed: Owner ordered both from Amazon for the 10-board build (neither the Farnell path nor the G441 broker path was used).

## UPDATED (2026-09-01): Owner's next-revision plan for obsolete/long-lead-time parts [full text, condensed 2026-09-28]
Owner's stated policy: any part currently flagged obsolete, discontinued, or long-lead-time
(STM32G431CBU6 0-stock/52-week lead, SMM4F26A-TR manufacturer EOL, AS5600L-ASOM discontinued-
at-DigiKey with 68 units remaining, XT30(2+2)PB-M.G.B not carried by any of the three
distributors) will be replaced on the next PCB revision rather than re-sourced for repeat runs
of the current design. This is a design-level decision, not a procurement action — no BOM or
cart changes needed for the current 10-assembly order, which is already placed using the
existing/current-stock parts.

**Specific next-rev decision — U3 AS5600L-ASOM (I2C magnetic rotary encoder, ams OSRAM):**
Owner will switch to an SPI-interface AS5600-family part from the same manufacturer with higher
resolution (e.g. AS5047P/AS5048A-class parts) on the next revision. Note for whenever this rev
is designed: ams OSRAM's SPI angle-sensor parts are commonly TSSOP-14/16 packages, a different
footprint and pin-out from AS5600L-ASOM's 8-SOIC/I2C footprint, and will need the I2C-vs-SPI bus
change carried through firmware as well as layout. Flagging now so it isn't rediscovered as a
surprise at next-rev layout time; no research done yet, no candidate part number selected.

**LED (LNJ347W83RA/LT QH9G-Q2OO-25-2Z4Y):** Owner will find a replacement themselves — see
inline update above. No CKE action.

This does not change anything about the order already placed. See D-2026-09-01-03 in
decisions.md.

## NEW (2026-09-01): Firmware port delta — reference Recoil firmware vs. this board's actual wiring [full text, condensed 2026-09-28]
Owner asked to start adapting BHL's Recoil firmware to this board. CKE cross-referenced the
firmware source against the netlist; full detail in `firmware_port_delta.md`. Three new,
genuinely unresolved items surfaced (not guessed at):
- **CAN termination control path unclear.** U1's select pin ("S1") has no obvious MCU GPIO
  driver visible in the netlist. Needs the schematic drawing or a direct answer on which pin
  (if any) drives it. Relevant to D-2026-08-31-05/06.
- **LAN9252 (SPI EtherCAT PHY) role unconfirmed.** Full SPI+control signal set on U8 with no
  reference-firmware equivalent. May be the previously-flagged off-board J9/J10 module, not
  confirmed — affects whether this is in scope for the firmware port at all.
- **BEMF1/2/3, GPIO_BEMF, STATUS pins — no equivalent in reference firmware.** Grepped the
  entire Recoil source tree for bemf/back-emf/sensorless, zero matches. Purpose unknown.
Also flagged as the highest-consequence item: current-sense scaling (`ADC_OPAMP_CURRENT_
COEFFICIENT`) cannot be carried over from the reference — this board's current-sense chain
looks like two stages (STDRIVE101TR's own amps + the MCU's internal opamps), needs the
STDRIVE101TR datasheet gain equation worked through with this board's actual resistor values
before any current-loop code is trusted. Bus-voltage divider ratio also not yet traced from
the schematic (only the ADC pin, PA0, is confirmed). **Owner/EE decision or evidence needed**
on all of the above before firmware is written for those specific subsystems. See
D-2026-09-01-07 in decisions.md.

## UPDATED (2026-09-01): Firmware direction changed to clean-sheet rewrite; two of the three port-delta items resolved/deferred [full text, condensed 2026-09-28]
Owner's follow-up to the firmware port delta above:
- **CAN termination control path — RESOLVED.** Owner confirmed directly: "CAN-termination
  switch's control pin will work." Tier 1 (Owner self-report), no further pin-level detail
  given. Closes the "which MCU pin drives U1's S1" open question from the delta doc.
- **LAN9252 (SPI EtherCAT PHY) role — DEFERRED, not resolved.** Owner: "Don't worry about the
  LAN9252 for now, that's a project for later." Explicitly out of scope for the current
  firmware work; not a blocker, not closed, just parked.
- **BEMF1/2/3/GPIO_BEMF/STATUS pins — still genuinely unresolved,** unaffected by this update.
- **Framing change:** the "port/adapt Recoil's code" approach from D-2026-09-01-07 is
  superseded. Owner: "let's start from scratch and develop everything from the start for this
  new board... concept wise we should use FOC but the firmware doesn't need to be the same or
  a copy of it... this is a custom board so we can rewrite everything as we see fit." New
  firmware will be an original clean-sheet implementation, FOC (Field-Oriented Control) as the
  control-algorithm family only (matching BHL's own architectural choice), not a derivative of
  Recoil. `firmware_port_delta.md`'s hardware/pin findings remain valid reference material —
  this board's actual wiring didn't change — only the "copy Recoil's code" framing is dropped.
- **New system fact:** the CAN bus on this board communicates with an NVIDIA Jetson (Orin)
  Nano Super, not BHL's documented BeeLink N95 NUC (see
  04_projects/Berkeley_Humanoid_Lite/stack_map.md, Layer 3). Whether the CANOpen-inspired
  protocol BHL documents should carry over to this new host, or is also open for redesign,
  was not stated by Owner — **flagged as an open question**, not assumed either way.
- Owner asked CKE to explain how to use Claude Code (Anthropic's CLI coding agent) together
  with this Cowork session for the actual STM32 embedded development work.
See D-2026-09-01-08 in decisions.md.

## UPDATED (2026-09-03): FDCAN bitrate computed (1 Mbps); CAN_TERM naming cross-reference strengthens (not closes) termination-pin item [full text, condensed 2026-09-28]
Re-read of main.c (confirmed identical to the copy already on file) yielded two new findings by
direct analysis of its FDCAN/clock register values, not new source material: (1) the reference
firmware's FDCAN nominal bitrate computes to exactly 1 Mbps (from NominalPrescaler/TimeSeg
values and the 160MHz SYSCLK, cross-checked against motor_controller_conf.h's own comment) —
useful default for Jetson-side `ip link ... bitrate 1000000`, to be verified against real bus
behavior once hardware is up; (2) the reference firmware's `GPIO_CAN_TERM_Pin` name matches the
netlist's own "CAN_TERM" net name at U8 pin 3, corroborating (not proving) that this is the pin
behind Owner's D-2026-09-01-08 confirmation. U1 pin 4 ("S1") remains unexplained by any source
on file. The CAN-ID bit-packing item (D-2026-09-03-02/03) is UNCHANGED — main.c's `APP_init()`/
`APP_main()` are declared, not defined, in this file; that logic is still not on file. See
D-2026-09-03-04 in decisions.md.

## NEW (2026-09-03): Firmware design phase open items — for Embedded Firmware Engineer / Motor Controls Engineer, not CKE [full text, condensed 2026-09-28]
Tracked in full in `firmware_design_kickoff.md`. Summary list (distinct from CKE's own KGRs
above, though items 6 below overlap with KGR-20260830-01/02):
1. PWM generation scheme given the STDRIVE101TR's 6 independent gate-driver input lines and UL
   landing on PC13 (timer AF capability unconfirmed).
2. Current-sense gain chain — needs the STDRIVE101TR datasheet gain equation (file on hand,
   design/incoming/stdrive101.pdf, not yet read against this question) worked through with the
   actual board resistor values.
3. Bus-voltage divider ratio — not yet traced from the schematic (only the PA0 ADC pin is
   confirmed).
4. Safety/fault philosophy for the new design — a fresh decision, not inherited from any
   reference.
5. CAN task/dispatch architecture — protocol content is fully specified; the C implementation is
   a fresh design.
6. Blocked on KGR-20260830-01 (motor current rating) and KGR-20260830-02 (battery voltage/
   chemistry) for final current-loop and voltage-threshold numbers.
See D-2026-09-03-06 in decisions.md and firmware_design_kickoff.md for full detail.

## NEW (2026-09-05): SPI2/LAN9252 configuration deferred — current phase interfaces over CAN, not EtherCAT [full text, condensed 2026-09-28]
Owner clarified: the current firmware phase uses **CAN bus** as the host interface (per the
existing BHL-carryover CAN protocol work, D-2026-09-03-01/05). The LAN9252 (EtherCAT PHY) is a
later phase — its pins are reserved/mapped in CubeMX (SPI2 + control GPIOs) so nothing else can
claim them, but no driver work is planned yet.

**Revisit when LAN9252 work actually begins:**
- SPI2's Prescaler=/8 (20MHz Baud Rate) is CKE's own conservative placeholder (see
  D-2026-09-05-03 in decisions.md) chosen only to clear a CubeMX invalid-parameter warning at
  the new 160MHz clock — not a value derived from an actual LAN9252 driver's needs. Once a real
  driver exists, this should be reconsidered: up to 80MHz is supported by the LAN9252 if the
  driver commits to only FASTREAD/WRITE/dual/quad instructions and never the plain 30MHz-capped
  READ instruction.
- SPI2's other Advanced Parameters (NSSP Mode, NSS Signal Type=Software, CRC Calculation) were
  not cross-checked against the LAN9252 datasheet this session — only Data Size and Baud Rate
  were verified as wrong and fixed.
- General note: nothing about the LAN9252/SPI2 pin reservations should be treated as validated
  end-to-end (no driver, no EtherCAT stack work, no interrupt handling for LAN9252_nINT) — this
  is intentionally a "claim the pins, decide later" state per the Owner's original instruction.

## UPDATED (2026-09-07): Current-sense gain chain task explicitly handed off to Embedded Firmware Engineer / Motor Controls Engineer — confirmed unblocked; OPAMP PGA settings queued behind it [full text, condensed 2026-09-28]
Item 2 from the 2026-09-03 firmware design phase list (above) is not gated on KGR-20260830-01/02
(those only affect final current-loop/voltage-threshold tuning, not the gain-chain math itself).
Owner has explicitly tasked this out: work `design/incoming/stdrive101.pdf`'s current-sense-amp
gain equation against the actual resistor values in `design/incoming/Motor Driver BOM.xlsx`
(both files confirmed present). Do not reuse the reference firmware's `gain=16` constant without
recomputing. Once resolved, OPAMP1/2/3 PGA gain settings in the CubeMX project (left generic per
D-2026-09-05-01) can be set from the result. See decisions.md D-2026-09-07-01.

## UPDATED (2026-09-07): Current-sense gain chain — topology corrected, still not closed; new sub-item: OPAMP Mode likely needs to change from Standalone to PGA [full text, condensed 2026-09-28]
Per decisions.md D-2026-09-07-02: the earlier assumption of a "STDRIVE101TR gain equation" was
wrong — that IC has no internal current-sense amplifier (its OUT1/2/3 pins are the motor phase
terminals used for BEMF sensing; its only current-related feature is a fixed-threshold
overcurrent comparator, already defeated/unused in this design). The real (and only) gain stage
is the STM32G431's own internal OPAMP1/2/3, fed by an external resistor level-shift network
(R64/67/80 per phase) off the shunt resistors (R54/55/56). This item is now much better
characterized (network transfer function derived from sourced netlist+BOM values) but is
**still open** on two counts:
1. CubeMX's OPAMP1/2/3 Mode is currently "Standalone Internally connected_IO," which appears
   inconsistent with the netlist (no VOUT-to-VINM feedback resistor exists — VINM is grounded).
   The STM32G431 datasheet's PGA gain options (2/4/8/16/32/64 non-inverting) suggest Mode should
   be changed to PGA. Not yet actioned in CubeMX (Owner will make CubeMX changes).
2. The specific PGA gain value and final ADC-counts-to-amps coefficient remain blocked on
   KGR-20260830-01 (motor/actuator current rating, High, still OPEN) — unchanged.
Also flagged, not yet requested: the on-file STM32G431.pdf is the datasheet, not the full
RM0440 reference manual — a KGR for RM0440 would raise confidence on exactly how "Standalone
with no feedback resistor" behaves versus PGA mode, if Owner wants that closed before the Mode
change is committed.

## UPDATED (2026-09-07): KGR-20260830-01 (motor current rating) — Owner-directed estimate now available; OPAMP PGA gain selection unblocked (still needs bench validation to fully close) [full text, condensed 2026-09-28]
Per decisions.md D-2026-09-07-04: ~10-15A continuous / ~25-35A peak per phase, for the MAD
M6C12 150KV motor, triangulated from BHL's own bench test, BHL's deployed firmware ADC scaling
constant, and this board's own shunt/MOSFET thermal ceilings (all three independently land in
a consistent ~20-35A band). This is an EXPERIMENTAL-classified estimate, not a manufacturer
spec — KGR-20260830-01 stays Researching, not Closed. It is now sufficient to proceed with
selecting an OPAMP1/2/3 PGA gain (2/4/8/16/32/64, per D-2026-09-07-02/03) targeting ~30A
full-scale ADC deflection using this board's own resistor network (R64/67/80, D-2026-09-07-02).
Recommend closing the KGR for real via a bench thermal test once hardware is available.

## NEW (2026-09-07): D20 TVS standoff margin now thin (~3.1%), not exceeded — spun off from the now-closed KGR-20260830-02 [full text, condensed 2026-09-28]
With the battery confirmed as 6S1P LiPo (max 25.2V at full charge, decisions.md D-2026-09-07-08),
D20 (SMM4F26A, 26V standoff) is no longer exceeded (previous worst-case 7S Li-ion assumption of
29.4V had exceeded it by ~13%), but the remaining margin is only ~3.1% ((26-25.2)/26). This is
thin for a transient-suppressor standoff voltage. Needs Independent Design Reviewer judgment:
accept as-is, or upsize D20 in a future revision. Not a blocker for bring-up at this point, but
should not be silently forgotten either. Separately (not a new item, just re-noted): the bus-
voltage-sense divider's ~34.3V ADC full-scale ceiling is now oversized relative to the actual
25.2V pack max (1.36x headroom) — a minor resolution inefficiency, not a safety concern.

## NEW (2026-09-07): FDCAN1 message filter — CubeMX-side prerequisite (StdFiltersNbr) not yet applied; actual filter is an application-code task, not a CubeMX setting [full text, condensed 2026-09-28]
Per decisions.md D-2026-09-07-09: CubeMX has no field for the filter's actual ID/mask content —
only `StdFiltersNbr`/`ExtFiltersNbr` (currently 0/0), which just reserve filter RAM slot count.
Owner should raise `StdFiltersNbr` to 1 in CubeMX (ExtFiltersNbr stays 0, Standard ID only).
The real filter — BHL's own reference uses a deliberate accept-all mask filter (FilterID1=0,
FilterID2=0, routed to RXFIFO0) with all per-device/per-function filtering done in software in
the RX callback — is application code and belongs with the CAN task/dispatch architecture
(Section 5 Item 5 of firmware_design_kickoff.md), which the Owner has explicitly deferred.
Recorded here so the accept-all pattern isn't reinvented differently when that work starts.

## NEW (2026-09-07): FDCAN1 has no NVIC interrupt enabled — expected/deferred, not a new defect [full text, condensed 2026-09-28]
Per decisions.md D-2026-09-07-11: no FDCAN IRQ handler in `stm32g4xx_it.c`, no
`HAL_NVIC_EnableIRQ()` in `HAL_FDCAN_MspInit()`. Consistent with the CAN task/dispatch
architecture (Section 5 Item 5) being explicitly deferred by the Owner — recorded as a verified
fact of the current generated code so it isn't mistaken for an oversight later, not something
requiring action now.

## NEW (2026-09-10): FOC current/velocity/position control loops designed and implemented (clean-sheet) — two new coordination/knowledge items surfaced [full text, condensed 2026-09-28]
Per decisions.md D-2026-09-10-05 (Motor Controls Engineer role): current, velocity, and position
control loops plus commutation math designed and implemented against the given `MotorHAL`
interface, filed to `firmware_drafts/2026-09-10_foc_control_loop/`. Current-loop PI gains
calculated analytically from this board's sourced motor parameters (bandwidth/pole-zero-
cancellation method); a decoupling-feedforward scaling bug (21x too large, for this motor's 14
pole pairs) was found and fixed via design-time closed-loop simulation before being logged.
MODE_VELOCITY implemented in full — BHL's own reference header marks that mode as an
unimplemented TODO, so this closes a real gap rather than porting anything.

**New item 1 — KGR-20260910-01 (Medium-High, OPEN):** rotor + reflected-load inertia is not on
file anywhere (this project's or BHL's), which blocks calculating velocity/position loop gains
the way the current loop's were calculated. Shipped with conservative placeholder gains for
manual bench tuning in the meantime — not blocking, see the KGR's own risk assessment.
`00_company/kgrs/KGR-20260910-01.md`.

**New item 2 — HAL coordination item (not a KGR):** the given `MotorHAL_Feedback` struct exposes
only electrical angle, not mechanical position/velocity. BHL's own `Encoder` struct already
carries the fields needed (position, n_rotations, velocity) — recommend the Embedded Firmware
Engineer extend `MotorHAL_Feedback` to match. Not blocking: a software stand-in (wrap-aware
differentiation/accumulation of theta_e) is implemented and verified safe against sample
aliasing, with its power-cycle-persistence limitation explicitly flagged.

**New finding, not previously on file:** at zero i_d (no field weakening), this motor/bus
combination's voltage-limited "base speed" (~2049-2326 RPM mechanical depending on pack charge
state) is materially lower than the naive Kv x Vbus unloaded-speed estimate used elsewhere in
this project (~3780 RPM) — the naive estimate doesn't account for the SVPWM linear-range headroom
factor. Whether this matters depends on the actuator's actual required speed range, which is not
stated anywhere on file. Flagged for Chief Engineer/Owner awareness, not resolved.

See `firmware_drafts/2026-09-10_foc_control_loop/design_notes.md` for the full derivation,
verification results (including the bug-fix simulation output), confidence scores, and risks.

## OPEN (2026-09-10): Item 4 sub-decision 2 — bus over/undervoltage threshold values and response action [full text, condensed 2026-09-28]
Owner adopted Option A (BHL's exact pattern) for Item 4 sub-decisions 1 (watchdog timeout, see decisions.md
D-2026-09-10-01) and 3 (active fault reporting stays passive, see D-2026-09-10-02, plus a new reserved
FrameFunction placeholder added at Owner's request). Sub-decision 2 (bus over/undervoltage) turned out to have
no BHL precedent to adopt: direct source review (decisions.md D-2026-09-10-03) found BHL defines the
threshold parameters and an ERROR_OVER_VOLTAGE bit but never actually wires up the comparison/response logic
anywhere in the reviewed source. Genuinely open, needs Owner input on:
1. Actual undervoltage/overvoltage threshold voltages for the confirmed 6S1P pack (19.2V min / 25.2V max,
   D-2026-09-07-08), given the bus-voltage divider is now fully characterized (D-2026-09-07-21).
2. What the firmware does when a threshold is crossed (hard PWM disable / MODE_DAMPING ramped shutdown,
   matching the watchdog response for consistency / flag-only with no automatic action).
Not fabricable from BHL source — asked Owner directly in chat 2026-09-10 rather than guessing at
safety-relevant setpoints.

## OPEN (2026-09-11): firmware_design_kickoff.md stale copy — fixed this pass, recurrence still possible [full text, condensed 2026-09-28]
The repo's `docs/firmware_design_kickoff.md` was still the 2026-09-03 snapshot, missing the
2026-09-07/09-10 PWM-resolution notes (9-line gap). Re-copied from the library's current version
with a re-copy-date note added at the top (see decisions.md D-KB-2026-09-11-04, checklist item 4).
Leaving this OPEN rather than RESOLVED as a standing reminder: nothing detects this going stale
again except the same sync-checklist run that just caught it — there's no automated check for this
file the way there now is for decisions.md IDs. Close only if/when that gets an automated check
too, not just because this one instance is fixed.

**Re-checked 2026-09-12:** diffed the firmware repo's `docs/firmware_design_kickoff.md` directly
against the library's current version — identical apart from the firmware copy's own re-copy-date
header. No new drift since the 2026-09-11 re-copy. See decisions.md D-KB-2026-09-12-02. Still no
automated check for this file, so still OPEN per this item's own standing-reminder logic.

## NEW (2026-09-12): Cross-reference — firmware repo's second/third/fourth independent verification passes and two new issue-log files post-date this file's last firmware-side pointer [full text, condensed 2026-09-28]
See decisions.md D-KB-2026-09-12-04. The "NEW (2026-09-11): Cross-reference" entry below reflects
firmware history through D-FW-2026-09-11-13; six more firmware decisions have since landed
(`custom-motor-controller-fw/docs/decisions.md` D-FW-2026-09-11-14, D-FW-2026-09-11-15, and
D-FW-2026-09-12-01 through -04), fixing roughly 30 further confirmed defects. Most severe: the
AS5600L encoder's I2C address was wrong (`0x36`, inherited from the plain-AS5600 `reference/
BHL_Recoil` reference, vs. AS5600L's real default `0x40`) — every I2C transaction to the encoder
would have NAK'd on real hardware. A live CAN error-bit collision was also found and fixed
(D-FW-2026-09-12-02). Two new firmware-only issue logs now exist —
`custom-motor-controller-fw/docs/software_issues.md` (SW-001–SW-022) and `custom-motor-controller-fw/
docs/hardware_validation_issues.md` (HW-001–HW-011) — not yet reflected in `knowledge_sync.md`'s
ownership map (flagged there as a low-priority documentation gap, no ownership conflict). Firmware-
side items still awaiting Owner fault-philosophy/latching-policy input: SW-008, SW-019, SW-020 (same
category as this file's own open bus over/undervoltage item above) — tracked in the firmware repo's
own `open_gaps.md`, not duplicated here.

## NEW (2026-09-23): Cross-reference — firmware repo's fifth independent verification pass and 19 follow-up fixes post-date this file's last firmware-side pointer [full text, condensed 2026-09-28]
See decisions.md D-KB-2026-09-23-01. The "NEW (2026-09-12): Cross-reference" entry above reflects
firmware activity only through D-FW-2026-09-12-04. Since then, `custom-motor-controller-fw/docs/decisions.md`
gained 24 more entries (D-FW-2026-09-12-05 through -20, D-FW-2026-09-13-01 through -08), fixing 31
further logged software issues (SW-023 through SW-053, all RESOLVED except the pre-existing
Owner-pending SW-008/SW-019/SW-020) and surfacing 5 new hardware-validation residuals awaiting bench
testing (HW-012 through HW-016). See `custom-motor-controller-fw/docs/decisions.md` D-FW-2026-09-13-08
(most recent) and `custom-motor-controller-fw/docs/software_issues.md` / `hardware_validation_issues.md`
for full technical detail — not duplicated here.

<!-- Moved 2026-09-28 by Chief Knowledge Engineer (D-KB-2026-09-28-05). Summary text as it stood in open_gaps.md; full original text is already above under the same heading + [full text, condensed 2026-09-28]. -->

## NEW (2026-09-07): FDCAN1 message filter — CubeMX-side prerequisite (StdFiltersNbr) not yet applied; actual filter is an application-code task, not a CubeMX setting [summary, resolved 2026-09-28]
CubeMX side done since: StdFiltersNbr=1 (D-2026-09-07-10, supersedes the "not yet applied" state of D-2026-09-07-09). Still open: the
application-code filter, BHL accept-all pattern (FilterID1=0, FilterID2=0 to RXFIFO0, per-device filtering in the RX callback), with CAN dispatch work.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
RESOLVED 2026-09-28, D-KB-2026-09-28-05. Evidence (Tier 1, committed code): fw `Core/Src/can_dispatch.c` lines 62-78 configure the accept-all filter (standard ID, mask, FilterID1=0, FilterID2=0, to RXFIFO0) via `HAL_FDCAN_ConfigFilter()`; software filtering in the RX path. Committed since fw 88e0c5c (2026-09-10).

## NEW (2026-09-07): FDCAN1 has no NVIC interrupt enabled — expected/deferred, not a new defect [summary, resolved 2026-09-28]
Verified fact of generated code (D-2026-09-07-11): no FDCAN IRQ handler or `HAL_NVIC_EnableIRQ()`. Expected while CAN dispatch
(Section 5 Item 5) was deferred; not a defect. Recheck once CAN dispatch code is integrated.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
RESOLVED 2026-09-28, D-KB-2026-09-28-05. Evidence (Tier 1, committed code): fw `Core/Src/stm32g4xx_hal_msp.c` lines 262-263 set priority and enable `FDCAN1_IT0_IRQn`; `Core/Src/stm32g4xx_it.c` line 230 defines `FDCAN1_IT0_IRQHandler`. Committed since fw 88e0c5c (2026-09-10). The gap described pre-dispatch generated code.

## UPDATED (2026-09-01): Firmware direction changed to clean-sheet rewrite; two of the three port-delta items resolved/deferred [summary superseded 2026-09-28, D-KB-2026-09-28-05]
Decided (D-2026-09-01-08): clean-sheet FOC firmware, not a Recoil derivative. CAN termination control RESOLVED (Owner); LAN9252 DEFERRED.
Still open: BEMF/STATUS pin purpose; whether BHL's CANOpen-inspired protocol carries to the Jetson Orin Nano Super host was not stated
by Owner here (D-2026-09-03-01 later decided CAN protocol carryover; not closed in this pass).

## UPDATED (2026-09-03): FDCAN bitrate computed (1 Mbps); CAN_TERM naming cross-reference strengthens (not closes) termination-pin item [summary, moved to fw 2026-09-28]
Reference FDCAN timing at 160 MHz computes to 1 Mbps (D-2026-09-03-04); verify on the real bus. `CAN_TERM` net at U8 pin 3
corroborates the termination pin behind D-2026-09-01-08; U1 pin 4 ("S1") still unexplained by any source on file.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
Firmware-owned per Owner ruling 2026-09-28 (D-KB-2026-09-28-07); open text stays in fw `docs/open_gaps.md`, same heading. Library summary held nothing the fw copy lacks.

## NEW (2026-09-05): SPI2/LAN9252 configuration deferred — current phase interfaces over CAN, not EtherCAT [summary, moved to fw 2026-09-28]
Deferred by Owner: current phase uses CAN; LAN9252 pins reserved in CubeMX (SPI2 + control GPIOs), no driver. Revisit when LAN9252 work
starts: SPI2 /8 (20 MHz) is a placeholder (D-2026-09-05-03); NSSP/NSS/CRC not checked against the LAN9252 datasheet; nothing validated end to end.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
Firmware-owned per Owner ruling 2026-09-28 (D-KB-2026-09-28-07); open text stays in fw `docs/open_gaps.md`, same heading. Library summary held nothing the fw copy lacks.

## Lower-priority open items (not filed as full KGRs) [summary superseded 2026-09-28, D-KB-2026-09-28-08]
Open, low priority, blocks nothing: upstream BMS/fuse documentation for the daisy-chain power bus; exact AS11P2TLRQ datasheet
(NLASB3157-D.pdf on file is a same-category reference only); Murata resonator part-number mismatch (netlist CSTCE vs BOM CSTNE).
Handled procedurally, not by research: STM32G431CBU6 `nBOOT_SEL` default, option bytes programmed at first flash (Owner 2026-08-30).
U1 pin 4 ("S1") unexplained by any source on file (moved here 2026-09-28 from the FDCAN/CAN_TERM summary, D-KB-2026-09-28-07).
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
RESOLVED 2026-09-28 (D-KB-2026-09-28-08): the line "Handled procedurally, not by research: STM32G431CBU6 `nBOOT_SEL` default, option bytes
programmed at first flash (Owner 2026-08-30)." Evidence: fw `docs/hardware_validation_issues.md` HW-017, Status "Pass, board 1 (Owner
2026-09-28); required per board, option bytes are per chip" (Owner-reported nSWBOOT0=0, nBOOT0=1, nBOOT1=1; boots from main Flash after a
full power cycle). Naming: on STM32G4 the relevant option bit is `nSWBOOT0`; `nBOOT_SEL` is the name used on other STM32 families.
Per-board option-byte programming continues as a procedure step tracked by fw HW-017, not as an open library gap.

## Firmware-owned items resolved in the firmware repo (cross-references, not copies) [heading renamed 2026-09-28, D-KB-2026-09-28-08]
Renamed in open_gaps.md to "Firmware-owned items (cross-references to the firmware repo)": the section holds OPEN as well as RESOLVED
fw-owned items (Owner ruling B, D-KB-2026-09-28-07). The dated workaround note added under the old heading in 1466f72 is redundant after
the rename and was removed from open_gaps.md; its text, verbatim:
> 2026-09-28 (D-KB-2026-09-28-07, Owner ruling B): this section also holds OPEN fw-owned items; heading wording predates that.

## NEW (2026-09-03): Firmware design phase open items — for Embedded Firmware Engineer / Motor Controls Engineer, not CKE [summary, resolved 2026-09-28]
Six items for Embedded Firmware / Motor Controls (D-2026-09-03-06, `firmware_design_kickoff.md`): PWM scheme (UL on PC13), current-sense
gain chain, bus-voltage divider, fault philosophy, CAN dispatch architecture, current/voltage numbers. Since then: divider and CAN dispatch
RESOLVED 2026-09-07 (archive), KGR-20260830-02 closed; gain chain and fault philosophy (OV/UV) remain open below. Item 1 not re-checked here.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
RESOLVED 2026-09-28, D-KB-2026-09-28-10. Evidence: Owner ruling 2026-09-28 (Tier 1), same evidence as fw D-FW-2026-09-28-04. Closed as an index; each item points to its own record: (1) PWM scheme resolved, D-2026-09-10-04 (PC13/14/15 pin-domain caveat tracked as fw bench item HW-006); (3) bus-voltage divider and (5) CAN dispatch resolved 2026-09-07, this archive; (2) current-sense gain open in "UPDATED (2026-09-07): Current-sense gain chain — topology corrected..."; (4) fault philosophy open as D-2026-09-10-03, "OPEN (2026-09-10): Item 4 sub-decision 2..."; (6) current/voltage numbers tracked by KGR-20260830-01 (KGR-20260830-02 closed).

## UPDATED (2026-09-07): Current-sense gain chain task explicitly handed off to Embedded Firmware Engineer / Motor Controls Engineer — confirmed unblocked; OPAMP PGA settings queued behind it [summary, resolved 2026-09-28]
Handed to Embedded Firmware / Motor Controls, unblocked (D-2026-09-07-01); do not reuse the reference `gain=16`. Approach superseded by the
next section (D-2026-09-07-02: STDRIVE101TR has no current-sense amp). OPAMP1/2/3 PGA settings follow the result.
Full text: `open_gaps_archive.md`, same heading + [full text, condensed 2026-09-28].
RESOLVED 2026-09-28, D-KB-2026-09-28-10. Evidence: Owner ruling 2026-09-28 (Tier 1), same evidence as fw D-FW-2026-09-28-04. Superseded by D-2026-09-07-02 (topology). Gain computed G=16 (D-2026-09-07-05) and applied (D-2026-09-07-06); fw `Core/Src/main.c` lines 647/681/715 `PgaGain = OPAMP_PGA_GAIN_16_OR_MINUS_15` (fw 99a74bf). Residual: gain value tied to KGR-20260830-01, in the still-open "UPDATED (2026-09-07): Current-sense gain chain — topology corrected...".

## Firmware-owned items (cross-references to the firmware repo) [full text, reformatted 2026-09-28]

- D-2026-09-03-05 RESOLVED in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps_archive.md (UPDATED (2026-09-03): CAN protocol carryover decided; new open item — CAN ID bit-packing not yet ...; entry cites D-2026-09-03-01)
- D-2026-09-03-05 RESOLVED in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps_archive.md (UPDATED (2026-09-03): CAN ID bit-packing — partially resolved by can.c; entry cites D-2026-09-03-02)
- D-2026-09-03-05 RESOLVED in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps_archive.md (UPDATED (2026-09-03): can.h supplied — interface confirmed, bit-packing item unchanged; entry cites D-2026-09-03-02, D-2026-09-03-03)
- D-2026-09-07-12 RESOLVED in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps_archive.md (NEW (2026-09-07): Current-sense signal path has no ADC consumer — OPAMP1/2/3 gain chain (this ses...; entry cites D-2026-09-07-02, D-2026-09-07-11)
- D-2026-09-07-14 RESOLVED in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps_archive.md (NEW (2026-09-07): TIM1 has no real PWM period/trigger configured, blocks the new ADC injected-con...; entry cites D-2026-09-07-12, D-2026-09-07-13)

- D-2026-09-03-04, D-2026-09-01-08, D-2026-09-03-02 OPEN in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps.md (UPDATED (2026-09-03): FDCAN bitrate computed (1 Mbps); CAN_TERM naming cross-reference strengthens (not closes) termination-pin item; library summary in open_gaps_archive.md, same heading + [summary, moved to fw 2026-09-28])
- D-2026-09-05-03, D-2026-09-03-01 OPEN in firmware repo, see <FW_REPO_ROOT>\docs\open_gaps.md (NEW (2026-09-05): SPI2/LAN9252 configuration deferred — current phase interfaces over CAN, not EtherCAT; library summary in open_gaps_archive.md, same heading + [summary, moved to fw 2026-09-28])
Reformatted 2026-09-28 to the short cross-ref format (context_budget.md S4 item 6), D-KB-2026-09-28-11; tombstones moved to `open_gaps_tombstones.md`.

## Lower-priority open items: U1 pin 4 ("S1") sub-item [closed 2026-10-02]
- Was: U1 pin 4 ("S1") unexplained by any source on file (moved 2026-09-28 from the FDCAN/CAN_TERM summary, D-KB-2026-09-28-07).
RESOLVED 2026-10-02, D-KB-2026-10-02-01. Evidence: Owner confirmation 2026-10-01 (Tier 1) that S1 is the 120 ohm termination path, recorded in fw D-FW-2026-10-01-01; bench: PC14 high = 120 ohm CANH-CANL on board 2.
