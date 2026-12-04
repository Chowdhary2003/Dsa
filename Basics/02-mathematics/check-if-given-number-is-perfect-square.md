---
topic: Mathematics & number theory
pattern: Binary search · integer bounds
difficulty: beginner
language: C++17
---

# Check if given number is perfect square

<small>**Topic:** Mathematics & number theory · **Pattern:** Binary search · integer bounds · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given an integer n, determine whether there is an integer r such that r × r = n. Negative numbers are not perfect squares.

## Core idea

Binary-search a candidate root. Compare `mid` with `n / mid` rather than multiplying two potentially large values.

## C++17 solution

```cpp
#include <cstdint>

bool isPerfectSquare(std::int64_t n) {
    if (n < 0) return false;

    std::int64_t left = 0;
    std::int64_t right = n;
    while (left <= right) {
        const std::int64_t mid = left + (right - left) / 2;
        if (mid == 0) return n == 0;

        if (mid == n / mid && n % mid == 0) return true;
        if (mid > n / mid) right = mid - 1;
        else left = mid + 1;
    }
    return false;
}
```

## Complexity

O(log n) time · O(1) auxiliary space.

## Correctness intuition

Binary-search a candidate root. Compare `mid` with `n / mid` rather than multiplying two potentially large values. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Negative values, 0, 1, exact squares, and values immediately around a square.

**Implementation note:** Negative inputs are not perfect squares. Division-based comparison avoids overflow in `mid * mid`.

## Examples

### Example 1
```text
Input  : n = 36
Output : Yes
```

### Example 2
```text
Input : n = 2500
Output : Yes
Explanation: 2500 is a perfect square of 50
```

### Example 3
```text
Input  : n = 8
Output : No
```

### Example 4
```text
Input: n = 0
Output: true
```

### Example 5
```text
Input: n = 15
Output: false
```

## Quick revision

Try to answer these without looking at the solution:

- What is the monotonic property that makes binary search work?
- How does comparing `mid` with `n / mid` avoid overflow?

## Related problems

[Check for Prime Number](../02-mathematics/check-for-prime-number.md) · [Count digits in num](../02-mathematics/count-digits-in-num.md)
