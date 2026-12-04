---
title: "Tower of Hanoi"
topic: "Recursion fundamentals"
tags: ["recursion", "multiple-recursive-calls", "recurrence", "classic-problem"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Tower of Hanoi

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Print the sequence of moves required to transfer N disks from the source rod to the destination rod using an auxiliary rod, and return the number of moves.

## C++ Implementation

```cpp
long long toh(int N, int from, int to, int aux) {
    // If there is only one disk, move it from 'from' to 'to'
    if (N == 1) {
        cout << "move disk 1 from rod " << from << " to rod " << to << endl;
        return 1;
    }
    // Move N-1 disks from 'from' to 'aux'
    long long moves = toh(N - 1, from, aux, to);
    // Move the Nth disk from 'from' to 'to'
    cout << "move disk " << N << " from rod " << from << " to rod " << to << endl;
    // Move the N-1 disks from 'aux' to 'to'
    moves += toh(N - 1, aux, to, from);
    return moves + 1; // Total moves are 2^(N-1) - 1
}
```

## Learning card

**Pattern:** recursion, multiple-recursive-calls, recurrence, classic-problem

**What to focus on:** Explain the three-step move: transfer n-1, move the largest disk, transfer n-1 again.

**Active recall — answer before opening the implementation:**
- [ ] State the recursive function's purpose and the meaning of every parameter.
- [ ] Write the base case and explain why it is correct.
- [ ] List the choices/transitions and show how each call makes progress.
- [ ] Identify state that must be restored after a recursive call, if applicable.
- [ ] Derive time and auxiliary-space complexity; separate output storage from working space.
- [ ] Reimplement the solution from memory and dry-run at least one edge case.

## Revision tracker

- [ ] Day 0 — Understand the pattern and implement once.
- [ ] Day 1 — Reconstruct the approach without notes.
- [ ] Day 3 — Re-solve without hints and explain complexity.
- [ ] Day 7 — Solve a variation or explain a closely related problem.
- [ ] Day 14 — Timed re-solve from a blank editor.
- [ ] Day 30 — Mixed revision; compare with related patterns.

**Review status:** Not reviewed yet. Update the front matter after validating the explanation and implementation.
