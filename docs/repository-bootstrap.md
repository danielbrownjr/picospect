# Native GitHub metadata plan

Create milestones M0 - Feasibility, M1 - Baseline, M2 - Display, M3 - Diagnostics, M4 - Capture, M5 - Instrumentation, M6 - Host tools, M7 - Qualification, M8 - Release prep. Descriptions are the corresponding exit criteria in roadmap.md. Associate issues #1–#9 respectively after verifying their titles. No due dates.

| Label | Color |
| --- | --- |
| priority:P0 | B60205 |
| priority:P1 | D93F0B |
| priority:P2 | 0E8A16 |
| type:research | 5319E7 |
| type:qualification | 1D76DB |
| area:hardware | 006B75 |
| area:transport | 0052CC |
| area:display | C5DEF5 |
| area:storage | BFDADC |
| area:host | 1D76DB |
| area:docs | 0075CA |
| area:build | FBCA04 |
| safety | B60205 |

Issue assignments: #1 research, hardware, build, P0; #2 P0, transport, build; #3 P1, display; #4 P1, transport; #5 P1, transport, storage, safety; #6 P2, hardware, safety; #7 P2, host; #8 qualification, safety; #9 docs, build. Use exact full label names from table.

Reuse matching existing metadata, preserve defaults, report conflicts, verify readback. Do not alter permissions or repository settings. Reserve version tags for explicitly approved qualified candidates; no release or tag during this bootstrap.
