# Revision System

Use spaced retrieval rather than rereading the solution. Keep dates in each problem's revision log.

## Suggested schedule

| Review | When | What to do | Pass condition |
|---|---:|---|---|
| R0 | Same session | Solve and write the key invariant | Working solution without copying |
| R1 | +1 day | Recreate the recurrence/queue/stack from memory | Explain the core idea in under 2 minutes |
| R2 | +3 days | Code from a blank editor | Correct base cases and edge cases |
| R3 | +7 days | Solve a variation or trace a tricky case | No hint needed |
| R4 | +14 days | Explain correctness and complexity aloud | Reasoning is complete, not memorized |
| R5 | +30 days | Timed re-solve | Independent and correct |

If you fail a recall, review the exact mistake, solve again after a short gap, and restart the interval for that problem.

## What to recall by pattern

- **DFS traversal:** visit order, base case, and iterative stack invariant.
- **BFS/view:** queue contents, level boundary, coordinate convention, and tie-break rule.
- **Postorder aggregation:** returned value versus global answer; nodes versus edges.
- **Construction:** where the root is in the traversal and how the other traversal partitions the range.
- **Pointer rewiring:** save original pointers before overwriting them; state the resulting pointer invariant.
- **Morris traversal:** thread creation, thread removal, and restoration of the original tree.
- **Greedy/tree states:** meaning of every returned state and why the local decision is safe.

## Revision session template

```text
Date:
Problem:
Recall score: 0 / 1 / 2 / 3
Could I state the invariant without help?
Could I code without viewing the solution?
Bug or confusion found:
Next review date:
```

## Scoring

- **0 — Forgot:** could not recall the approach.
- **1 — Partial:** remembered the pattern but missed critical cases.
- **2 — Almost:** correct approach; needed one small hint or fixed a bug.
- **3 — Independent:** correct solution, explanation, and complexity without help.

Only move a problem to long-term maintenance after scoring 3 twice on separate spaced reviews.
