#!/usr/bin/env python3
"""Flag bench test plans that skip the test-index check (02_standards/test_planning.md).
Read-only. Run: FW_REPO=/path/to/fw python3 check_test_plans.py   Exit 1 if any plan is flagged."""
import os, re, subprocess, sys, glob
# Paths: LIB defaults to this repo's root; set FW_REPO to the firmware repo checkout.
LIB = os.environ.get('LIBRARY_ROOT') or os.path.abspath(os.path.join(os.path.dirname(__file__), '..', '..'))
FW = os.environ.get('FW_REPO', '')
IDX = ['docs/decisions_index.md', 'docs/hardware_validation_issues_index.md', 'docs/test_index.md']
def latest():
    if not FW: return None  # no firmware repo given: skip the index-currency check
    try:
        files = [f for f in IDX if os.path.exists(os.path.join(FW, f))]
        return subprocess.check_output(['git', '-C', FW, 'log', '-1', '--format=%h', '--'] + files, text=True).strip()
    except Exception:
        return None
cur = latest()
bad = 0
plans = glob.glob(os.path.join(LIB, '04_projects', '*', 'bench_test_plan_*.md'))
for p in sorted(plans):
    s = open(p, encoding='utf-8').read()
    name = os.path.relpath(p, LIB)
    m = re.search(r'^Index checked:.*@\s*([0-9a-f]{7,40})', s, re.M)
    issues = []
    if not m: issues.append('no "Index checked: ... @ <hash>" line')
    if not re.search(r'^##\s+Already tested', s, re.M | re.I): issues.append('no "Already tested" section')
    if m and cur and not (m.group(1).startswith(cur) or cur.startswith(m.group(1))):
        issues.append(f'index changed since check (plan {m.group(1)[:7]}, latest {cur})')
    if issues:
        bad += 1; print(f'FLAG {name}: ' + '; '.join(issues))
    else:
        print(f'OK   {name}')
if not plans: print('no bench_test_plan files found')
sys.exit(1 if bad else 0)
