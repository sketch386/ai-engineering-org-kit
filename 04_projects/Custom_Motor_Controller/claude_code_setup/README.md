# Setting up Claude Code for the Custom Motor Controller firmware

This folder is a starter kit for running Claude Code (Anthropic's CLI coding agent) locally on
your Windows machine against the new firmware repository. This is separate from this Cowork
session/HumanoidSkillLibrary — Claude Code runs against your actual firmware git repo and can
build/flash/debug real hardware, which this cloud session cannot do.

## 1. Install Claude Code on Windows
In PowerShell:
    irm https://claude.ai/install.ps1 | iex
Then verify:
    claude --version
Installing Git for Windows is recommended if you don't already have it (you do, per your
STM32CubeIDE workspace) — it gives Claude Code a Bash-compatible shell, which plays nicer with
typical embedded build tooling than raw PowerShell.

## 2. Create the firmware repo and start Claude Code
    mkdir custom-motor-controller-fw
    cd custom-motor-controller-fw
    git init
    claude
On first run it opens your browser to log in with your Claude account (Pro/Max/Team). Approve
and return to the terminal.

## 3. Drop in the project context files
Copy this whole `claude_code_setup` folder's contents into the new repo root:
- `CLAUDE.md` -> repo root (Claude Code reads this automatically every session)
- `agents/embedded-firmware-engineer.md` and `agents/motor-controls-engineer.md` ->
  `.claude/agents/` in the repo (Claude Code's subagent mechanism — this is the same
  Embedded Firmware Engineer / Motor Controls Engineer mandate split already used in this
  project's knowledge base, adapted into Claude Code's subagent format)
- Also copy `firmware_design_kickoff.md` (one level up, in the Custom_Motor_Controller project
  folder) into a `docs/` folder in the new repo — CLAUDE.md and both subagents reference it
  directly.

Once in the repo, you can invoke either persona by name, e.g.:
    @embedded-firmware-engineer set up the FDCAN1 and GPIO peripheral init to match the pin
    mapping in docs/firmware_design_kickoff.md
    @motor-controls-engineer design the current control loop structure per section 4/5 of
    docs/firmware_design_kickoff.md
You're one person switching hats, not two people — invoke whichever mandate fits the task, and
Claude Code will stay inside that role's boundaries (e.g. the firmware engineer won't write your
FOC math, the controls engineer won't rewrite your PWM init).

Optional: run `/init` inside the repo once you have some actual source files — it will offer to
extend CLAUDE.md based on what it finds, on top of what's already there.

## 4. Guard the flashing step
Flashing real hardware is a side-effecting action worth gating deliberately rather than letting
it run unattended. Claude Code supports permission rules and hooks in `.claude/settings.json` at
the repo root — the shape below is illustrative; check `/hooks` and `/permissions` inside Claude
Code, or the current docs at code.claude.com/docs, for the exact schema before relying on it:

    {
      "permissions": [
        { "tool": "Bash", "pattern": "STM32CubeProgrammer.*--download", "mode": "alwaysAllow" },
        { "tool": "Bash", "pattern": "rm|dd|mkfs", "mode": "deny" }
      ]
    }

A simpler and very reliable alternative: just don't grant blanket auto-approval for Bash, and
approve the flash command by hand each time until you're comfortable with the workflow.

## 5. Day-to-day habits worth adopting
- Always have Claude Code run the build after a change and report warnings, not just errors.
- For timing-critical code (PWM, current-sense, commutation), flash and test on the real board
  via the STLINK-V3SET rather than trusting a clean compile alone.
- Run `/clear` between unrelated tasks (e.g. switching from CAN driver work to control-loop
  tuning) so context from one doesn't bleed into the other.
- Use plan mode (Shift+Tab) to have Claude Code explore/propose before it edits, especially for
  the open architecture decisions listed in `docs/firmware_design_kickoff.md` section 5 — those
  are real design calls, not mechanical edits.

## Division of labor
- **This Cowork session (Chief Knowledge Engineer):** owns the knowledge base, evidence
  discipline, decision/gap tracking, and cross-referencing hardware sources. Does not write
  firmware code.
- **Local Claude Code (Embedded Firmware Engineer / Motor Controls Engineer subagents):** owns
  the actual code, build, flash, and hardware-in-the-loop debug loop.
- Bring anything Claude Code gets stuck on that needs new evidence (a datasheet lookup, a
  schematic trace, an external reference) back to this session rather than letting either
  subagent guess — both are configured above to say so explicitly when that happens.

### Knowledge sync (added 2026-09-11)
`decisions.md`/`open_gaps.md` in this repo and in the firmware repo's own `docs/` are two
separate, independently-append-only logs, not mirrors of each other — see
`../../../02_standards/knowledge_sync.md` (relative to this file) for the full ownership map and
the `D-KB-`/`D-FW-` ID-namespacing convention adopted after the two logs collided on the same ID.
In short: firmware-implementation decisions belong in the firmware repo's `docs/decisions/` (index `docs/decisions_index.md`);
pre-implementation/cross-source knowledge-base decisions belong here. If you (or Claude Code)
make a decision the other side needs to know about, say so back to the Owner and get a one-line
cross-reference added to the other file — never a duplicate full entry.

Sources (Claude Code documentation, current as of this setup pass):
- https://code.claude.com/docs/en/setup
- https://code.claude.com/docs/en/quickstart
- https://code.claude.com/docs/en/best-practices
- https://code.claude.com/docs/en/sub-agents
- https://code.claude.com/docs/en/debug-your-config
