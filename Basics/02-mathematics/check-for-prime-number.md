---
topic: Mathematics & number theory
pattern: Trial division · 6k ± 1
difficulty: beginner
language: C++17
---

# Check for Prime Number

<small>**Topic:** Mathematics & number theory · **Pattern:** Trial division · 6k ± 1 · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number n, check whether it is a prime number or not.
Note: A prime number is a number greater than 1 that has no positive divisors other than 1 and itself.

## Core idea

Reject values below 2 and easy factors 2 and 3. Any remaining composite number has a factor no larger than its square root, so test possible factors in the 6k ± 1 pattern.

## C++17 solution

```cpp
#include <cstdint>

bool isPrime(std::int64_t n) {
    if (n <= 1) return false;
    if (n <= 3) return true;
    if (n % 2 == 0 || n % 3 == 0) return false;

    for (std::int64_t i = 5; i <= n / i; i += 6) {
        if (n % i == 0 || n % (i + 2) == 0) return false;
    }
    return true;
}
```

## Complexity

O(√n) worst-case time · O(1) auxiliary space.

## Correctness intuition

Reject values below 2 and easy factors 2 and 3. Any remaining composite number has a factor no larger than its square root, so test possible factors in the 6k ± 1 pattern. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Negative values, 0, 1, 2, 3, even composites, squares, and large primes.

**Implementation note:** Use `i <= n / i` instead of `i * i <= n` so the loop condition cannot overflow for large 64-bit inputs.

## Examples

### Example 1
```text
Input: n = 7
Output: true
Explanation: 7 is a prime number because it is greater than 1 and has no divisors other than 1 and itself.
```

### Example 2
```text
Input: n = 25
Output: false
Explanation: 25 is not a prime number because it is divisible by 5 (25 = 5 × 5), so it has divisors other than 1 and itself.
```

### Example 3
```text
Input: n = 1
Output: false
Explanation: 1 has only one divisor (1 itself), which is not sufficient for it to be considered prime.
```

### Example 4
```text
Input: n = 2
Output: true
```

### Example 5
```text
Input: n = 0
Output: false
```

## Quick revision

Try to answer these without looking at the solution:

- Why is checking up to √n sufficient?
- Why can every prime greater than 3 be written as 6k ± 1?

## Related problems

[Print all prime numbers less than or equal to N](../02-mathematics/print-all-prime-numbers-less-than-or-equal-to-n.md) · [Find all factorial numbers less than or equal to n](../02-mathematics/find-all-factorial-numbers-less-than-or-equal-to-n.md)
