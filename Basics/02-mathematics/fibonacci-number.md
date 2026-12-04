---
topic: Mathematics & number theory
pattern: Dynamic programming · rolling state
difficulty: beginner
language: C++17
---

# Fibonacci Number

<small>**Topic:** Mathematics & number theory · **Pattern:** Dynamic programming · rolling state · **Level:** Beginner · **Language:** C++17</small>

## Problem

The Fibonacci numbers, commonly denoted F(n) form a sequence, called the Fibonacci sequence, such that each number is the sum of the two preceding ones, starting from 0 and 1. That is,

F(0) = 0, F(1) = 1
F(n) = F(n - 1) + F(n - 2), for n > 1.
Given n, calculate F(n).

## Core idea

Keep only the previous two Fibonacci values. Each new value is their sum, so the whole sequence can be computed in one pass without recursion or an array.

## C++17 solution

```cpp
#include <cstdint>
#include <stdexcept>

std::uint64_t fibonacci(unsigned int n) {
    if (n > 93) {
        throw std::overflow_error("F(n) does not fit in uint64_t for n > 93");
    }

    if (n == 0) return 0;

    std::uint64_t previous = 0;  // F(0)
    std::uint64_t current = 1;   // F(1)
    for (unsigned int i = 1; i < n; ++i) {
        const std::uint64_t next = previous + current;
        previous = current;
        current = next;
    }
    return current;
}
```

## Complexity

O(n) time · O(1) auxiliary space.

## Correctness intuition

Keep only the previous two Fibonacci values. Each new value is their sum, so the whole sequence can be computed in one pass without recursion or an array. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

F(0), F(1), F(2), a moderate index, and the largest supported index 93.

**Implementation note:** The unsigned 64-bit result fits through F(93). Inputs above 93 are rejected to prevent overflow.

## Examples

### Example 1
```text
Input: n = 2
Output: 1
```

### Example 2
```text
Input: n = 3
Output: 2
```

### Example 3
```text
Input: n = 4
Output: 3
```

### Example 4
```text
Supported range: 0 <= n <= 93 for uint64_t output.
```

## Quick revision

Try to answer these without looking at the solution:

- What two values are sufficient to compute the next Fibonacci value?
- Why is an array unnecessary for this recurrence?

## Related problems

[Factorial of a Number](../02-mathematics/factorial-of-a-number.md) · [Print 1 To N Without Loop](../03-recursion/print-1-to-n-without-loop.md)
