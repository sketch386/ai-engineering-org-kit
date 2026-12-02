# Design Review Report — Custom Motor Controller (STM32G431CBU6)

Schematic: "Motor Driver_G431CBU6_Schematic.PDF", 4 sheets, title-block revision field reads "A" (schematic banner separately reads "REV F"; see documentation findings below), designer/engineer L.Rodriguez, dated 8/8/2026. Netlist: "Motor Driver.NET" (135 components). BOM: "Motor Driver BOM.xlsx" (56 line items). Review performed: 2026-08-30.

Reviewers: Independent Design Reviewer, Electrical/Power Engineer, Motor Controls Engineer, Embedded Firmware Engineer (parallel passes, cross-checked by the Chief Knowledge Engineer for consistency). Configuration Management: hardware revision traceability logged in `decisions.md`. Confidence scores follow Charter Section 18 (90-100% Very High, 75-89% High, 50-74% Moderate, 25-49% Low, 0-24% Speculative); evidence tiers follow Section 10 (Tier 1 = this project's own schematic/netlist/BOM/Owner statements, Tier 2 = manufacturer datasheets).

---

## Owner-supplied correction applied in this review

The schematic (sheet 4) carries a designer note: *"R4 is not populated. This configuration provide me with the option to choose the direction."* The Owner has confirmed this note is wrong and should reference **R5**, not R4. See Immediate Issue 2 below for the full resolution, including a BOM inconsistency this correction surfaced that goes beyond the note wording itself.

---

## IMMEDIATE ISSUES

### 1. STDRIVE101 gate driver's entire hardware fault-protection subsystem is disabled/unmonitored
**Evidence (Tier 1 + Tier 2, cross-confirmed by all four reviewers):** Netlist: U4 (STDRIVE101) pin 1 (CP, overcurrent comparator input) ties directly to GND; pin 3 (SCREF, VDS-desaturation reference) ties directly to +3.3V; pin 6 (nFAULT) appears on a single-endpoint net — no pull-up, no MCU connection, shown with a no-connect mark on the schematic.
Per `stdrive101.pdf`: the CP comparator trips against an internal ~505mV reference — grounded, it can never trip. VDS-monitoring is explicitly disabled whenever SCREF ≥ VSCREF,dis (2.9V typ) — at 3.3V it's disabled by design. nFAULT is the open-drain aggregate flag for all of the above plus thermal shutdown and UVLO — with it floating, firmware has zero visibility into any of these events.
**Net effect:** all three of the driver's own protection paths (overcurrent comparator, desaturation/shorted-FET detection, fault reporting) are inactive. Firmware's ADC-based current sensing is the *only* protection layer, and it is materially slower than the driver's own comparator (µs vs the driver's much faster analog response) and has no way to detect a desaturation/shorted-FET event at all.
**Confidence: 90% (Very High).**
**Action:** Fix or explicitly risk-accept. Confirm with Owner/EE whether this is intentional (software-only protection strategy) before energizing above bench/low-current levels; if not intentional, rework CP/SCREF biasing per ST's reference divider and route nFAULT to a spare MCU EXTI pin (ideally TIM1_BKIN for automatic hardware PWM shutdown) in the next revision.

### 2. AS5600L DIR-pin resolution: Owner's correction applies, but the BOM still needs a line-item fix
**Evidence (Tier 1 Owner statement + Tier 2, AS5600L-ASOM datasheet, now directly confirmed by CKE external research):** R4 ties node NetR4_1 (→ AS5600L pin 8, DIR) to +3.3V; R5 ties the same node to GND. The as-drawn note says "R4 is not populated" — the Owner has corrected this to "R5 is not populated." That means the *intended* built state is: **R4 populated, R5 DNP → DIR pulled to +3.3V.**
Per the AS5600L-ASOM datasheet (fetched and confirmed directly): DIR has **no internal pull** and a documented function of *"GND = values increase clockwise, VDD = values increase counterclockwise."* So the corrected intent sets the encoder to **counterclockwise-increasing** convention. Thresholds are VIH ≥ 0.7×VDD (2.31V), VIL ≤ 0.3×VDD (0.99V) — a floating or resistor-divider-midpoint DIR (≈1.65V with both R4/R5 populated) falls in the indeterminate band between those thresholds.
**The BOM problem this correction surfaces:** `Motor Driver BOM.xlsx` line 30 lists R2, R4, **and** R5 together as a single 3-piece populated 10kΩ line item, with no DNP marking anywhere in the document. As the BOM currently reads, *both* R4 and R5 would be stuffed, landing DIR at the indeterminate ~1.65V midpoint regardless of which resistor the schematic note names — this would leave the direction-sense convention undefined at bring-up, independent of the note-wording question. This is a real cross-document (schematic-intent vs. BOM) inconsistency, not just a typo.
**Confidence: 95% (Very High)** — resolution is grounded in the Owner's direct statement plus a primary-source datasheet fetched and read for this review (not the base-part datasheet originally supplied, which does not cover the L variant at all).
**Action: Fix (documentation/assembly) —** update BOM line 30 to mark R5 as DNP and R4 as the sole populated resistor of that pair (R2 is unrelated — separate CAN-transceiver bias — and stays populated); reflect the counterclockwise-increasing convention in firmware/calibration docs.

