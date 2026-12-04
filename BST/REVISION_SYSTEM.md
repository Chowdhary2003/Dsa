# Revision System

Use active recall: close the note, reconstruct the approach, then compare with the stored solution. Reading a solution repeatedly is not the same as retrieving it from memory.

## Review intervals

| Review | When | Goal |
|---|---|---|
| D1 | 1 day after solving | Recall the invariant and core steps |
| D3 | 3 days | Re-solve without looking |
| D7 | 7 days | Explain complexity and edge cases |
| D14 | 14 days | Solve a variation or compare another approach |
| D30 | 30 days | Timed, blank-editor reconstruction |

These are a practical default schedule, not a fixed scientific prescription. Move a review earlier when recall is weak.

## Confidence scale

- **1 — No recall:** cannot start without the solution. Review tomorrow.
- **2 — Fragile:** remembers the idea but misses conditions or implementation details.
- **3 — Working:** can solve with a hint or after a slow start.
- **4 — Strong:** solves independently and handles common edge cases.
- **5 — Fluent:** can derive, implement, analyze, and explain a variation.

## Status values

Use `Not started`, `Attempted`, `Solved`, `Needs review`, or `Mastered` in `REVISION_TRACKER.csv`. Update `last_reviewed`, `next_review`, `confidence_1_to_5`, and `attempts` after each session.

## A productive 15-minute review

1. **2 min:** write the invariant from memory.
2. **8 min:** implement or outline the algorithm without opening the solution.
3. **3 min:** test edge cases and state complexity.
4. **2 min:** record one mistake or insight.
