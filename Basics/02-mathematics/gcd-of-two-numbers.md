---
topic: Mathematics & number theory
pattern: Euclidean algorithm
difficulty: beginner
language: C++17
---

# GCD of two numbers

<small>**Topic:** Mathematics & number theory · **Pattern:** Euclidean algorithm · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given two positive integers a and b, the task is to find the GCD of the two numbers.

## Core idea

Replace `(a, b)` with `(b, a % b)` until the second value becomes zero. The first value is then the greatest common divisor.

## C++17 solution

```cpp
#include <cstdint>
#include <stdexcept>

std::int64_t gcdNonNegative(std::int64_t a, std::int64_t b) {
    if (a < 0 || b < 0) {
        throw std::invalid_argument("GCD inputs must be non-negative");
    }
    while (b != 0) {
        const std::int64_t remainder = a % b;
        a = b;
        b = remainder;
    }
    return a;
}
```

## Complexity

O(log min(a, b)) time · O(1) iterative auxiliary space.

## Correctness intuition

Replace `(a, b)` with `(b, a % b)` until the second value becomes zero. The first value is then the greatest common divisor. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Equal inputs, one input equal to zero, coprime values, and one value dividing the other.

**Implementation note:** The implementation accepts non-negative 64-bit inputs. The pair (0, 0) returns 0 by convention.

## Examples

### Example 1
```text
Input: a = 20, b = 28
Output: 4
```

### Example 2
```text
Input: a = 60, b = 36
Output: 12
```

### Example 3
```text
Input: a = 0, b = 18
Output: 18
```

## Quick revision

Try to answer these without looking at the solution:

- Why does replacing a pair with `(b, a % b)` preserve the GCD?
- What is the termination condition?

## Related problems

[LCM of two numbers](../02-mathematics/lcm-of-two-numbers.md) · [LCM And GCD](../02-mathematics/lcm-and-gcd.md)
