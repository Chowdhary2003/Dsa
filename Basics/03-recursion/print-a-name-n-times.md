---
topic: Recursion
pattern: Recursion · repeated action
difficulty: beginner
language: C++17
---

# Print a name N times

<small>**Topic:** Recursion · **Pattern:** Recursion · repeated action · **Level:** Beginner · **Language:** C++17</small>

## Problem

Print the string GFG exactly n times without using a loop.

## Core idea

Print one occurrence, then recurse with n−1. Stop at n <= 0. This matches the original 'without loop' requirement.

## C++17 solution

```cpp
#include <ostream>

void printGFG(int n, std::ostream& out) {
    if (n <= 0) return;
    out << "GFG";
    if (n > 1) out << ' ';
    printGFG(n - 1, out);
}
```

## Complexity

O(n) time · O(n) call-stack space.

## Correctness intuition

Print one occurrence, then recurse with n−1. Stop at n <= 0. This matches the original 'without loop' requirement. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

n <= 0, n = 1, and multiple repetitions.

**Implementation note:** The source used a `while` loop despite the problem requiring no loop. The upgraded version uses recursion and writes to a supplied stream for testability.

## Examples

### Example 1
```text
Input: n = 5
Output: GFG GFG GFG GFG GFG
```

## Quick revision

Try to answer these without looking at the solution:

- Where should the base case be placed?
- Why is the original loop-based implementation not a valid answer to this prompt?

## Related problems

[Print 1 To N Without Loop](../03-recursion/print-1-to-n-without-loop.md) · [Print N to 1 without loop](../03-recursion/print-n-to-1-without-loop.md)