### 3. STM32G431's PB8/BOOT0-shared pin is hard-pulled to +3.3V via the I2C bus — real risk of forcing System Bootloader mode on every reset
**Evidence (Tier 1 netlist + Tier 2 STM32G431 datasheet + Tier 2/4 ST community confirmation, fetched during this review):** Netlist: MCU pin 46 = PB8-BOOT0, wired as I2C1_SCL, pulled to +3.3V via R73 (10kΩ). Per the STM32G431 datasheet, whether BOOT0 is sampled from this physical pin or from the `nBOOT_SEL` option bit depends on that option bit's state. External research (ST Community, this review) found that **the factory-default state of `nSWBOOT0`/`nBOOT_SEL` has varied across STM32G4 silicon revisions** — some default to sampling the physical pin (meaning a hard-3.3V PB8 would force System Bootloader mode on every reset and the application firmware would never run — the board would appear "dead" on first power-up), and ST's own documentation has been inconsistent with actual shipped-part behavior on this exact point.
**Confidence: 95% (Very High)** on the pin-sharing fact itself; **65% (Moderate-High)** on real-world severity given the confirmed revision-dependent default (meaning this must be checked against the specific `G431CBU6` die revision in hand, not assumed either way).
**Action: Fix (production process) —** regardless of the factory default, make explicit option-byte programming (`nBOOT_SEL` set to sample from the option bit, not the physical pin) a mandatory first-flash production step, documented in Configuration Management, rather than relying on any assumed default.

### 4. Debug-header VCP UART lines are wired reversed relative to the pins' actual TX/RX capability
**Evidence (Tier 1 netlist + Tier 2 STM32G431 + STLINK-V3SET datasheets):** J1 pin 13 (net `VCP_RX`, meaning "the probe receives here / target transmits here") lands on MCU pin 39 = PC10, which per the datasheet's alternate-function table is **TX-only** (USART3_TX/UART4_TX — no RX alternate function on this pin). J1 pin 14 (net `VCP_TX`) lands on MCU pin 40 = PC11, which is **RX-only**. Cross-checked against the official STLINK-V3SET manual's STDC14 pinout (pin 13 = probe output/target-receive, pin 14 = probe input/target-transmit) — the assignment is backwards. The rest of J1 (pins 1-12, including SWDIO/SWCLK/NRST/SWO) matches ST's standard STDC14 pinout exactly, so a stock STLINK-V3 cable mates fine mechanically; only the UART direction is affected.
**Confidence: 90% (High).**
**Action: Fix (firmware, likely no rework needed) —** this is very likely recoverable via the STM32 USART hardware `SWAP` feature (`USARTx_CR2.SWAP`), which cross-connects a peripheral's TX/RX to its two alternate-function pins. Confirm against RM0440 for USART3/UART4 specifically before relying on it; if SWAP doesn't cover this exact pin pair, a rework wire on the VCP link would be needed.

### 5. TVS diode (D20) standoff voltage has thin-to-negative margin against the board's own designed bus-voltage ceiling
**Evidence (Tier 1 netlist/BOM, cross-confirmed by two independent reviewers):** D20 (STMicro SMM4F26A, BOM: "26VWM 53.5VC") sits directly across V+/GND. The board's own bus-voltage-sense divider (R68=169kΩ, R76=18kΩ, feeding the STM32 ADC) computes to a full-scale ceiling of **≈34.3V** ((169+18)/18 × 3.3V) — i.e., the board is clearly designed to measure/operate up to something in the 6S-8S Li-ion/LiPo range (22.2-33.6V nominal-to-full-charge). A TVS's working standoff voltage (VWM) needs to sit *above* the system's actual max continuous voltage; D20's 26V VWM is already below 7S (29.4V) and 8S (33.6V) full-charge voltages, and has essentially no margin even at 6S (25.2V vs 26V, ~3%). Above ~6S, D20 would sit in continuous/repetitive avalanche during normal operation rather than true transient-only clamping — self-heating and likely failure, not protection.
**Confidence: 80% (High)** on the sizing mismatch itself; severity is gated on the actual intended pack (see KGR-20260830-02).
**Action: KGR (see below) —** confirm intended battery chemistry/cell count before first power-up; resize D20 to a standoff voltage above the true max pack voltage if ≥7S.

