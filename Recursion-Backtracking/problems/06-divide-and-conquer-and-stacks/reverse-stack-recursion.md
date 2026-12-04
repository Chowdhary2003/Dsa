---
title: "Reverse a stack (recursion)"
topic: "Divide & conquer, sorting & stacks"
tags: ["recursion", "stack", "insert-at-bottom", "call-stack"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Reverse a stack (recursion)

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Reverse a stack using recursion without using an auxiliary stack. The helper recursively inserts an element at the bottom of the stack.

## C++ Implementation

```cpp
/*

Time Complexity: O(N^2) 
Space Complexity: O(N)

*/
// Helper function to insert an element at the bottom of the stack
void insertStack(stack<int> &stack, int num) {
    if (stack.empty()) {
        stack.push(num);
        return;
    }

    // Remove the top element
    int temp = stack.top();
    stack.pop();

    // Recursively insert the element at the bottom
    insertStack(stack, num);

    // Push the removed top element back onto the stack
    stack.push(temp);
}

// Function to reverse the stack using recursion
void Reverse(stack<int> &St) {
    if (St.size() <= 1)
        return;
    
    // Remove the top element
    int top = St.top();
    St.pop();
    
    // Recursively reverse the remaining stack
    Reverse(St);
    
    // Insert the top element at the bottom of the reversed stack
    insertStack(St, top);
}
```

## Learning card

**Pattern:** recursion, stack, insert-at-bottom, call-stack

**What to focus on:** Explain how removing the top element, reversing the rest, and inserting at the bottom reverses order.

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
