# 02_standards/test_planning.md

**Status:** in force by Owner instruction 2026-10-23 (D-KB-2026-10-23-03). Owner of standard: Chief Knowledge Engineer. Subordinate to the Charter.

**Why:** on 2026-10-23 a CKE bench plan proposed tests already run, because STATE.md lists pass/fail by HW ID only and the proof sits in the firmware repo's decision entries. A plan built from STATE alone repeats finished work.

## Rule (roles that plan or propose tests: Chief Engineer, Verification & Test, Technical Integration/PM, CKE)
1. Before proposing a test, check the owner's test record for that item. Custom Motor Controller: fw `docs/hardware_validation_issues_index.md`, fw `docs/decisions_index.md`, and fw `docs/test_index.md` (one line per bench or software test: ID, status, board, D-FW ID; Claude Code owns it).
2. Every plan has two lists. "Already tested": each item cites a D-ID. "Untested": each item says "untested per index" and names the index checked. No item may appear in neither.
3. The plan carries one line `Index checked: <file> @ <commit hash>, <date>`. A plan without it is a draft, not a plan.
4. A test is named by date and number, `T-YYYY-MM-DD-NN`, never a bare "Test 2". Old Test 1 to 5 numbering is closed.
5. If the index and a decision entry disagree, the decision entry wins; flag the index to its owner (fw-owned, do not edit it from the library).
6. Proposed pass criteria not found in a record are labeled "proposed".

## Ownership
Test results are firmware-repo facts (`knowledge_sync.md` bright-line test). The library never keeps a second copy of the test list, only the plan and the check.

## Check
`05_records/metrics/check_test_plans.py` (run with the weekly report) flags any `bench_test_plan_*.md` with no "Index checked" line, no "Already tested" section, or an index hash that is not the latest touching the index files. The weekly report lists the result.
