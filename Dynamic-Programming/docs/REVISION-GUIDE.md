# Revision System

## A repeatable review cycle

Use active recall first. Open a problem note only after trying to reconstruct the idea from memory.

| Review | Goal | What to do |
|---|---|---|
| Same day | Understand | Derive the state, recurrence, base cases, and complexity. |
| Day 1 | Recall | Write the recurrence and one key edge case without looking. |
| Day 3 | Rebuild | Re-code the solution from a blank file. |
| Day 7 | Transfer | Solve a modified input or explain a related pattern. |
| Day 14 | Retain | Re-derive the transition and compare with the reference. |
| Day 30 | Maintain | Timed implementation plus a short verbal explanation. |

## The 5-minute problem card

For every problem, be able to answer:

- **Recognition:** What clue suggests this pattern?
- **State:** What does `dp[...]` mean?
- **Transition:** What are the choices and why are they complete?
- **Base case:** What smallest state is known?
- **Order:** Why are dependencies ready when used?
- **Complexity:** What are the number of states and work per state?
- **Optimization:** Can the memory be compressed without changing dependencies?
- **Trap:** What edge case or loop-direction mistake is easy to miss?

## Confidence scale

- `0 — unseen`: Have not studied it.
- `1 — recognized`: Can name the pattern after seeing the prompt.
- `2 — explained`: Can derive the recurrence with notes.
- `3 — independent`: Can solve it without notes.
- `4 — transferable`: Can solve a variation and explain correctness.

Track confidence in `PROGRESS.md`. Revisit a problem when confidence is below 3 or when a scheduled review is due.

## Weekly revision session

1. Pick one family from `DP-PATTERNS.md`.
2. Re-derive two problems from memory, not by reading the source code first.
3. Compare state definition, transitions, and complexity with the notes.
4. Record one mistake and one reusable insight.
5. Revisit the mistake in the next session.
