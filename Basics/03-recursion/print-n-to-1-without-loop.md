---
topic: Recursion
pattern: Recursion · descending output
difficulty: beginner
language: C++17
---

# Print N to 1 without loop

<small>**Topic:** Recursion · **Pattern:** Recursion · descending output · **Level:** Beginner · **Language:** C++17</small>

## Problem

Print numbers from N down to 1, separated by spaces, without using loops.

## Core idea

Print n immediately, then recurse with n−1. The output occurs while descending through the calls, so it appears in descending order.

## C++17 solution

```cpp
#include <ostream>

void printNToOne(int n, std::ostream& out) {
    if (n < 1) return;
    out << n;
    if (n > 1) out << ' ';
    printNToOne(n - 1, out);
}
```

## Complexity

O(n) time · O(n) call-stack space.

## Correctness intuition

Print n immediately, then recurse with n−1. The output occurs while descending through the calls, so it appears in descending order. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

n <= 0, n = 1, and a moderate positive n.

**Implementation note:** The recursion depth is linear. Use an iterative implementation when n can be large or the stack size is constrained.

## Examples

### Example 1
```text
Input:
N = 10
Output: 10 9 8 7 6 5 4 3 2 1
```

## Quick revision

Try to answer these without looking at the solution:

- What changes compared with printing 1 to n?
- Why does the order of print and recursive call matter?

## Related problems

[Print 1 To N Without Loop](../03-recursion/print-1-to-n-without-loop.md) · [Print a name N times](../03-recursion/print-a-name-n-times.md)
