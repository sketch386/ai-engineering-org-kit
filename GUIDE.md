# HumanoidSkillLibrary

Canonical knowledge base for humanoid robot design and an AI engineering organization, operating under `MASTER_OPERATING_CHARTER.md`.

## Read first
Filing roles (Chief Knowledge Engineer, Knowledge Librarian) read this file from the top through the end of "Rules" at the start of every chat (`02_standards/context_budget.md` S2). Keep structure and filing rules in these sections.

- `00_company/CHARTER_CORE.md`: the per-turn rules every role loads
- `MASTER_OPERATING_CHARTER.md`: supreme law; read in full only for disputes or amendments
- `02_standards/context_budget.md`: what each role loads and how records are read and written (keeps token use low)
- `00_company/org_chart.md` — active vs. latent roles
- `00_company/charter_index.md` — quick-reference index of charter/roles/KGR/project paths
- `00_company/role_invocation_prompts.md` — copy-paste prompt templates per role, with grounding paths, plus how to make the CKE use its Phase 2 external-research authority
- `01_roles/` — one file per active role

## Structure
- `00_incoming/` — drop zone. The Owner drops new files here; the CKE or Knowledge Librarian files each one to its home (raw material to `Sources/`), logs it, and leaves the folder empty
- `00_company/` — org chart, Knowledge Gap Register + template, filed KGRs, weekly reports
- `01_roles/` — active role definitions (role behavior lives only here)
- `02_standards/` — living engineering standards
- `03_knowledge/` — approved, synthesized technical knowledge (`simulation/`, `controls/`, `electrical/`, `mechanical/`, `software/`, `industry_jds/`)
- `04_projects/` — per-project state (`STATE.md` first, then scope, decisions index, open gaps); current project target is Berkeley Humanoid Lite
- `05_records/` — tests, failures, ingest log
- `Sources/` — raw material only (JDs, web captures, papers, books, YouTube, Owner chat exports in `Sources/Owner_Chats/`). Never mix raw and synthesized files.

## Rules
- Every new source gets a line in the current month file of `05_records/ingest_log/`
- New files go through `00_incoming/`, never loose at the library root. A file not covered by these rules: ask the Owner before creating a folder for it
- Owner chat exports: `Sources/Owner_Chats/YYYY-MM-DD_short_title.<ext>`; summaries go in the project (e.g. `04_projects/<project>/reviews/`), never in `Sources/`
- Owner photos and CAD views: `Sources/Owner_Photos/YYYY-MM-DD_short_title.<ext>` (folder approved by the Owner 2026-11-02); describe them in `04_projects/<project>/owner_notes.md`, one ingest-log line per batch
- Owner bench notes and to-dos: append to `04_projects/<project>/owner_notes.md` as dated lines (create the file on first use). Not sources, so no ingest-log line. If the project isn't clear, ask the Owner. An item that changes project status also goes into that project's `STATE.md` next actions
- File names: `Company_Role.md` or `Topic_Skill.md`
- YouTube raw files: `Sources/YouTube/raw/YYYY-MM-DD_channel_short-title.md`; after processing: `Sources/YouTube/processed/` plus updates in the relevant `03_knowledge/` file
- Insufficient information → file a Knowledge Gap Request (`00_company/kgr_template.md`), don't guess

## How to work with this org (Owner quick-reference)
The knowledge base — not the chat — is the durable state. Every KGR, knowledge
file, decision, and role update gets written here in the same turn it's made.
A chat session is just the interface for one working period; nothing is lost
by starting a new one, as long as it has this folder connected.

**Invoking a role** — open a message naming the role and the Charter:
> "You are [Role]. Operate under CHARTER_CORE.md. [task/question]."

Which role, for what:
- **Chief Knowledge Engineer** (default) — evaluate and file new source material
  (docs, datasheets, firmware/schematics); knowledge-base status checks.
- **Motor Controls Engineer / Embedded Firmware Engineer / Electrical-Power
  Engineer** — specific technical questions, answered only from what's already
  filed (no guessing — insufficient evidence opens a new KGR instead).
- **Isaac Sim/Lab Engineer** — simulation-learning side.
- **Independent Design Reviewer** — any hardware design submitted for review
  (org-wide scope, not BHL-limited — see `01_roles/Independent_Design_Reviewer.md`).
- **Chief Engineer / Owner** — calls nothing else can make (open conflicts,
  scope decisions, resource decisions).

Latent roles (PCB/analog/digital, mechanical, dynamics/locomotion, perception/
RL, etc. — see `00_company/org_chart.md`) can be activated by adding/updating
a role file when deeper specialist depth is needed.

Full copy-paste templates per role, each naming the specific files/folders
that role should ground its answer in, are in
`00_company/role_invocation_prompts.md`. That file also covers forcing the
CKE to use its Phase 2 external-research authority (Section 6, active since
2026-08-30) to resolve a specific Knowledge Gap Request instead of waiting on
you to acquire the source — no other role has that access.

**Starting a new chat vs. continuing** — no strict daily rule needed. Good
natural breakpoints:
- One chat per logical unit of work (a KGR investigation, a design review, a
  learning session) rather than by calendar day.
- New chat when switching domains, so each chat's context stays focused and
  easy to review later.
- New chat any time one gets long/slow, or you just want a clean slate.

The only thing every new chat needs is the role + Charter opener above — that's
what makes a fresh chat pick up exactly where the last one left off.

## Glossary
- **KGR** — Knowledge Gap Request. The formal way a role flags "insufficient
  evidence to answer this" instead of guessing (Charter Rule 20 / Anti-
  Hallucination Rule). Template: `00_company/kgr_template.md`. Tracked in
  `00_company/knowledge_gap_register.md` (summary table), full write-ups in
  `00_company/kgrs/KGR-<id>.md`.


- Cross-role work and tasks for Claude Code: `02_standards/role_workflow.md`; library to Claude Code tasks go in `04_projects/<project>/fw_outbox.md`
