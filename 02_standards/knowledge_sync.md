# Knowledge sync — one file, one owner, one direction of copy

> **Paths updated 2026-09-26 (`02_standards/context_budget.md`).** Wherever this file says `decisions.md`, the live location is now the index `decisions_index.md` plus monthly entry files `decisions/YYYY-MM.md` (new entries go in the current month and get an index row). `open_gaps.md` holds open items only; resolved ones are in `open_gaps_archive.md`. Same layout in both repos (firmware repo: `docs/`). The originals are in `_to_delete/` until the Owner removes them. The ownership rules below are unchanged.

**Status: Owner-confirmed 2026-09-11, with two amendments made at Owner's direction** — a
bright-line ownership test in place of the original "pre-implementation vs. implementation"
description, and a drift-detection mechanism to back up the cross-reference habit below. See
`04_projects/Custom_Motor_Controller/decisions.md` D-KB-2026-09-11-03 for the amendment record.

**Why this exists:** on 2026-09-11 the Owner found `decisions.md`/`open_gaps.md`/
`firmware_design_kickoff.md`/`CLAUDE.md` had silently forked between this knowledge library and
the real firmware repo (`custom-motor-controller-fw`) after both sides kept appending
independently post-2026-09-03. Two unrelated decisions ended up sharing the ID `D-2026-09-11-01`
in two different files. See `04_projects/Custom_Motor_Controller/decisions.md` D-KB-2026-09-11-02
for the full incident. This doc is the fix, going forward.

## The rule

Every file that exists in more than one place has exactly one **owner location** where it is
edited, and every other copy is either (a) a one-time, clearly-labeled static snapshot that is
never edited again, or (b) deleted in favor of a pointer to the owner copy. Never two locations
independently appending to "the same" file.

## Ownership map (Custom Motor Controller project)

**The decisions.md/open_gaps.md split, amended 2026-09-11 — bright-line test, not a description:**
the original wording ("pre-implementation vs. implementation decisions") already proved ambiguous
once, on the very incident this doc exists to fix — the FOC current-loop parameters read as
controls-theory knowledge right up until they were the literal values compiled into
`current_controller.h`, at which point they were the firmware repo's. Use this test instead, and
apply it going forward regardless of project phase:

- **Does the decision change firmware source, build configuration, or a parameter actually compiled
  into the binary?** → always the firmware repo's `docs/decisions.md`/`open_gaps.md`, full stop,
  once the repo exists. This holds even for a value that started life as a controls or hardware
  computation — the moment it's implemented, the implementation entry is FW's, and this library's
  entry (if any) becomes a cross-reference, not a duplicate.
- **Everything else** — hardware design, protocol reverse-engineering, KGR research, design
  review findings, cross-source synthesis — stays this library's `decisions.md`/`open_gaps.md`,
  for the life of the project, not just before code exists.
- A decision that has both a knowledge-side rationale and a firmware-side implementation gets
  entries in both files: the firmware repo's entry is authoritative for the implemented values,
  this library's entry states the rationale and cross-references the FW entry by full path + ID
  rather than restating the numbers.