### 6. No input fuse or reverse-polarity protection ahead of the bulk capacitor bank / FET drains
**Evidence (Tier 1 netlist):** J2/J3 (V+) tie directly to the bulk capacitor bank (~210µF nominal, C27-C40) and the three high-side FET drains, with no series fuse, PTC, or reverse-blocking element anywhere in between. D20 (the TVS above) is correctly oriented for overvoltage clamping in normal polarity, but in a reverse-polarity fault (e.g., a wire crimped onto the wrong XT30 pin during assembly — connector keying prevents mis-mating between finished connectors, but not a mis-crimped wire) D20 itself becomes forward-biased and would act as an unintended crowbar with nothing upstream to limit fault current, making the failure mode worse rather than mitigated.
**Confidence: 78% (High)** on the topology; whether this omission is an acceptable system-level decision (protection deferred to an upstream battery/BMS on this daisy-chained multi-actuator bus) is unconfirmed.
**Action: KGR (see below) —** confirm upstream BMS/fuse provisions; if none exist, this becomes a required fix (fuse/PPTC + reverse-blocking element) either on this board or at the chain's power-source end.

### 7. L7986TR (3.3V rail regulator) input-voltage margin is thin, based on newly-confirmed datasheet figures
**Evidence (Tier 1 netlist + Tier 2, fetched during this review since no datasheet was originally supplied):** U9 (L7986TR) sits directly on the ~34.3V-ceiling V+ bus. External research this review confirmed the part's documented operating input range is **4.5V–38V**. Against the board's own ~34.3V designed ceiling, that leaves only **≈10% margin** to the top of the documented operating range — thin for a rail that single-handedly powers the MCU, gate-driver logic, and encoder. This review could not confirm the *absolute maximum* rating (distinct from the recommended operating range) or quiescent/switching-loss figures in the time available (see KGR).
**Confidence: 60% (Moderate)** — real concern, but capped pending the absolute-maximum-rating confirmation.
**Action: KGR (see below) —** confirm L7986TR absolute max VIN and cross-check against actual maximum pack voltage (same battery-chemistry answer needed for Issue 5) before full-bus-voltage power-up.

---

## IMPROVEMENTS (non-blocking, worth addressing)

