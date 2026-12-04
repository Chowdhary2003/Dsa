---
topic: Recursion
pattern: Recursion · ascending output
difficulty: beginner
language: C++17
---

# Print 1 To N Without Loop

<small>**Topic:** Recursion · **Pattern:** Recursion · ascending output · **Level:** Beginner · **Language:** C++17</small>

## Problem

Print numbers from 1 to n without using loops.

## Core idea

Recurse on n−1 before printing n. The recursive calls reach the base case first, then unwind in ascending order.

## C++17 solution

```cpp
#include <ostream>

void printOneToN(int n, std::ostream& out) {
    if (n < 1) return;
    printOneToN(n - 1, out);
    if (n > 1) out << ' ';
    out << n;
}
```

## Complexity

O(n) time · O(n) call-stack space.

## Correctness intuition

Recurse on n−1 before printing n. The recursive calls reach the base case first, then unwind in ascending order. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

n <= 0, n = 1, and a moderate positive n.

**Implementation note:** This is intentionally recursive to meet the problem constraint. For large n, recursion depth can exhaust the call stack; an iterative loop is safer in production.

## Examples

### Example 1
```text
Input: n = 10
Output: 1 2 3 4 5 6 7 8 9 10
```

### Example 2
```text
Input: n = 1
Output: 1
```

### Example 3
```text
Input: n = 0
Output: (no output)
```

## Quick revision

Try to answer these without looking at the solution:

- Why is the recursive call placed before the print statement?
- What is the base case?

## Related problems

[Print N to 1 without loop](../03-recursion/print-n-to-1-without-loop.md) · [Print a name N times](../03-recursion/print-a-name-n-times.md)
