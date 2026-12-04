# Revision System

Use spaced repetition to keep the patterns available without rereading every solution.

## Recommended intervals

| Review | When | What to do |
|---|---|---|
| R0 | Same day | Rebuild the code after studying |
| R1 | 1 day later | State the pattern and invariant; code the core loop |
| R2 | 3 days later | Solve without opening the note |
| R3 | 7 days later | Explain the correctness argument and edge cases |
| R4 | 14 days later | Solve a variant or compare with a neighbouring pattern |
| R5 | 30 days later | Timed reconstruction from a blank file |

## Mark a problem as mastered only when

- [ ] I can identify the pattern from the problem statement.
- [ ] I can state the greedy choice in one sentence.
- [ ] I can state the invariant or exchange argument.
- [ ] I can implement the solution without looking.
- [ ] I know the time and auxiliary-space complexity.
- [ ] I can explain at least three edge cases.
- [ ] I can identify when this pattern would fail.

## Review priority

- **Red — Relearn:** Could not identify the pattern or explain why it works.
- **Amber — Rebuild:** Understood the idea but needed help with implementation or edge cases.
- **Green — Retain:** Rebuilt and explained it independently.

Keep the status in the problem's checklist or in your own tracker. Do not mark a note green after merely reading it.

## Weekly checkpoint

At the end of each week, choose:
1. one activity/interval problem;
2. one reachability or scheduling problem;
3. one resource-allocation problem;
4. one problem from memory at random.

For each, write the pattern, invariant, complexity, and one failure mode before coding.
