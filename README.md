# ai-engineering-org-kit

A working example of running an AI engineering team as a set of **roles with written rules**, applied to a real project: bring-up and verification of a custom STM32G431 FOC motor controller.

This is the companion to [`agentic-fw-verification`](https://github.com/sketch386/agentic-fw-verification) (the firmware, bench tools, and test evidence). That repo shows what the agents did on the bench. This one shows the organization they worked inside.

> **Status:** a trimmed snapshot of a private working library, shared as-is. It is a record of one person's process, not a framework you can install. The bench evidence covers the no-load bench only.

![AI engineering org: roles and escalation](docs/images/org_roles.png)

*Who decides what, and what happens at low confidence. The escalation flow is a written protocol, not code.*

## The owner's view

The roles read and write a shared library. The owner's console is a small dashboard over it: which role is active, and what the human must answer. Testing sat paused for 29 days waiting on one owner answer (L8, a gearbox build confirmation), and the console shows it.

![Owner Console overview](docs/images/owner_console_overview.png)

![L8 gearbox build confirmation, the blocker](docs/images/owner_console_l8_blocker.png)

![Cross-functional roles](docs/images/org_roles_cross_functional.png)

![Specialist roles](docs/images/org_roles_specialist.png)

## What is here

| Path | What it holds |
|---|---|
| `MASTER_OPERATING_CHARTER.md`, `00_company/CHARTER_CORE.md` | The rules: evidence tiers, the mandatory confidence score, knowledge-gap handling |
| `01_roles/` | One file per role (Chief Engineer, Chief Knowledge Engineer, firmware, controls, test, failure analysis, design review...). Role files define behavior only |
| `00_company/kgrs/`, `knowledge_gap_register.md` | Knowledge Gap Requests: how a role says "I can't answer this without evidence" |
| `02_standards/` | Context budget, role workflow, test planning, knowledge sync |
| `04_projects/Custom_Motor_Controller/` | Project state, 4 months of decision logs, open gaps, bench test plans, reviews, firmware drafts |
| `05_records/` | Ingest log and metrics, including the test-plan checker |
| `GUIDE.md` | The library's own internal README |

The firmware drafts under `04_projects/Custom_Motor_Controller/firmware_drafts/` are early drafts. The current firmware, rewritten after bench testing, is in the companion repo.

## The confidence-and-escalation protocol

Every decision and answer carries `Confidence: XX%`, capped by the evidence behind it (Very High 90-100, High 75-89, Moderate 50-74, Low 25-49, Speculative 0-24). On low confidence the agent does not decide. It consults the owner or files a Knowledge Gap Request to the Chief Knowledge Engineer. An open Critical or High KGR blocks power-up until the risk is accepted in writing.

Be clear about what this is: a **written protocol**, not code. There is no numeric stop threshold enforced by software. The only mechanical checks are a pre-commit hook for decision IDs and `05_records/metrics/check_test_plans.py`. On 2026-10-31 the owner delegated day-to-day decisions to the Chief Engineer role (`00_company/owner_delegation.md`), so escalation to the owner now happens only for what that file reserves.

## Reading this snapshot

- IDs like `D-KB-...` are decision records, `KGR-...` are knowledge-gap requests, `OB-...` are open bench items. Decision logs are append-only, so old entries may be superseded by newer ones.
- Some entries cite `Sources/...` paths (datasheets, web captures, job-posting research). Those files are **not included**: they are third-party material or private. The citations are kept as provenance.
- Local paths were replaced with placeholders such as `<LIBRARY_ROOT>` and `<FW_REPO_ROOT>`.
- `05_records/metrics/check_test_plans.py` takes `FW_REPO=/path/to/firmware` to also check test-index currency.

## License

Apache-2.0, see `LICENSE` and `NOTICE`.
