---
topic: Mathematics & number theory
pattern: Digit extraction · modulo
difficulty: beginner
language: C++17
---

# Count digits that divide n evenly

<small>**Topic:** Mathematics & number theory · **Pattern:** Digit extraction · modulo · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a positive integer n,
count the number of digits in n that divide n evenly (i.e., without leaving a remainder).
Return the total number of such digits.

## Core idea

Save the original positive number, inspect each digit, skip zero, and count digits for which the original number has remainder zero.

## C++17 solution

```cpp
#include <cstdint>

int countDividingDigits(std::int64_t n) {
    if (n <= 0) return 0;  // The problem specifies a positive integer.

    const std::int64_t original = n;
    int count = 0;
    while (n > 0) {
        const int digit = static_cast<int>(n % 10);
        n /= 10;
        if (digit != 0 && original % digit == 0) ++count;
    }
    return count;
}
```

## Complexity

O(d) time · O(1) auxiliary space, where d is the number of digits.

## Correctness intuition

Save the original positive number, inspect each digit, skip zero, and count digits for which the original number has remainder zero. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Single-digit inputs, repeated digits, numbers containing zero, and inputs with no dividing digits.

**Implementation note:** The problem specifies a positive integer. A zero digit must be skipped because division by zero is undefined.

## Examples

### Example 1
```text
Input: n = 12
Output: 2
```

### Example 2
```text
Input: n = 23
Output: 0
```

### Example 3
```text
Input: n = 1012
Output: 3 (digits 1, 1, and 2 divide 1012)
```

## Quick revision

Try to answer these without looking at the solution:

- Why must the original number be saved?
- What should happen when the extracted digit is zero?

## Related problems

[Count digits in num](../02-mathematics/count-digits-in-num.md) · [Sum of Digits of a Number](../02-mathematics/sum-of-digits-of-a-number.md)
