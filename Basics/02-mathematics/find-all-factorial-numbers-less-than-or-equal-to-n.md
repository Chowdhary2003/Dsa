---
topic: Mathematics & number theory
pattern: Generated sequence · overflow guard
difficulty: beginner
language: C++17
---

# Find all factorial numbers less than or equal to n

<small>**Topic:** Mathematics & number theory · **Pattern:** Generated sequence · overflow guard · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given an integer n, return every factorial of a positive integer that is less than or equal to n, in increasing order.

## Core idea

Start with 1! and generate the next factorial by multiplying by the next integer. Before multiplying, compare against `n / multiplier` to avoid overflow and stop as soon as the next value would exceed n.

## C++17 solution

```cpp
#include <cstdint>
#include <vector>

std::vector<std::uint64_t> findFactorialNumbers(std::int64_t n) {
    std::vector<std::uint64_t> result;
    if (n < 1) return result;

    const auto limit = static_cast<std::uint64_t>(n);
    std::uint64_t factorial = 1;
    std::uint64_t multiplier = 2;

    while (factorial <= limit) {
        result.push_back(factorial);
        if (factorial > limit / multiplier) break;
        factorial *= multiplier;
        ++multiplier;
    }
    return result;
}
```

## Complexity

O(k) time · O(k) output space, where k is the number of factorials returned (O(log n) growth in count).

## Correctness intuition

Start with 1! and generate the next factorial by multiplying by the next integer. Before multiplying, compare against `n / multiplier` to avoid overflow and stop as soon as the next value would exceed n. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

n < 1, n = 1, n = 6, exact factorial boundaries, and values near INT64_MAX.

**Implementation note:** The input is a signed 64-bit integer. Negative values return an empty list; guarded multiplication prevents overflowing while generating the sequence.

## Examples

### Example 1
```text
Input: n = 6
Output: 1 2 6
Explanation: The first three factorial numbers are less than equal to n but the fourth factorial number 24 is greater than n. So we print only first three factorial numbers.
```

### Example 2
```text
Input: n = 0
Output: []
```

### Example 3
```text
Input: n = 24
Output: [1, 2, 6, 24]
```

## Quick revision

Try to answer these without looking at the solution:

- Why does factorial growth make the output count logarithmic in n?
- How does `factorial > n / multiplier` prevent overflow?

## Related problems

[Factorial of a Number](../02-mathematics/factorial-of-a-number.md) · [Check for Prime Number](../02-mathematics/check-for-prime-number.md)
