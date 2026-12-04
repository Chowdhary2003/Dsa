---
topic: Mathematics & number theory
pattern: Digit extraction · integer powers
difficulty: beginner
language: C++17
---

# Armstrong's number or not

<small>**Topic:** Mathematics & number theory · **Pattern:** Digit extraction · integer powers · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number x, determine whether the given number is Armstrong's number or not. A positive integer of n digits is called an Armstrong number of order n (order is the number of digits) if

abcd... = pow(a,n) + pow(b,n) + pow(c,n) + pow(d,n) + ....

Here a, b, c and d are digits of input number abcd.....

## Core idea

Count the digits, then extract each digit and add its `digit_count`-th power. Compare the sum with the original number. Integer multiplication avoids floating-point `pow` rounding.

## C++17 solution

```cpp
#include <cstdint>

bool isArmstrong(int x) {
    if (x < 0) return false;

    int digitCount = 1;
    for (int value = x; value >= 10; value /= 10) {
        ++digitCount;
    }

    std::int64_t sum = 0;
    int remaining = x;
    do {
        const int digit = remaining % 10;
        std::int64_t powered = 1;
        for (int i = 0; i < digitCount; ++i) {
            powered *= digit;
        }
        sum += powered;
        remaining /= 10;
    } while (remaining > 0);

    return sum == x;
}
```

## Complexity

O(d²) time · O(1) auxiliary space, where d is the number of digits.

## Correctness intuition

Count the digits, then extract each digit and add its `digit_count`-th power. Compare the sum with the original number. Integer multiplication avoids floating-point `pow` rounding. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, one-digit values, known Armstrong values (153, 9474), and negative values.

**Implementation note:** Negative inputs are rejected. A 64-bit accumulator is used because an individual digit power can exceed a 32-bit `int`.

## Examples

### Example 1
```text
Input: n = 153
Output: true
Explanation: 1³ + 5³ + 3³ = 153.
```

### Example 2
```text
Input: n = 9474
Output: true
Explanation: 9⁴ + 4⁴ + 7⁴ + 4⁴ = 9474.
```

### Example 3
```text
Input: n = 123
Output: false
Explanation: 1³ + 2³ + 3³ = 36, not 123.
```

## Quick revision

Try to answer these without looking at the solution:

- Why must the power use the total digit count?
- Why is integer exponentiation preferable to floating-point `pow` here?

## Related problems

[Count digits in num](../02-mathematics/count-digits-in-num.md) · [Sum of Digits of a Number](../02-mathematics/sum-of-digits-of-a-number.md) · [Check if a number is Palindrome](../02-mathematics/check-if-a-number-is-palindrome.md)
