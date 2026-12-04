# Revision Workflow

A revision session should test retrieval, not rereading.

## Spaced-repetition schedule

After a successful first solve, schedule reviews at these intervals. Reset to Day 0 when you cannot reconstruct the core invariant or repeatedly make the same implementation mistake.

| Review | Target interval | What to do |
|---|---:|---|
| R0 | Same day | Solve once; write the invariant from memory |
| R1 | +1 day | Reconstruct the approach and code skeleton |
| R2 | +3 days | Solve without opening the note |
| R3 | +7 days | Explain complexity and edge cases aloud |
| R4 | +14 days | Solve a variation or a related problem |
| R5 | +30 days | Final retention check |

Intervals are a suggested starting point, not a rigid rule. Shorten them when recall is weak.

## 25-minute revision block

1. **2 min — Pattern recall:** identify the technique from the title/problem statement.
2. **5 min — Invariant recall:** write what the window/deque/map guarantees.
3. **10 min — Implementation:** code the core logic without looking.
4. **5 min — Adversarial tests:** empty input, minimum/maximum window, duplicates, all-equal values, and boundary k.
5. **3 min — Log:** score recall, record the exact gap, set the next date.

## Recall scoring

- **0 — Not recalled:** needed to read the solution or could not explain the idea.
- **1 — Partial:** recognized the pattern but needed hints or missed an edge case.
- **2 — Independent:** derived, implemented, and explained it without notes.

A score of 0 or 1 means schedule an earlier retry. A score of 2 earns the next interval.

## How to revise a code note

Read in this order: problem → recognition cue → invariant → worked example → active-recall prompts. Reveal the implementation only after attempting to reconstruct it. Update the revision log immediately after the attempt.
