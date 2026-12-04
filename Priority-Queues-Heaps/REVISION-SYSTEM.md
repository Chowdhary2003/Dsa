# Revision System

Use retrieval practice with increasing gaps. The schedule is a default, not a rigid rule.

| Review | Target | What to do |
|---|---|---|
| R0 | Same session | Re-solve or reconstruct the invariant after studying |
| R1 | Next day | Answer the active-recall question with notes closed |
| R2 | 3 days later | Implement the core pattern from a blank file |
| R3 | 7 days later | Solve a variation or a new edge-case-heavy test |
| R4 | 14 days later | Explain correctness and complexity without notes |
| R5 | 30 days later | Timed re-solve; mark as stable or return to R1 |

## How to grade recall

- **0 — Forgot:** Could not state the pattern.
- **1 — Recognition only:** Understood the answer after seeing it.
- **2 — Partial recall:** Knew the data structure but missed the invariant or edge cases.
- **3 — Independent:** Reconstructed the approach and complexity unaided.
- **4 — Transfer:** Solved a variation and explained why the pattern still applies.

A score of 0–2 means shorten the next interval. A score of 3–4 means continue the schedule.

## Keep revision active

For each problem, write down:
1. the trigger that tells you to use this pattern;
2. the invariant;
3. why the heap is min or max;
4. time and auxiliary-space complexity;
5. one edge case that would break a careless implementation.

Use `PROGRESS.md` to record dates and scores. Avoid marking a problem complete merely because you read the solution.