- **Zero hardware deadtime margin on STDRIVE101 (DT/MODE tied to GND via R3=0Ω).** This selects INHx/INLx mode with driver-level interlock only (simultaneous-high is still hardware-blocked) but no internally-generated deadtime gap — all commutation deadtime margin must come from TIM1's `BDTR.DTG` register in firmware. Valid, documented configuration; flagged for cross-discipline (HW/FW) confirmation before first bridge power-up. Confidence: 85% (High).
- **Realistic continuous phase current is materially lower than the "120A"-class MOSFET headline figure.** Two independent quantified analyses converged: the 3mΩ/3W shunts (R54-R56) hit their rated dissipation at √(3W/0.003Ω) ≈ **31.6A**; the STL180N6F7's *PCB-mount* (no external heatsink) rating is **32A continuous at 25°C board temp, dropping to 20A at 100°C** (Rthj-pcb = 31.3°C/W) — a very different number from the 120A case-cooled headline figure. Both land in the same ~20-32A per-phase band. Needs the actual target actuator current spec and PCB layout (copper pour/thermal vias) to close out properly. Confidence: 90% (Very High) on the arithmetic/datasheet figures; severity depends on unconfirmed target spec.
- **Single GND net with no AGND/PGND separation** feeding both the switching power stage and the small-signal current-feedback op-amp bias network — a plausible noise/ground-bounce risk on the current-sense signal that is ultimately layout-dependent (no layout supplied). Confidence: 65% (Moderate).
- **CAN bus is limited to classical rates (≤1Mbps)** by the TCAN330 transceiver choice (not a CAN-FD-at-speed-capable "G" part) even though the STM32G431's peripheral is FDCAN1-capable. Not a defect — just a constraint to document for firmware/fieldbus configuration (no bit-rate-switch in the data phase). Confidence: 90% (High).
- **OPAMP1/2/3 VOUT pins are repurposed for other functions** (floating / PHY_RST / TIM1_CH3N) — firmware must configure all three internal op-amps in an ADC-internal-routing mode rather than driving the physical VOUT pin. Deliberate-looking, consistent pattern across all three channels. Confidence: 80% (High) on the pin-sharing fact.
- **STM32G4 UCPD "dead battery" pull-downs are active by default** on PB4 and PB6 (this design's `STATUS` LED pin) whenever PA9/PA10 (this design's VH/WH gate-PWM outputs) are high, until firmware sets `UCPD1_DBDIS`. Well-documented silicon behavior, not a design defect — needs an explicit early-boot disable call. Confidence: 70% (Moderate-High).
- **GPIO_BEMF shared auxiliary node has no bleed/discharge path** (diode-OR structure only, no resistor to GND) — as wired it can only be pulled toward the highest active phase and can't actively return low, so it is not usable as a live comparator-style trigger in its current form. The three individual BEMF1/2/3 taps (used for six-step sensing) are unaffected and correctly wired. Ask Owner the intended use of this specific shared node; add a bleed resistor (10-47kΩ) in the next rev if it's meant to be an active trigger. Confidence: 70% (Moderate-High) on the electrical behavior.
- **Floating/unused MCU pins** (PC15, PA2/OPAMP1_VOUT, PB4) should be explicitly configured (analog mode or defined GPIO state) at firmware boot rather than left in reset-default state. Minor hygiene item.
- **Resonator part-number mismatch:** the netlist labels Y2 as a Murata "CSTCE" family part while the BOM specifies "CSTNE8M00G55Z000R0" — both plausible 8MHz 3-pin resonators but different families; reconcile which is actually intended.
- **Documentation-only items (no engineering action needed):** the BOM's description text for STDRIVE101 ("9-20V") is inconsistent with the actual datasheet's 5.5-75V operating range — resolved by evidence hierarchy (datasheet outranks a BOM/distributor blurb) with no schematic impact; schematic sheet title blocks show non-sequential sheet numbers (2/4, 4/4, 5/4, 6/4) and a revision-field literal of "A" alongside a separate "REV F" banner — worth cleaning up before this is used as a controlled manufacturing record, but no electrical impact.

---

## WHAT WENT WELL

