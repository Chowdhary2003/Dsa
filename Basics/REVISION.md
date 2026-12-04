# Revision system

Use spaced retrieval rather than rereading the same note repeatedly. The schedule is a practical default; move a review earlier when recall is weak.

## Review intervals

| Review | When | Required task |
|---|---:|---|
| R0 | Same day | Solve once with the explanation available; then close it and summarize the pattern. |
| R1 | +1 day | Rebuild the solution from memory without opening the note. |
| R2 | +3 days | Solve again and add one edge case not shown in the examples. |
| R3 | +7 days | Explain correctness and complexity aloud, then code from scratch. |
| R4 | +14 days | Solve a related problem or change one constraint. |
| R5 | +30 days | Do a timed recall attempt; mark as retained only if you can explain and implement it. |

## What counts as revised

A problem is **not** revised merely because you reread the code. Mark a review complete only when you can:

- State the key pattern and invariant without looking.
- Implement the core solution without copying.
- Explain time and auxiliary-space complexity.
- Identify at least two edge cases and any overflow/input contract.

## When recall fails

1. Reopen only the relevant section (core idea, code, or edge cases).
2. Close the note and reimplement the solution.
3. Move the next review to the following day.
4. Record the failure briefly in `PROGRESS.md` so the same mistake is visible next time.

## Suggested weekly cycle

- **New learning:** 3–5 new notes, depending on how confidently you can solve them.
- **Daily revision:** Complete due reviews before adding many new problems.
- **Weekly consolidation:** Pick one problem from each topic studied and solve it without notes.
- **Monthly audit:** Revisit every item marked retained and downgrade anything you cannot reproduce.
