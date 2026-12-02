# 02_standards/context_budget.md

**Status:** APPROVED by Owner 2026-09-26 (D-KB-2026-09-26-01). Amended 2026-09-28 (D-KB-2026-09-28-11): S3 tombstone row, S4 items 1, 2, 6, 7; S9 metrics and efficiency section (D-KB-2026-09-28-12). S2 Tier 0 for filing roles (D-KB-2026-10-10-02).
**Owner of standard:** Chief Knowledge Engineer
**Authority:** Subordinate to MASTER_OPERATING_CHARTER.md. Where this standard and the Charter conflict, the Charter wins.

## 1. Why this exists

Every message resends the whole conversation, including the full text of every file read earlier in the session. A file read once is paid for on every later turn. A file rewritten in full is paid for as output, which is the most expensive kind of token. Append-forever records make both costs grow without bound.

**Goal:** a role can do routine work after loading about 6 KB of context. Anything beyond that is loaded deliberately, in targeted slices.

## 2. Context tiers

| Tier | Loaded when | Files | Budget |
|---|---|---|---|
| 0: Always | Every session, once | `00_company/CHARTER_CORE.md`, the active role file only, the active project's `STATE.md`. Filing roles (Chief Knowledge Engineer, Knowledge Librarian) also read `README.md` from the top through the end of its "Rules" section (about 2.7 KB), because structure and filing rules live there (D-KB-2026-10-10-02). | ~6 KB total (~9 KB for filing roles) |
| 1: Navigate | When looking something up | `00_company/charter_index.md`, `decisions_index.md`, `open_gaps.md`, `knowledge_gap_register.md`, `03_knowledge/INDEX.md` | Read by search, not whole-file, once over 4 KB |
| 2: Targeted | Only for the specific entry needed | Monthly logs, decision logs, archives, full Charter, KGR files, knowledge files, sources | One entry or section at a time |

The full `MASTER_OPERATING_CHARTER.md` is Tier 2. Read it for Charter disputes, amendments, or when `CHARTER_CORE.md` is silent on a question.

## 3. File structure and size caps

| File | Rule | Cap |
|---|---|---|
| `00_company/CHARTER_CORE.md` | The per-turn rules (evidence discipline, confidence scores, KGR rule, no-fabrication, role activation). Changes only when the Charter changes. | 3 KB |
| `04_projects/<project>/STATE.md` | **Overwritten, never appended.** Current status, blocking items (IDs only), next action, key paths. | 2 KB |
| `04_projects/<project>/decisions_index.md` | One line per decision: `ID \| date \| title \| status \| file`. | One line each |
| `04_projects/<project>/decisions/YYYY-MM.md` | Full decision text, one file per month. | None; read by ID only |
| `04_projects/<project>/open_gaps.md` | OPEN items only. | 8 KB |
| `04_projects/<project>/open_gaps_archive.md` | RESOLVED items, moved here in full. | None; append only |
| `04_projects/<project>/open_gaps_tombstones.md` | One-line pointers to recently resolved items (S4 items 1-2). Not loaded by default; search by ID. | None; pruned at the weekly report |
| `05_records/ingest_log/YYYY-MM.md` | One file per month. Current month is the only one read routinely. | None |
| `05_records/ingest_log/INDEX.md` | One line per month: date range, row count, notable events. | One line each |
| `03_knowledge/INDEX.md` | One line per knowledge file: path, topic, confidence, last verified. | One line each |

Library-level `decisions.md` and `open_gaps.md` follow the same pattern as the project-level files.

## 4. Records integrity (supersedes overwrite-in-place)

This keeps the 2026-09-11 "never silently overwrite" lesson intact while stopping unbounded growth.

