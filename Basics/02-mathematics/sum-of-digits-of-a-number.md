---
topic: Mathematics & number theory
pattern: Digit extraction · accumulation
difficulty: beginner
language: C++17
---

# Sum of Digits of a Number

<small>**Topic:** Mathematics & number theory · **Pattern:** Digit extraction · accumulation · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number n, find the sum of its digits.

## Core idea

Repeatedly extract the last digit, add its absolute value to the running total, and divide the number by 10. This handles negative inputs without taking `abs()` of the whole integer.

## C++17 solution

```cpp
#include <cstdint>

std::int64_t sumOfDigits(std::int64_t n) {
    std::int64_t sum = 0;
    while (n != 0) {
        std::int64_t digit = n % 10;
        if (digit < 0) digit = -digit;
        sum += digit;
        n /= 10;
    }
    return sum;
}
```

## Complexity

O(d) time · O(1) auxiliary space, where d is the number of digits.

## Correctness intuition

Repeatedly extract the last digit, add its absolute value to the running total, and divide the number by 10. This handles negative inputs without taking `abs()` of the whole integer. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, positive numbers, negative numbers, and the minimum signed 64-bit value.

**Implementation note:** Calling `abs()` on the minimum signed integer can overflow. The upgraded code normalizes one digit at a time instead.

## Examples

### Example 1
```text
Input: n = 687
Output: 21
Explanation: The sum of its digits are: 6 + 8 + 7 = 21
```

### Example 2
```text
Input: n = 12
Output: 3
Explanation: The sum of its digits are: 1 + 2 = 3
```

## Quick revision

Try to answer these without looking at the solution:

- Why does the digit sum of a negative number usually ignore its sign?
- How does per-digit normalization avoid the `abs(INT64_MIN)` problem?

## Related problems

[Count digits in num](../02-mathematics/count-digits-in-num.md) · [Count digits that divide n evenly](../02-mathematics/count-digits-that-divide-n-evenly.md) · [Reverse digits of a number(Integer)](../02-mathematics/reverse-digits-of-a-number-integer.md)
