---
topic: Mathematics & number theory
pattern: Euclidean algorithm · derived formula
difficulty: beginner
language: C++17
---

# LCM And GCD

<small>**Topic:** Mathematics & number theory · **Pattern:** Euclidean algorithm · derived formula · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given two integers a and b, Your task is to return a list containing their LCM and GCD.

## Core idea

Compute the GCD with Euclid's algorithm, then use `LCM(a,b) = (a / GCD(a,b)) × b`. Divide before multiplying to reduce overflow risk.

## C++17 solution

```cpp
#include <cstdint>
#include <limits>
#include <stdexcept>
#include <utility>

std::int64_t gcdForLcm(std::int64_t a, std::int64_t b) {
    if (a < 0 || b < 0) {
        throw std::invalid_argument("inputs must be non-negative");
    }
    while (b != 0) {
        const std::int64_t remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}

std::int64_t lcmForPair(std::int64_t a, std::int64_t b) {
    if (a < 0 || b < 0) {
        throw std::invalid_argument("inputs must be non-negative");
    }
    if (a == 0 || b == 0) return 0;
    const std::int64_t divisor = gcdForLcm(a, b);
    if (a / divisor > std::numeric_limits<std::int64_t>::max() / b) {
        throw std::overflow_error("LCM does not fit in int64_t");
    }
    return (a / divisor) * b;
}

// The returned pair is {LCM, GCD}, matching the original problem statement.
std::pair<std::int64_t, std::int64_t> calculateLcmAndGcd(
    std::int64_t a, std::int64_t b) {
    return {lcmForPair(a, b), gcdForLcm(a, b)};
}
```

## Complexity

O(log min(a, b)) time · O(1) auxiliary space.

## Correctness intuition

Compute the GCD with Euclid's algorithm, then use `LCM(a,b) = (a / GCD(a,b)) × b`. Divide before multiplying to reduce overflow risk. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

(0, 0), one input zero, equal inputs, coprime inputs, and an LCM near the 64-bit limit.

**Implementation note:** The returned pair keeps the source's order: `{LCM, GCD}`. Inputs must be non-negative and the LCM must fit in int64; overflow is reported.

## Examples

### Example 1
```text
Input: a = 5, b = 10
Output: [10, 5]
Explanation: The pair order is [LCM, GCD].
```

### Example 2
```text
Input: a = 14, b = 8
Output: [56, 2]
```

### Example 3
```text
Input: a = 0, b = 8
Output: [0, 8]
```

## Quick revision

Try to answer these without looking at the solution:

- Why divide before multiplying in the LCM formula?
- Why is the result ordered as LCM first and GCD second?

## Related problems

[GCD of two numbers](../02-mathematics/gcd-of-two-numbers.md) · [LCM of two numbers](../02-mathematics/lcm-of-two-numbers.md)