1. When an open gap resolves, append `RESOLVED <date>, <decision ID>` to the entry, move the full entry to `open_gaps_archive.md`, and leave a one-line tombstone in `open_gaps_tombstones.md` next to it (`<ID> RESOLVED <date>, see archive (<heading>)`) in the **same edit pass**. `open_gaps.md` carries only a one-line pointer to the tombstone file.
2. Tombstones older than 30 days are removed from `open_gaps_tombstones.md` at the weekly report. The archive entry is the permanent record.
3. Archive files and closed monthly logs are **immutable**. Corrections go in as new entries that cite the original ID.
4. No content is deleted during rotation. Every moved entry must be findable by ID with a text search.
5. Condense open entries: move the full text word for word to the archive and leave a summary of 5 lines or fewer in open_gaps.md (what is open, what it blocks, cited IDs, archive pointer). History moves, it is not rewritten. The 8 KB cap is a target; a finding, not a failure.
6. Cross-reference lists in `open_gaps.md` (items owned by the other repo) use short prefixes, each defined once at the top of the list with its full path: `lib:` = `HumanoidSkillLibrary\04_projects\<project>\`, `fw:` = `custom-motor-controller-fw\docs\`. Line format: `- <IDs> <STATUS> in <library|fw> -> <prefix><file> "<heading prefix>..."[; cites <IDs>][; note]`. The heading prefix must match exactly one heading in the target file (60 characters by default, longer if needed). The archive pointer for condensed sections is implied by item 5 and not repeated. Decision-log cross-references keep full path + ID (`knowledge_sync.md`).
7. Reserve lever, not in force (Owner 2026-09-28): shorten tombstone life below 30 days (e.g. 7) if `open_gaps.md` or `open_gaps_tombstones.md` size becomes a problem. Adopt only by Owner decision.

## 5. Read discipline

1. Search for an ID or heading, then read that range. Do not open whole files over 4 KB.
2. Never re-read a file already read in this session unless it has changed.
3. For logs, read the current month's file, or search older months by ID.
4. Scheduled tasks and reports read `STATE.md`, the indexes, and the current month only, unless a specific check requires more.

## 6. Write discipline

1. Add entries with an append operation. Do not read the file first just to append.
2. Change existing content with a targeted replacement of the exact lines. **Never rewrite a whole file to change part of it.**
3. Full-file writes are allowed only for new files and for `STATE.md`, which is small by design.
4. Write each fact once, in its home file, and cite it everywhere else by ID or path. Do not copy content between files.
5. At the end of every task, update the project's `STATE.md`.
6. One housekeeping entry per session per repo (Owner 2026-09-29, D-KB-2026-09-29-01). Housekeeping = records work with no engineering or Owner-ruling content: cross-ref logs, triage/condense/archive/tombstone moves, catch-up logs, and corrections to such entries. Put all of a session's housekeeping in one D-KB (or D-FW) entry with one index row, adding bullets to it as the session goes. Engineering decisions, Owner rulings, and corrections to engineering entries still get their own entries.

## 7. Session and role discipline

1. **One task per chat.** At the end of a task, the active role updates `STATE.md` and the Owner starts a fresh chat for the next task.
2. **Single-role default.** One role speaks unless the Owner asks for a panel, or Rule 10 (system decisions) requires the Chief Engineer to lead with specialists.
3. On a panel, specialists give their input in five lines or fewer unless asked to expand. The Chief Engineer writes the one consolidated answer.
4. Role invocation prompts load Tier 0 only. They must not instruct a role to read the full Charter, a full log, or another role's file on activation.

## 8. Scheduled tasks

1. **Diff-based.** Each task reads `05_records/.last_run_<task>` (an ISO timestamp), checks only files changed since then (git log or modification time), then writes a new timestamp.
2. If nothing changed, the task writes one line to the current month's log and exits.
3. The weekly report additionally checks every file in Section 3 against its cap and lists violations as findings.

## 9. Enforcement

- The weekly report includes a "Context budget" section: Tier 0 total size, any capped file over its cap, any files over 20 KB, and any role file or invocation prompt that references a Tier 2 file.
- A cap violation is a finding for the CKE to fix, not a blocker for engineering work.
- Metrics (D-KB-2026-09-28-12): the weekly run executes `05_records/metrics/measure.py --append`, which appends one row to `05_records/metrics/weekly_metrics.md` (session-start load, capped-file sizes, indexes, oversize files, commits, new decisions, corrections). The report compares it with the previous row. Token figures are estimates (bytes / 4); actual usage is not visible to the task.
- The weekly report includes an "Efficiency suggestions" section: at most 5, each tied to a metric or an ID, with the estimated saving and whether the CKE can do it or it needs an Owner decision. No suggestion without evidence.
