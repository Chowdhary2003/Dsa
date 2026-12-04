---
topic: Mathematics & number theory
pattern: Accumulation · recursion
difficulty: beginner
language: C++17
---

# Factorial of a Number

<small>**Topic:** Mathematics & number theory · **Pattern:** Accumulation · recursion · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given the number n (n >=0), find its factorial. Factorial of n is defined as 1 x 2 x ... x n. For n = 0, factorial is 1.

## Core idea

The iterative method multiplies 2 through n. The recursive definition uses `n! = n × (n−1)!` with `0! = 1` as the base case.

## C++17 solution

```cpp
#include <cstdint>
#include <stdexcept>

std::uint64_t factorialIterative(unsigned int n) {
    if (n > 20) throw std::overflow_error("n! does not fit in uint64_t");
    std::uint64_t result = 1;
    for (unsigned int i = 2; i <= n; ++i) result *= i;
    return result;
}

std::uint64_t factorialRecursiveHelper(unsigned int n) {
    if (n <= 1) return 1;
    return n * factorialRecursiveHelper(n - 1);
}

std::uint64_t factorialRecursive(unsigned int n) {
    if (n > 20) throw std::overflow_error("n! does not fit in uint64_t");
    return factorialRecursiveHelper(n);
}
```

## Complexity

O(n) time · O(1) iterative space; O(n) recursive call stack.

## Correctness intuition

The iterative method multiplies 2 through n. The recursive definition uses `n! = n × (n−1)!` with `0! = 1` as the base case. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0!, 1!, 5!, 20!, negative inputs (not accepted by the unsigned parameter), and n > 20.

**Implementation note:** A signed 64-bit integer can hold 20!, but not 21!. Both variants reject n > 20 instead of silently overflowing.

## Examples

### Example 1
```text
Input: n = 5
Output: 120
```

### Example 2
```text
Input: n = 0
Output: 1
```

### Example 3
```text
Input: n = 20
Output: 2432902008176640000
```

### Example 4
```text
Supported range: 0 <= n <= 20 for uint64_t output.
```

## Quick revision

Try to answer these without looking at the solution:

- Why is 0! defined as 1?
- What is the difference in auxiliary space between the two implementations?

## Related problems

[Find all factorial numbers less than or equal to n](../02-mathematics/find-all-factorial-numbers-less-than-or-equal-to-n.md) · [Fibonacci Number](../02-mathematics/fibonacci-number.md)
