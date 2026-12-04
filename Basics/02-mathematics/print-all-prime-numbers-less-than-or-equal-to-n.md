---
topic: Mathematics & number theory
pattern: Sieve of Eratosthenes
difficulty: beginner
language: C++17
---

# Print all prime numbers less than or equal to N

<small>**Topic:** Mathematics & number theory · **Pattern:** Sieve of Eratosthenes · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number N, the task is to print all prime numbers less than or equal to N.

## Core idea

Mark 0 and 1 as non-prime. For each unmarked p up to √N, mark its multiples starting at p²; the remaining unmarked values are prime.

## C++17 solution

```cpp
#include <vector>

std::vector<int> generatePrimes(int n) {
    if (n < 2) return {};

    std::vector<bool> isPrime(static_cast<std::size_t>(n) + 1, true);
    isPrime[0] = false;
    isPrime[1] = false;

    for (int p = 2; p <= n / p; ++p) {
        if (!isPrime[static_cast<std::size_t>(p)]) continue;

        int multiple = p * p;  // Safe because p <= n / p.
        while (multiple <= n) {
            isPrime[static_cast<std::size_t>(multiple)] = false;
            if (multiple > n - p) break;  // Avoid overflow on the increment.
            multiple += p;
        }
    }

    std::vector<int> primes;
    for (int value = 2; value <= n; ++value) {
        if (isPrime[static_cast<std::size_t>(value)]) primes.push_back(value);
    }
    return primes;
}
```

## Complexity

O(N log log N) time · O(N) space.

## Correctness intuition

Mark 0 and 1 as non-prime. For each unmarked p up to √N, mark its multiples starting at p²; the remaining unmarked values are prime. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

N < 2, N = 2, a prime N, a composite N, and a perfect-square boundary.

**Implementation note:** The loop uses division-based bounds to avoid `p * p` overflow. The sieve still requires O(N) memory, so very large N may be impractical.

## Examples

### Example 1
```text
Input: 7
Output: 2, 3, 5, 7
```

### Example 2
```text
Input: 13
Output: 2, 3, 5, 7, 11, 13
```

## Quick revision

Try to answer these without looking at the solution:

- Why can marking start at p² instead of 2p?
- Why is the Sieve faster than testing every number independently?

## Related problems

[Check for Prime Number](../02-mathematics/check-for-prime-number.md) · [Count digits in num](../02-mathematics/count-digits-in-num.md)
