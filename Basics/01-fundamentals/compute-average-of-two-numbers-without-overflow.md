---
topic: Fundamentals
pattern: Overflow-safe arithmetic
difficulty: beginner
language: C++17
---

# Compute average of two numbers without overflow

<small>**Topic:** Fundamentals · **Pattern:** Overflow-safe arithmetic · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given two numbers A and B such that 0 <= A <= B <= 2³¹ − 1, compute their arithmetic mean (A + B) / 2 without overflowing the integer sum. The result may contain a fractional part.

## Core idea

Convert each operand to floating point before adding halves. This avoids overflowing the integer sum and preserves a fractional result.

## C++17 solution

```cpp
double average(int a, int b) noexcept {
    // Convert before adding so the integer sum cannot overflow.
    return static_cast<double>(a) / 2.0 + static_cast<double>(b) / 2.0;
}
```

## Complexity

O(1) time · O(1) auxiliary space.

## Correctness intuition

Convert each operand to floating point before adding halves. This avoids overflowing the integer sum and preserves a fractional result. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Equal values, values near INT32_MAX, and averages ending in .5.

**Implementation note:** The source returned `int` even though its examples require `.5`; the upgraded function returns `double`. The stated non-negative 32-bit input constraints are preserved.

## Examples

### Example 1
```text
Input: A = 1000000000, B = 2000000000
Output: 1500000000.0
```

### Example 2
```text
Input: A = 2000000000, B = 2000000001
Output: 2000000000.5
```

## Quick revision

Try to answer these without looking at the solution:

- Why can `(A + B) / 2` overflow?
- Why should conversion happen before adding?

## Related problems

[Average of an array](../04-arrays-and-matrices/average-of-an-array.md)
