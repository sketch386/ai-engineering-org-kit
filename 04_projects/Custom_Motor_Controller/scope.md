# Project Scope — Custom Motor Controller

## Target
Owner-submitted custom motor controller hardware design (schematic, netlist, BOM),
submitted for independent design review under the Independent Design Reviewer's
org-wide hardware-design review scope (Owner-authorized 2026-08-27).

## Relationship to Berkeley Humanoid Lite
Candidate for eventual BHL actuator use — Owner has flagged this as a live
possibility, not a decision. Per `04_projects/Berkeley_Humanoid_Lite/scope.md`'s
written decision (2026-08-27), adopting any specific custom design into the
actual BHL build is a separate decision made per-design after review (Chief
Engineer + Owner). This review does not itself authorize replacing BHL's
official motor controllers.

## In scope (this review)
- schematic correctness, component selection, derating
- netlist/BOM cross-check
- power/signal integrity, grounding, EMI/EMC considerations
- protection, fault behavior, thermal, margins
- interfaces relevant to firmware and motor-control integration

## Out of scope until written decision
- adopting this design into the BHL build
- PCB layout review (no layout files submitted yet — design/netlist/schematic/BOM only)

## Design package
- Location: `04_projects/Custom_Motor_Controller/design/incoming/` (Owner to place
  schematic PDF, netlist, BOM here)
- Status as of 2026-08-30: awaiting file delivery

## Design corrections (Owner-supplied, Tier 1)
- Schematic note referencing "R4" is incorrect; correct reference is R5. Apply this
  correction when reading the schematic; flag explicitly to all reviewing roles.
