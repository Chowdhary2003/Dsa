# Revision System

The goal is retrieval, not rereading. Each review should begin with the note closed.

## Review schedule

| Review | When | Task |
|---|---|---|
| R0 | Same day | Understand the problem, derive the invariant and implement once. |
| R1 | +1 day | Explain the approach and complexity without looking. |
| R2 | +3 days | Re-code the core algorithm from a blank page. |
| R3 | +7 days | Solve again and test a boundary case you missed before. |
| R4 | +14 days | Compare with a related pattern and explain the trade-off. |
| R5 | +30 days | Perform a timed, unaided recall. |

## What counts as mastered?

A problem is mastered when you can:

1. State the pattern and its invariant in plain language.
2. Implement the solution without copying the original code.
3. Explain why each pointer update is safe.
4. State time and auxiliary-space complexity accurately.
5. Pass empty, single-node, boundary and adversarial test cases relevant to the prompt.

## How to handle a failed review

- **Forgot the idea:** Re-read the problem statement and derive the pattern; do not immediately copy the code.
- **Knew the idea but made pointer mistakes:** Draw the list and annotate every pointer before each mutation.
- **Passed examples but failed edge cases:** Add the failing case to the problem note and repeat the next day.
- **Could not explain complexity:** Count node visits and auxiliary storage separately.

## Keep revision small

Review 3–5 problems per session. Mix different patterns (for example, one cycle problem, one reversal problem and one DLL problem) instead of completing a long block of nearly identical questions. Use [Revision Cards](REVISION-CARDS.md) for prompts and [Progress Tracker](PROGRESS.md) to record completion.
