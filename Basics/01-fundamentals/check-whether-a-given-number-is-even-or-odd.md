---
topic: Fundamentals
pattern: Parity
difficulty: beginner
language: C++17
---

# Check whether a given number is even or odd

<small>**Topic:** Fundamentals · **Pattern:** Parity · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number n, check whether it is even or odd. Return true for even and false for odd.

## Core idea

A number is even exactly when its remainder after division by 2 is zero. The modulo expression is clearer than relying on bit-level tricks.

## C++17 solution

```cpp
constexpr bool isEven(int n) noexcept {
    return n % 2 == 0;
}
```

## Complexity

O(1) time · O(1) auxiliary space.

## Correctness intuition

A number is even exactly when its remainder after division by 2 is zero. The modulo expression is clearer than relying on bit-level tricks. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, negative values, and the largest/smallest values of the chosen integer type.

**Implementation note:** Use `% 2 == 0` for readability; it works for negative integers as well.

## Examples

### Example 1
```text
Input: n = 15
Output: false
Explanation: 15 % 2 = 1, so 15 is odd .
```

### Example 2
```text
Input: n = 44
Output: true
Explanation: 44 % 2 = 0, so 44 is even.
```

## Quick revision

Try to answer these without looking at the solution:

- What condition identifies an even integer?
- Does the check also work for negative odd numbers?

## Related problems

[Count Odd and Even](../04-arrays-and-matrices/count-odd-and-even.md)
