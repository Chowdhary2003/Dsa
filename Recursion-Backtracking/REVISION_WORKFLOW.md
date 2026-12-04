# Revision workflow

The goal is to move each solution from **recognition** ("I understand the code") to **recall** ("I can derive and implement it without looking"). Use the tracker inside each problem note.

## A focused study session

1. **Read the problem first.** Write down inputs, outputs, constraints, and what the recursive function must return.
2. **Model the state.** Name the parameters that fully describe one subproblem. Identify the base case.
3. **Derive the choices.** Draw a small recursion tree. For backtracking, mark the choose → explore → undo sequence.
4. **Attempt before reading.** Spend a bounded attempt writing the recurrence or pseudocode before opening the saved implementation.
5. **Compare and explain.** Check the saved code, then explain the invariant, pruning rule, and complexity in your own words.
6. **Rebuild from memory.** Close the note and implement from a blank editor. Test boundary cases, not only the sample.

## Spaced revision schedule

| When | What to do | What counts as success |
|---|---|---|
| Day 0 | Understand and implement | Can explain the state, base case, and transitions |
| Day 1 | Recall without reading | Can reconstruct the approach with no hints |
| Day 3 | Re-solve | Correct implementation and complexity explanation |
| Day 7 | Compare a variation | Can identify what changes in the state or choices |
| Day 14 | Timed blank-page solve | Can solve independently under a reasonable time limit |
| Day 30 | Mixed revision | Can recognize the pattern among unrelated problems |

If you need to look at the solution, do not mark the review as mastered. Return to a short interval (usually the next day) and try again.

## What to record after each solve

- **Recall:** independent / needed a hint / read the solution.
- **Bug:** base case, state update, duplicate handling, undo step, pruning, overflow, or complexity.
- **Next action:** the smallest concrete thing to practise next.

## Mastery standard

A problem is mastered when you can (1) state the recursive contract, (2) derive the transitions, (3) implement it without the saved code, (4) justify complexity, and (5) handle at least one edge case or variation. Familiarity from rereading is not mastery.
