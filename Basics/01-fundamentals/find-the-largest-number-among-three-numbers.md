---
topic: Fundamentals
pattern: Comparisons
difficulty: beginner
language: C++17
---

# Find the Largest Number Among Three Numbers

<small>**Topic:** Fundamentals · **Pattern:** Comparisons · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given three integers, the task is to find the largest number among them.

## Core idea

Use the standard maximum operation over the three values. It handles ties without extra branches.

## C++17 solution

```cpp
#include <algorithm>
#include <initializer_list>

int largestOfThree(int a, int b, int c) {
    return std::max({a, b, c});
}
```

## Complexity

O(1) time · O(1) auxiliary space.

## Correctness intuition

Use the standard maximum operation over the three values. It handles ties without extra branches. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

All values equal, two-way ties, all-negative values, and integer limits.

**Implementation note:** The original first example had an explanation that did not match its input; the corrected example is retained below.

## Examples

### Example 1
```text
Input: a = 10, b = 22, c = 19
Output: 22
Explanation: 22 is greater than both 10 and 19.
```

### Example 2
```text
Input: a = 12, b = 7, c = 9
Output: 12
Explanation: 12 is the largest value.
```

## Quick revision

Try to answer these without looking at the solution:

- How would you solve this using only if/else statements?
- What happens when two or three values tie?

## Related problems

[Check whether a given number is even or odd](../01-fundamentals/check-whether-a-given-number-is-even-or-odd.md)
