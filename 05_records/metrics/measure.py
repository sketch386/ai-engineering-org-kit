#!/usr/bin/env python3
"""Weekly context-budget and activity metrics (context_budget.md S9, D-KB-2026-09-28-12).

Read-only except for appending one row to weekly_metrics.md when run with --append.
Run from any directory on the device workspace:  python3 <this file> [--append]
Token figures are ESTIMATES (bytes / 4); actual token usage is not visible to this script.
"""
import os, re, subprocess, sys, datetime as dt
H = os.environ['HOME']
LIB = os.path.join(H, 'mnt', 'HumanoidSkillLibrary')
FW = os.path.join(H, 'mnt', 'custom-motor-controller-fw')
CMC = os.path.join(LIB, '04_projects', 'Custom_Motor_Controller')
OUT = os.path.join(LIB, '05_records', 'metrics', 'weekly_metrics.md')
try:
    from zoneinfo import ZoneInfo
    today = dt.datetime.now(ZoneInfo('America/Chicago')).date()
except Exception:
    today = (dt.datetime.utcnow() - dt.timedelta(hours=5)).date()  # fallback: CDT
since = today - dt.timedelta(days=7)

def sz(p):
    try: return os.path.getsize(p)
    except OSError: return None
def kb(b): return '-' if b is None else f'{b/1024:.1f}'
def tok(b): return '-' if b is None else f'{round(b/4/100)/10:.1f}k'
fw_ok = os.path.isdir(os.path.join(FW, 'docs'))

# Session-start loads (what every chat / Claude Code session pays before doing work)
charter = sz(os.path.join(LIB, '00_company', 'CHARTER_CORE.md'))
roles = {f: sz(os.path.join(LIB, '01_roles', f)) for f in os.listdir(os.path.join(LIB, '01_roles'))
         if f.endswith('.md') and not f.startswith('LEGACY')}
cke = roles.get('Chief_Knowledge_Engineer.md') or 0
maxrole = max(roles.values())
state = sz(os.path.join(CMC, 'STATE.md'))
tier0_cke = charter + cke + state
tier0_max = charter + maxrole + state
claude_md = sz(os.path.join(FW, 'CLAUDE.md')) if fw_ok else None
agents = sum(sz(os.path.join(FW, '.claude', 'agents', f)) or 0 for f in os.listdir(os.path.join(FW, '.claude', 'agents'))) if fw_ok and os.path.isdir(os.path.join(FW, '.claude', 'agents')) else None

files = {
 'lib open_gaps': os.path.join(CMC, 'open_gaps.md'),
 'lib tombstones': os.path.join(CMC, 'open_gaps_tombstones.md'),
 'lib decisions_index': os.path.join(CMC, 'decisions_index.md'),
 'fw open_gaps': os.path.join(FW, 'docs', 'open_gaps.md'),
 'fw tombstones': os.path.join(FW, 'docs', 'open_gaps_tombstones.md'),
 'fw decisions_index': os.path.join(FW, 'docs', 'decisions_index.md'),
 'fw sw_issues_index': os.path.join(FW, 'docs', 'software_issues_index.md'),
}
S = {k: sz(v) for k, v in files.items()}

# Oversize: any .md > 20 KB outside archives and month files
skip = re.compile(r'(_archive|/decisions/\d{4}-\d{2}\.md|/ingest_log/\d{4}-\d{2}\.md|/sync_log/|/weekly_reports/|/_backup|/_to_delete|/\.git/|/Sources/|/reference/|/drafts/)')
big = []
for root in [LIB] + ([FW] if fw_ok else []):
    for d, _, fs in os.walk(root):
        for f in fs:
            p = os.path.join(d, f)
            if f.endswith('.md') and not skip.search(p.replace('\\', '/')) and (sz(p) or 0) > 20480:
                big.append((os.path.relpath(p, H + '/mnt'), sz(p)))

# Activity, last 7 days (read-only git)
def commits(repo):
    try:
        out = subprocess.run(['git', '--no-optional-locks', '-C', repo, 'log', f'--since={since}', '--oneline'],
                             capture_output=True, text=True, timeout=60).stdout
        return len([l for l in out.splitlines() if l.strip()])
    except Exception: return None
