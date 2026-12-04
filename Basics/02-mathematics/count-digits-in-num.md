---
topic: Mathematics & number theory
pattern: Digit extraction
difficulty: beginner
language: C++17
---

# Count digits in num

<small>**Topic:** Mathematics & number theory · **Pattern:** Digit extraction · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a signed integer N, return the number of decimal digits in its magnitude. Zero has one digit.

## Core idea

Repeated integer division by 10 removes one decimal digit per iteration. A do/while-style count ensures zero is treated as a one-digit number.

## C++17 solution

```cpp
#include <cstdint>

int countDigits(std::int64_t n) {
    int count = 0;
    do {
        ++count;
        n /= 10;
    } while (n != 0);
    return count;
}
```

## Complexity

O(d) time · O(1) auxiliary space, where d is the number of digits.

## Correctness intuition

Repeated integer division by 10 removes one decimal digit per iteration. A do/while-style count ensures zero is treated as a one-digit number. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, positive numbers, negative numbers, and the minimum signed 64-bit value.

**Implementation note:** The source used `abs()` and `log10()`. `abs(INT_MIN)` can overflow, and floating-point logarithms are unnecessary; the integer loop handles the full signed 64-bit range.

## Examples

### Example 1
```text
Input:N = 12345
Output:5
Explanation:  The number 12345 has 5 digits.
```

### Example 2
```text
Input: n = 0
Output: 1
```

### Example 3
```text
Input: n = -908
Output: 3
```

## Quick revision

Try to answer these without looking at the solution:

- Why does zero need special treatment?
- Why is integer division safer than `log10(abs(n))` for this task?

## Related problems

[Sum of Digits of a Number](../02-mathematics/sum-of-digits-of-a-number.md) · [Reverse digits of a number(Integer)](../02-mathematics/reverse-digits-of-a-number-integer.md) · [Check if a number is Palindrome](../02-mathematics/check-if-a-number-is-palindrome.md)
