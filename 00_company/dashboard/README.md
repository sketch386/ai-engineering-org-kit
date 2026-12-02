# Owner Dashboard

A private web dashboard for the Owner to see the org's roster, who's currently
active, and what needs an Owner decision. Built as a Claude Artifact (hosted
page, private to the Owner's claude.ai account) -- URL is tracked in the
Owner's own conversation history, not restated here.

## How this stays current

The dashboard's data lives in the artifact's own database, not in this repo.
This repo is the *source*; syncing means asking the Chief Knowledge Engineer
(a Cowork session with access to this folder) to refresh the dashboard, and it
re-reads the files below and pushes an updated snapshot.

### 1. Roster / live status -- `00_company/status/roster_status.json`

One entry per active role (`00_company/org_chart.md`). Fields: `status`
(`idle` | `active`), `current_task`, `project`, `since`, `last_focus`.

**Convention:** whichever Claude surface picks up a task under a role's
mandate -- this Cowork session, or a local Claude Code subagent (e.g.
`04_projects/Custom_Motor_Controller/claude_code_setup/agents/`) -- updates
that role's entry directly in this file: set `status: "active"`,
`current_task`, `project`, and `since` (today's date) when starting, and set
`status` back to `"idle"` (moving the task into `last_focus`) when done. This
is a manual, honor-system convention -- there's no automatic process watching
Claude sessions, so a stale "active" entry just means nobody updated it yet.

### 2. Pending Owner decisions

Not a separate file -- the dashboard's "Needs your response" list is curated
by the CKE directly from the existing tracking documents each time it syncs:

- `00_company/knowledge_gap_register.md` + `00_company/kgrs/*.md` (formal
  KGRs)
- Each project's `open_gaps.md` (e.g.
  `04_projects/Custom_Motor_Controller/open_gaps.md`,
  `04_projects/Berkeley_Humanoid_Lite/open_gaps.md`) for "Owner decision
  needed" items not filed as formal KGRs

This is deliberately *not* duplicated into a new JSON file in the repo --
these markdown documents stay the single source of truth for gap/decision
history; the dashboard is a read-only curated view over them, refreshed on
request.

## Refreshing the dashboard

Ask the Cowork/CKE session (in this project) to "sync the dashboard." It will:
1. Re-read `00_company/status/roster_status.json`.
2. Re-scan `00_company/knowledge_gap_register.md` and each project's
   `open_gaps.md` for open/researching items.
3. Push the updated roster + pending-items snapshot into the dashboard's
   database.

There's no automatic schedule yet -- refresh is on-demand. If this becomes
annoying, a scheduled task can be set up to sync automatically (ask for it).
