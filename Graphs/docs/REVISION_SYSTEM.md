# Revision System

The goal is to retrieve the idea and rebuild the solution, not merely reread the code.

## One revision session

For each selected note, do these steps in order:

1. **Name the pattern** without reading the note title. Identify the input model and constraints.
2. **State the invariant** in one or two sentences (for example, “the queue contains discovered cells in nondecreasing distance order”).
3. **Reconstruct the algorithm** on paper or in a blank editor before looking at the implementation.
4. **Trace one normal case and two edge cases.** Include disconnected input, empty/minimal input, cycles, duplicate identifiers, or weight constraints when relevant.
5. **State time and auxiliary space** from the implementation, not from memory of a platform label.
6. **Compare and correct.** Record the single mistake most likely to recur.

## Suggested spacing

Use this as a starting rhythm, then shorten the interval for concepts you repeatedly miss:

| Pass | When | What to do |
|---|---|---|
| 1 | Same day | Understand the model and trace the code |
| 2 | Next day | Explain the idea from memory; no code lookup |
| 3 | 3 days later | Rebuild the implementation |
| 4 | 7 days later | Solve a related problem with changed constraints |
| 5 | 14 days later | Mixed recall: choose the algorithm without seeing the title |
| 6 | 30 days later | Timed implementation and complexity review |

## What “learned” means

A note is learned only when you can:

- Recognize the pattern from the problem statement.
- Explain why the algorithm is correct and when it does not apply.
- Reproduce the core implementation without copying.
- State complexity and its assumptions.
- Handle at least two meaningful edge cases.

## How to use the note checkboxes

Each problem note has four revision checks. Tick them only after performing the action. For a stronger signal, add a date and a short “mistake to avoid” line beneath the checkboxes.

## Weekly mixed review

Choose 5–8 notes from different sections. Mix traversal, topological sort, shortest paths, and DSU so that you must select the algorithm rather than follow a chapter’s theme. End by implementing one solution without opening the repository.
