# fw outbox — library to Claude Code (Custom Motor Controller)

Set up 2026-10-31 (D-KB-2026-10-31-01, `02_standards/role_workflow.md`). The CKE appends tasks here; Claude Code reads this at session start (STATE.md points here), does each task, writes the D-FW entry, appends results to `fw_inbox.md`, then reports the D-FW ID in fw_inbox.md; the CKE moves the line to "Done" (practice since 2026-11-01). One line per task:
`- YYYY-MM-DD | id | gate | task | library source`
gate = none, or a decision that must be recorded in a D-KB entry first (Chief Engineer, `00_company/owner_delegation.md`), or "Owner at bench". Do not run a task whose gate is unrecorded; park it, append the reason to `fw_inbox.md`, and continue with the next task. Never stop all testing for one blocked item.

## Pending
- 2026-11-01 | OB-26 | only if the Owner uncouples the gearbox (else skip) | Free-rotor tracking-error lag and iq versus speed at 2 rad/s ramps at 0.5 A, to check the 0.20 rad and 0.35 A abort thresholds | same
- 2026-11-02 | OB-28 | rotor free of the gearbox (Owner uncouples; else skip) | Measure the host-stop watchdog in POSITION and VELOCITY modes: held setpoint duration, DAMPING / error 0x40, rotor travel in the 1 s after loss at 2 rad/s. Needed before -00 | decisions/2026-11.md D-KB-2026-11-02-02
- 2026-11-02 | OB-34 | rotor free of the gearbox (Session A, Owner at bench) | Log 30 ms torque pulses at 0.5, 0.65, 0.8, 1.0 A on the free rotor (limits per the -03 table, both directions, alternating, speeds below those already run free) and replay the instant guard on them; also replay the -11b S0 data when it exists; report false trips, row rates and the margins; N becomes 12 on any false trip, tell the Chief Engineer | same
- 2026-11-02 | OB-36 | none | Apply D-KB-2026-11-02-11: update the fw run sheet to the approved checklist `session_checklist_2026-11-02.md` (library project folder, read it), and replace the freetravel.py start check with (a) same power session, (b) within 5 deg output of the map mid-point and at least 25 deg from either extreme, (c) live angle minus (map rest angle + the ladder's logged net displacement) within 2 deg output (about 340 counts), refuse and ask on (c); ladder.py must log its net displacement for it; no second hand map except after a reboot, 0x40 or a failed (a)/(b); replay the unit tests and update the checks | decisions/2026-11.md D-KB-2026-11-02-11
- 2026-11-02 | OB-37 | Owner confirmed in owner_notes.md that the supply is on at 22 V / 1 A with the relays open (else park as the first item of Session A) | Dry run of the changed ladder.py and freetravel.py at zero demand, torque PDO streaming off, nothing moves, with the abort and stop.flag paths; report any 0x254 mismatch; end with SAFE TO POWER DOWN and the relays open | same
- 2026-11-02 | OB-38 | none | Owner scope change (D-KB-2026-11-02-13): no thermal testing. Add a --thermal flag, default OFF, to freetravel.py, stopramp.py, the run scripts and runlog: keep the thermocouple channels, baselines, cool-down and the 50/+15, 45/+10, 60/+20 values in the code unused; record "thermal: none, Owner decision 2026-11-02" in the run metadata; temperature columns optional (NaN); remove thermal checks from the release and go files. Ends are named low end and high end from the hand map and the torque and velocity sign found at first contact (no CW / CCW labels); drop the witness-mark inputs | decisions/2026-11.md D-KB-2026-11-02-13
- 2026-11-02 | OB-39 | none | Time budget and touch check in code (stop plan section "Time budget and touch check"): per-run cap on seconds with nonzero demand (-00 10 min, -01 3 min, -03 4 min, any single hold 60 s); session budget file (cumulative seconds at 0.35 A or more and at 0.65 A or more: 15 min and 3 min), reset only by a new session file written by the Owner or the Chief Engineer; enforced rest timers (5 min after a run with 0.65 A or more, 2 min after others) before a run can start; a pause prompt "touch check and nothing moved: OK or STOP" that must read OK before continuing; contact-angle shift check at session start and after S2 (against -01's contact angle, band plus 32 counts). Unit tests; dry run per OB-37 rules | same
- 2026-11-02 | OB-40 | none | OB-28 in coupled form (D-KB-2026-11-02-13): hold mid-travel in POSITION mode at 0.5 A (0x254 = 1.000 A), cut the stream, record mode, error 0x40 and any motion; no uncoupling needed. Hand map first, Owner at the bench; keep the -00 ramp at 1.0 rad/s until this is on record. OB-26 and OB-34 are not needed for -00 or -01 (OB-34 stays for the guard replay before -03) | same
- 2026-11-02 | OB-41 | none | Persistent demand-on counter file with wall-clock stamps (restart-proof, reset only by a new-day session file from the Chief Engineer or the Owner), counting all runs (ladder pulses by duration, -00, -01, -03, -12); wall-clock rest timers; the -12 guard variant (suppress min(demand + 0.30 A, 0.9 L) and the 100 ms band for -12 only, instant guard at 0.65 A for 8 rows, tracking abort 0.45 rad for Arm B and 0.20 rad for A and C, angle abort 1.0 deg output from the contact angle, demand 0.49 A, host cut 2.0 s); offline tests and replay of the 225,000-row logs through the changed -12 guard | decisions/2026-11.md D-KB-2026-11-02-14
- 2026-11-02 | OB-42 | none | Pause prompts and checks: touch check on the motor can and printed bracket with a second-feel rule, six adapter screws by fingertip, photo viewpoint prompt, the 0.10 A reference hold at every pause (within 10 counts of the pre-S0 value), contact-angle check after S2, S3 and S4, torque sign logged and refusal if it differs from -01's end | same
- 2026-11-02 | OB-43 | none (free rotor, hook build per T-2026-10-30-P3) | Read the stall-trip code path (foc_controller.c) and measure with the frozen-encoder hook at a 0.5 A limit, 5 trips: what the IDLE reaction latches (error code, whether a new mode request is accepted without a power cycle), whether the SWD limit survives, whether anything is written to flash, the time from the trip to iq below 10 %, and the Arm C re-request behaviour (3 immediate re-requests). Report in one entry. -12 waits for it | same
- 2026-11-02 | OB-44 | the Owner's cold 5010 resistance reading in owner_notes.md (L12) | Recompute the heating table from the measured 5010 resistance and report the 60 s bound against the +15 C figure (30 g winding assumption); the Chief Engineer halves the caps before -03 if it is exceeded | same

## Done
- 2026-11-02 | OB-33 | done, D-FW-2026-11-01-39 (fw commit 164aec7, local); closed by CKE D-KB-2026-11-02-10
- 2026-11-02 | OB-35 | done, D-FW-2026-11-01-40 (draft in 00_incoming, filed as session_checklist_draft_2026-11-02.md); closed by CKE D-KB-2026-11-02-10
- 2026-11-02 | OB-30 | done, D-FW-2026-11-01-36 (fw commit 5c04998); closed by CKE D-KB-2026-11-02-08
- 2026-11-02 | OB-31 | done, D-FW-2026-11-01-37 (fw commit 5c04998); closed by CKE D-KB-2026-11-02-08
- 2026-11-02 | OB-32 | done, D-FW-2026-11-01-38 (fw commit 5c04998); closed by CKE D-KB-2026-11-02-08
- 2026-11-02 | OB-24 | done, D-FW-2026-11-01-32; closed by CKE D-KB-2026-11-02-03
- 2026-11-02 | OB-25 | done, D-FW-2026-11-01-33; closed by CKE D-KB-2026-11-02-03
- 2026-11-02 | OB-27 | done, D-FW-2026-11-01-34; closed by CKE D-KB-2026-11-02-03
- 2026-11-02 | OB-29 | done, D-FW-2026-11-01-35; closed by CKE D-KB-2026-11-02-03
- 2026-11-02 | OB-20 | done, D-FW-2026-11-01-28; closed by CKE D-KB-2026-11-02-01
- 2026-11-02 | OB-21 | done, D-FW-2026-11-01-29; closed by CKE D-KB-2026-11-02-01
- 2026-11-02 | OB-22 | done, D-FW-2026-11-01-30; closed by CKE D-KB-2026-11-02-01
- 2026-11-02 | OB-23 | done, D-FW-2026-11-01-31; closed by CKE D-KB-2026-11-02-01
- 2026-11-01 | OB-16 | done, D-FW-2026-11-01-24; closed by CKE D-KB-2026-11-01-17
- 2026-11-01 | OB-17 | done, D-FW-2026-11-01-26; closed by CKE D-KB-2026-11-01-17
- 2026-11-01 | OB-18 | done, D-FW-2026-11-01-25; closed by CKE D-KB-2026-11-01-17
- 2026-11-01 | OB-19 | done, D-FW-2026-11-01-27; closed by CKE D-KB-2026-11-01-17
- 2026-11-01 | OB-15 | done, D-FW-2026-11-01-23; closed by CKE D-KB-2026-11-01-13
- 2026-11-01 | OB-12 | done, D-FW-2026-11-01-20; closed by CKE D-KB-2026-11-01-11
- 2026-11-01 | OB-13 | done, D-FW-2026-11-01-21; closed by CKE D-KB-2026-11-01-11
- 2026-11-01 | OB-14 | done, D-FW-2026-11-01-22; closed by CKE D-KB-2026-11-01-11
- 2026-11-01 | OB-11 | done, D-FW-2026-11-01-19; closed by CKE D-KB-2026-11-01-09
- 2026-11-01 | OB-07 | done, D-FW-2026-11-01-15; closed by CKE D-KB-2026-11-01-07
- 2026-11-01 | OB-08 | done, D-FW-2026-11-01-17; closed by CKE D-KB-2026-11-01-07
- 2026-11-01 | OB-09 | done, D-FW-2026-11-01-18; closed by CKE D-KB-2026-11-01-07
- 2026-11-01 | OB-10 | done, D-FW-2026-11-01-16; closed by CKE D-KB-2026-11-01-07
- 2026-11-01 | OB-02 | done, D-FW-2026-11-01-10 (master 7e7f59b); closed by CKE D-KB-2026-11-01-04
- 2026-11-01 | OB-03 | done, D-FW-2026-11-01-12; closed by CKE D-KB-2026-11-01-04
- 2026-11-01 | OB-04 | done, D-FW-2026-11-01-14 (master 5831c44); closed by CKE D-KB-2026-11-01-04
- 2026-11-01 | OB-05 | done, D-FW-2026-11-01-13; closed by CKE D-KB-2026-11-01-04
- 2026-11-01 | OB-06 | done, D-FW-2026-11-01-11; closed by CKE D-KB-2026-11-01-04
- 2026-10-31 | OB-01 | closed by CKE 2026-11-01 (D-KB-2026-11-01-01): confirmations D-FW-2026-11-01-01, tests -02..-09 D-FW-2026-11-01-02..09. Not run: -01 (Owner, Jetson), -10 (Owner scope), -11, -12 (held)