| File | Owner | Other copies |
|---|---|---|
| Firmware-implementation decisions (timing, drivers, calibration, build/board bring-up specifics, any compiled parameter — see bright-line test above) | `custom-motor-controller-fw/docs/decisions/YYYY-MM.md`, index `docs/decisions_index.md` (the firmware repo) | none — this project's own `decisions.md` does not duplicate firmware-repo entries; it cross-references by full path + ID instead |
| Everything else — hardware design, protocol reverse-engineering, KGR research, design review, cross-source synthesis | `04_projects/Custom_Motor_Controller/decisions/YYYY-MM.md`, index `decisions_index.md` (this library) | none |
| `open_gaps.md` | same split as above, same reasoning | — |
| `firmware_design_kickoff.md` | this library (`04_projects/Custom_Motor_Controller/`) — it's sourced/derived knowledge-base material | firmware repo's `docs/firmware_design_kickoff.md` is a **static snapshot**, copied in once at repo bring-up; do not edit it there — if it needs updating, re-copy the current library version in and note the re-copy date at the top of the file |
| `CLAUDE.md` | firmware repo root (it's the live, in-use agent context file for that repo) | this library's `claude_code_setup/CLAUDE.md` is the **original template**, frozen as of 2026-09-03 — it is a starting point for a *new* repo bring-up, not current guidance for this repo |
| `.claude/agents/*.md` | firmware repo (live subagent definitions actually in use) | `claude_code_setup/agents/*.md` in this library is the template origin — same frozen-template relationship as CLAUDE.md |
| `firmware_drafts/*` (this library) / `drafts/*` (firmware repo) | whichever side wrote the draft, at time of writing | the other side's copy is a **one-time handoff snapshot** — mark its README "SUPERSEDED" or "integrated as of \<date\>" once the real repo has its own implementation, same convention `firmware_drafts/2026-09-10_foc_control_loop/README.md` now uses |
| `reference/BHL_Recoil/` (firmware repo) | — | static copy of this library's `Sources/Web/BHL/Recoil/`, background reading only, never edited in place — this one is already working as intended |

## ID namespacing (new, from 2026-09-11 forward)

Existing decision IDs are NOT renumbered (both files are append-only, already cross-referenced
elsewhere) — the historical `D-2026-09-11-01` collision stands as a known wart. From today:

- Decisions filed in this library's `decisions.md` use `D-KB-YYYY-MM-DD-NN`.
- Decisions filed in the firmware repo's `docs/decisions.md` use `D-FW-YYYY-MM-DD-NN`.
- A decision that needs to reference one from the other file cites it by full relative-to-org path
  **and** ID (e.g. "see `custom-motor-controller-fw/docs/decisions.md` D-FW-2026-09-11-01"), never
  the bare ID alone.

## The one habit that prevents this recurring

Whichever session (this Cowork/CKE session, or local Claude Code in the firmware repo) makes a
decision the *other* side will need to know about, it says so in that session's own next reply to
the Owner, and the Owner (or the next session touching the affected file) adds a one-line
cross-reference — not a duplicate entry — in the other file. There is no automated sync between an
OneDrive-synced knowledge library and a separate local git repo, so cross-referencing itself stays
a habit. From 2026-09-29 a cross-reference that is only record-keeping goes in that session's single housekeeping entry, not an entry of its own (`context_budget.md` S6 item 6, D-KB-2026-09-29-01). If it lapses again, the symptom will be the same: file sizes and ID sequences quietly
diverging until an ID collides or a stale copy gets trusted.

## Drift detection (new, amended 2026-09-11)

The ID prefixes above stop a collision from being silent. They don't stop the underlying drift —
the habit above is still the only thing that keeps the two sides in sync, and it already failed
once for roughly a week before anyone noticed. Two backstops, since a missed collision is now
loud but a missed cross-reference still isn't caught until someone goes looking:

- **Firmware repo (real git repo, can have real automation):** add a pre-commit hook or CI check
  in `custom-motor-controller-fw` that fails a commit touching `docs/decisions/*.md` (or the retired `docs/decisions.md`) unless the new
  entry's ID matches `D-FW-YYYY-MM-DD-NN`. This is Technical Integration/PM or Embedded Firmware
  Engineer's to implement in that repo — this library can't reach into it. Filed as an open item;
  see `04_projects/Custom_Motor_Controller/open_gaps.md`.
- **Knowledge library (OneDrive-synced, no hooks available):** the CKE's existing Friday Weekly
  Knowledge & Organizational Health Report (Charter Section 8) gets a standing checklist line:
  "cross-repo divergence check — any decision/open-gap made on one side since last week without a
  cross-reference on the other?" This doesn't require new tooling, just adding the question to a
  report that already exists and already runs weekly.

Neither backstop makes the habit optional. They exist because a convention with no periodic check
is exactly the failure mode that produced the 2026-09-11 incident this whole file is a response to.

## Claude Code inbox (added 2026-10-09, D-KB-2026-10-09-02)
Weekly checklist line: process `04_projects/Custom_Motor_Controller/fw_inbox.md` "Pending" — log each line as a cross-ref or library fact under the run's housekeeping D-KB entry, then move it to "Processed" with that ID. fw `CLAUDE.md` "Library sync" tells Claude Code to read library STATE.md at start and fill the inbox at end.

## Weekly run edits to fw docs/ (Owner, 2026-10-24, D-KB-2026-10-24-01)
Amends the ownership map. The weekly CKE run may make **mechanical** edits in `custom-motor-controller-fw/docs/` records: cross-reference lines, index rows, tombstone moves, and correcting a statement that a fw decision/test entry already contradicts (cite the entry). It leaves them uncommitted and lists them in the report for Claude Code or the Owner to commit. Still off-limits to the CKE: firmware source, build files, `CLAUDE.md`, `.claude/`, `hooks/`, and any new decision or result (those need a D-FW entry written by Claude Code). Ground truth for push/ahead-behind state comes from `05_records/sync_status.md` (written by the Owner-side `sync_status.ps1`), not from notes. Drafts: `04_projects/Custom_Motor_Controller/firmware_drafts/2026-10-24_sync_automation/`.