- **TIM1 PWM channel mapping is fully valid and cleverly pin-economized** — all six complementary channels (UH/UL/VH/VL/WH/WL) map to correct, conflict-free STM32G431 alternate-function pins, independently confirmed against the datasheet's pin table by two separate reviewers, including a smart choice (routing CH1N through PC13 instead of PA7) that freed PA7 for the current-sense op-amp input it needed. Confidence: 95% (Very High).
- **Internal OPAMP1/2/3 pin assignments for current sensing are correct and consistent** with the shunt-amplifier nets, confirmed independently by two reviewers against the datasheet's alternate-function table. Confidence: 90% (Very High).
- **The current-feedback bias/offset resistor network is a coherent, textbook bidirectional-shunt-sensing design**, consistent with ST's own G4 FOC reference architecture for centering a bidirectional current signal within the ADC's usable range. Confidence: 65% (Moderate — resistor math confirmed, exact firmware PGA gain not cross-checked).
- **Dual sensing strategy (FOC via encoder+shunts, plus a six-step BEMF fallback) is a deliberate, well-justified redundancy**, not unnecessary complexity — each per-phase BEMF tap is individually and correctly wired with proper divide-and-clamp protection. Confidence: 65-85% depending on sub-element.
- **Every power MOSFET has a gate-source pulldown** (10kΓ¦, defined off-state during power-up/tristate/fault). Confidence: 90% (Very High).
- **MCU analog supply (VDDA/VREF+) is properly isolated from the digital 3.3V rail** via a ferrite bead + RC filter — good practice for a design leaning on internal op-amps for current sensing. Confidence: 80-90%.
- **CAN transceiver control pins are correctly biased** for always-on normal operation (SHDN and silent-mode pins both correctly grounded/pulled). Confidence: 80-90%.
- **Software-selectable CAN bus termination** via an analog switch, letting any board in the daisy chain act as bus-end termination depending on position — a sound choice for a chained multi-actuator architecture, and the dual XT30 power+CAN connectors are correctly wired in parallel for that daisy chain. Confidence: 80%.
- **STDRIVE101's VS/VM tie is correctly satisfied** (gate-driver supply and power-stage supply on the same V+ net, exactly as the datasheet mandates). Confidence: 95%.
- **AS5600L power-pin configuration (VDD5V + VDD3V3 tied together) is confirmed correct** per the AS5600L-specific datasheet (fetched during this review) — required for 3.3V-only operation. Confidence: 95% (Very High, now primary-source-confirmed).
- **SWD/debug interface is fully standard** — matches the official STLINK-V3 STDC14 pinout exactly on pins 1-12 (only the two VCP UART lines are swapped, see Immediate Issue 4), so a stock STLINK-V3 cable will mate and debug correctly out of the box. NRST is correctly decoupled with no unnecessary external pull-up (relies on the MCU's documented internal weak pull-up). Confidence: 90-95%.
- **I2C1 (encoder bus) uses the correct Fast-mode-plus-capable pins**, and the SPI header pair to the off-board EtherCAT (LAN9252) module is complete — every signal that interface actually needs (SI/SO/SCK/SCS/IRQ/RST plus both distributed-clock SYNC lines) is present and correctly named, with nothing missing. Confidence: 90%.
- **STDRIVE101 DT/MODE strapping is correctly paired with the chosen MCU-driven deadtime approach** — a consistent, deliberate design choice, not a mismatch. Confidence: 85%.
- **The bus-voltage ADC input has its own overvoltage protection** via a Schottky clamp. Confidence: 85%.

---

## OPEN QUESTIONS FOR THE OWNER (design-intent only — not externally researchable, not filed as KGRs)

1. Was disabling STDRIVE101's CP/SCREF hardware protection and leaving nFAULT unconnected (Immediate Issue 1) an intentional "software-only protection" decision, or an oversight?
2. What is the intended use of the shared `GPIO_BEMF` node — is it meant as a live comparator trigger (in which case it needs a bleed resistor), or something else?
3. `24LC014.pdf` (I2C EEPROM datasheet) was supplied, but no EEPROM appears anywhere in the netlist or BOM, and the only I2C bus present already carries the AS5600L encoder with no second address visible. Is persistent config (calibration constants, CAN node ID, etc.) intended to live in MCU flash instead, is an EEPROM planned for a future revision, or was this datasheet included in error?
4. JP1/JP2/JP3 (current-feedback op-amp inverting-input shorting jumpers) don't appear in the BOM at all — please confirm this is a deliberate DNP-by-default (sensible for a fielded unit) rather than an oversight in BOM generation.
5. Please confirm the schematic sheet-numbering (2/4, 4/4, 5/4, 6/4) and revision-field ("A" vs the "REV F" banner) inconsistencies before this is used as a controlled manufacturing record.

---

## KNOWLEDGE GAP REQUESTS FILED

See `00_company/knowledge_gap_register.md` for the summary table and `00_company/kgrs/` for full write-ups:
- KGR-20260830-01 — Target motor/actuator current spec (continuous/peak per phase) — Priority High
- KGR-20260830-02 — Battery pack chemistry/cell count for the actuator bus — Priority High
- KGR-20260830-03 — L7986TR absolute-maximum VIN rating + quiescent/switching-loss figures (operating range 4.5-38V confirmed this review; abs-max still open) — Priority Medium-High
- KGR-20260830-04 — PCB layout (copper pour extent, thermal via count/pattern under Q2-Q7 and the shunts) — Priority High

Lower-priority open items tracked in `04_projects/Custom_Motor_Controller/open_gaps.md` rather than as full KGRs: upstream BMS/fuse documentation for the daisy chain; AS11P2TLRQ full datasheet (attempted this review, not obtained); RM0440 confirmation of this specific G431CBU6 die revision's `nBOOT_SEL` default; Murata resonator exact part datasheet.

---

## Confidence and evidence-tier discipline note

Every finding above cites its evidence source. Where this review reached outside the originally-supplied file set (AS5600L-ASOM datasheet, L7986TR operating range, STM32G4 `nBOOT_SEL` default behavior), those sources were fetched live during this review under the Owner's Phase 2 CKE external-access authorization (2026-08-30) and are cited as such — Tier 2 (manufacturer datasheet) or Tier 2/4 (ST community — official moderator response, treated as a step below a manufacturer datasheet since it describes cross-revision inconsistency rather than a single documented spec) per Charter Section 10. No finding above asserts higher confidence than its underlying evidence tier supports, and no datasheet numbers, test data, or layout details were invented — where evidence was insufficient (PCB layout, target current spec, battery chemistry, AS11P2TLRQ behavior), that is stated plainly and routed to a KGR or an Owner question rather than guessed.
