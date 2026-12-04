---
topic: Mathematics & number theory
pattern: Closed-form formulas
difficulty: beginner
language: C++17
---

# Difference between sum of the squares of first n natural numbers and square of sum

<small>**Topic:** Mathematics & number theory · **Pattern:** Closed-form formulas · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given n >= 0, calculate the absolute difference between (1 + 2 + … + n)² and (1² + 2² + … + n²). This int64_t implementation supports n up to 77,935.

## Core idea

Use the arithmetic-series formulas for the sum and sum of squares, then subtract. The function enforces a range in which the signed 64-bit result and intermediates fit.

## C++17 solution

```cpp
#include <cstdint>
#include <stdexcept>

std::int64_t differenceOfSums(std::int64_t n) {
    // For this int64_t implementation, both intermediates and the result fit
    // for 0 <= n <= 77,935.
    if (n < 0 || n > 77935) {
        throw std::out_of_range("n must be in the range [0, 77935]");
    }

    const std::int64_t sum = n * (n + 1) / 2;
    const std::int64_t sumOfSquares = n * (n + 1) * (2 * n + 1) / 6;
    return sum * sum - sumOfSquares;
}
```

## Complexity

O(1) time · O(1) auxiliary space.

## Correctness intuition

Use the arithmetic-series formulas for the sum and sum of squares, then subtract. The function enforces a range in which the signed 64-bit result and intermediates fit. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

n = 0, n = 1, small examples such as 3 and 10, and the documented maximum n.

**Implementation note:** The formula grows roughly as n⁴. The upgraded 64-bit implementation explicitly restricts n to 0..77,935; larger values need a wider numeric type.

## Examples

### Example 1
```text
Input: n = 3
Output: 22
Explanation: (1 + 2 + 3)² − (1² + 2² + 3²) = 36 − 14 = 22.
```

### Example 2
```text
Input: n = 10
Output: 2640
```

### Example 3
```text
Supported range: 0 <= n <= 77,935 for this int64_t implementation.
```

## Quick revision

Try to answer these without looking at the solution:

- What are the formulas for Σi and Σi²?
- Why can a constant-time formula still overflow?

## Related problems

[Factorial of a Number](../02-mathematics/factorial-of-a-number.md) · [Find all factorial numbers less than or equal to n](../02-mathematics/find-all-factorial-numbers-less-than-or-equal-to-n.md)
