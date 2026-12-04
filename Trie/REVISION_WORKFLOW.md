# Revision Workflow

Use spaced retrieval, not passive rereading. The target is to reconstruct the idea and code without looking.

## Schedule

For each problem, revisit it on:

| Review | When | What to do |
|---|---|---|
| R0 | Same day | Understand the invariant; solve with notes available |
| R1 | +1 day | Explain the approach aloud; write the core loop from memory |
| R2 | +3 days | Re-solve without opening the solution |
| R3 | +7 days | Solve a variation or add a boundary test |
| R4 | +14 days | Re-derive complexity and prove the invariant |
| R5 | +30 days | Timed, notes-closed implementation |

If a review fails, mark the reason and schedule a short retry for the next day.

## A 20–30 minute revision session

1. **Recall (3 min):** state the pattern and key invariant without opening the note.
2. **Reconstruct (10–15 min):** write the data structure or algorithm from memory.
3. **Test (5 min):** run normal, boundary, and adversarial cases.
4. **Explain (3 min):** justify time/space complexity and one trade-off.
5. **Log (2 min):** update status, confidence, and next review date.

## Confidence scale

- **0 — Unknown:** cannot explain the problem.
- **1 — Recognize:** understand the solution after reading it.
- **2 — Guided:** can implement with hints.
- **3 — Independent:** can solve without notes and handle edge cases.
- **4 — Transfer:** can adapt the pattern to a new problem and justify trade-offs.

A problem is revision-complete only after reaching confidence 3 or 4 on two separate reviews.

## What to test every time

- Empty input / minimum input.
- Single element or single-character case.
- Repeated values / repeated prefixes.
- Missing edge or absent eligible value.
- Tie-breaking and original-order restoration.
- Invalid input assumptions at the API boundary.
