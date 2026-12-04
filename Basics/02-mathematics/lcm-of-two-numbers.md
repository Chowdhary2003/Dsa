---
topic: Mathematics & number theory
pattern: GCD · overflow-safe multiplication
difficulty: beginner
language: C++17
---

# LCM of two numbers

<small>**Topic:** Mathematics & number theory · **Pattern:** GCD · overflow-safe multiplication · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given two positive integers a and b. Find the Least Common Multiple (LCM) of a and b.
LCM of two numbers is the smallest number which can be divided by both numbers.

## Core idea

Use the relationship `LCM(a,b) = (a / GCD(a,b)) × b`. The LCM is zero if either input is zero.

## C++17 solution

```cpp
#include <cstdint>
#include <limits>
#include <stdexcept>

std::int64_t gcdForLcmOnly(std::int64_t a, std::int64_t b) {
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

std::int64_t lcm(std::int64_t a, std::int64_t b) {
    if (a < 0 || b < 0) {
        throw std::invalid_argument("inputs must be non-negative");
    }
    if (a == 0 || b == 0) return 0;

    const std::int64_t divisor = gcdForLcmOnly(a, b);
    if (a / divisor > std::numeric_limits<std::int64_t>::max() / b) {
        throw std::overflow_error("LCM does not fit in int64_t");
    }
    return (a / divisor) * b;
}
```

## Complexity

O(log min(a, b)) time · O(1) auxiliary space.

## Correctness intuition

Use the relationship `LCM(a,b) = (a / GCD(a,b)) × b`. The LCM is zero if either input is zero. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Zero inputs, equal values, coprime values, and an LCM too large for int64.

**Implementation note:** The original divided by GCD without handling (0,0) and did not check multiplication overflow. The upgraded version validates inputs and checks the product.

## Examples

### Example 1
```text
Input: a = 10, b = 5
Output: 10
```

### Example 2
```text
Input: a = 5, b = 11
Output: 55
```

### Example 3
```text
Input: a = 0, b = 9
Output: 0
```

## Quick revision

Try to answer these without looking at the solution:

- What is the relationship between GCD and LCM?
- Why must zero be handled before dividing by the GCD?

## Related problems

[GCD of two numbers](../02-mathematics/gcd-of-two-numbers.md) · [LCM And GCD](../02-mathematics/lcm-and-gcd.md)
