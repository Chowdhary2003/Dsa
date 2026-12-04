---
title: "Sort a stack (recursion)"
topic: "Divide & conquer, sorting & stacks"
tags: ["recursion", "stack", "insert-in-sorted-order", "call-stack"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Sort a stack (recursion)

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Sort a stack using recursion by removing its top element, sorting the remaining stack, and inserting the removed element into its ordered position.

## C++ Implementation

```cpp
/*

Time Complexity: O(N^2) 
Space Complexity: O(N)

*/
void insertTop(stack<int>& s, int topElement){
    if (s.empty() || topElement >= s.top()) { // Note the >= instead of <
        s.push(topElement);
        return;
    }
    int temp = s.top();
    s.pop();
    insertTop(s, topElement);
    s.push(temp);
}

void SortedStack::sort() {
    if (!s.empty()) {
        int topElement = s.top();
        s.pop();
        sort(); // Recursively sort the remaining elements in the stack
        
        // After sorting, insert topElement in the correct position
        insertTop(s, topElement);
    }
}
```

## Learning card

**Pattern:** recursion, stack, insert-in-sorted-order, call-stack

**What to focus on:** Explain the recursive insertion helper and the invariant maintained by the partially sorted stack.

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