def new_entries(index):
    n = corr = 0
    try:
        for l in open(index, encoding='utf-8'):
            m = re.match(r'\|\s*(D-[A-Z0-9-]+)\s*\|\s*(\d{4}-\d{2}-\d{2})\s*\|\s*([^|]*)', l)
            if m and dt.date.fromisoformat(m[2]) > since:
                n += 1; corr += bool(re.search(r'correct', m[3], re.I))
    except OSError: return None, None
    return n, corr
lib_c = commits(LIB); fw_c = commits(FW) if fw_ok else None
lib_n, lib_corr = new_entries(files['lib decisions_index'])
fw_n, fw_corr = new_entries(files['fw decisions_index']) if fw_ok else (None, None)

row = ('| {d} | {t0} ({t0t}) | {t0m} ({t0mt}) | {cm} ({cmt}) | {st} | {lo} | {fo} | {lt} | {ft} | {li} | {fi} | {nb} | {lc}/{fc} | {ln}/{fn} | {co} |'
       .format(d=today, t0=kb(tier0_cke), t0t=tok(tier0_cke), t0m=kb(tier0_max), t0mt=tok(tier0_max),
               cm=kb(claude_md), cmt=tok(claude_md), st=kb(state), lo=kb(S['lib open_gaps']), fo=kb(S['fw open_gaps']),
               lt=kb(S['lib tombstones']), ft=kb(S['fw tombstones']), li=kb(S['lib decisions_index']), fi=kb(S['fw decisions_index']),
               nb=len(big), lc=lib_c, fc=fw_c, ln=lib_n, fn=fw_n, co=(lib_corr or 0) + (fw_corr or 0)))
HEADER = ('# Weekly context-budget metrics\n\n'
 'One row per weekly run, appended by `measure.py --append` (context_budget.md S9, D-KB-2026-09-28-12). Append-only.\n'
 'Sizes in KB (1 KB = 1024 bytes); tokens are ESTIMATES (bytes / 4), not measured usage. Tier 0 = CHARTER_CORE + role file + CMC STATE.md.\n'
 'Caps/targets: CHARTER_CORE 3 KB, STATE 2 KB, open_gaps 8 KB. Activity columns cover the previous 7 days (lib/fw).\n\n'
 '| Date | Tier 0 CKE | Tier 0 largest role | fw CLAUDE.md | STATE | lib open_gaps | fw open_gaps | lib tomb | fw tomb | lib dec_index | fw dec_index | .md >20 KB | commits | new decisions | corrections |\n'
 '|---|---|---|---|---|---|---|---|---|---|---|---|---|---|---|\n')

print('fw repo reachable:', fw_ok)
print('Tier 0 (CKE): CHARTER_CORE %s + role %s + STATE %s = %s KB (~%s tokens)' % (kb(charter), kb(cke), kb(state), kb(tier0_cke), tok(tier0_cke)))
print('Largest role file: %s KB; fw CLAUDE.md %s KB; fw .claude/agents total %s KB' % (kb(maxrole), kb(claude_md), kb(agents)))
for k, v in S.items(): print(f'{k}: {kb(v)} KB')
print('Over caps:', ', '.join(x for x, b, c in [('CHARTER_CORE', charter, 3072), ('STATE', state, 2048),
      ('lib open_gaps', S['lib open_gaps'], 8192), ('fw open_gaps', S['fw open_gaps'], 8192)] if b and b > c) or 'none')
print('.md over 20 KB (outside archives/month files):', '; '.join(f'{p} {kb(b)} KB' for p, b in big) or 'none')
print(f'Last 7 days: commits lib {lib_c} / fw {fw_c}; new decision entries lib {lib_n} / fw {fw_n}; corrections {(lib_corr or 0)+(fw_corr or 0)}')
if os.path.exists(OUT):
    rows = [l for l in open(OUT, encoding='utf-8') if l.startswith('| 20')]
    if rows: print('Previous row:', rows[-1].strip())
print('This row:  ', row)
if '--append' in sys.argv:
    new = not os.path.exists(OUT)
    with open(OUT, 'a', encoding='utf-8', newline='\n') as f:
        if new: f.write(HEADER)
        f.write(row + '\n')
    print('appended to', OUT)
