---
topic: Mathematics & number theory
pattern: Digit extraction · overflow checks
difficulty: beginner
language: C++17
---

# Reverse digits of a number(Integer)

<small>**Topic:** Mathematics & number theory · **Pattern:** Digit extraction · overflow checks · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a signed 32-bit integer n, reverse its decimal digits. Return 0 if the reversed value is outside the signed 32-bit range.

## Core idea

Take the last digit with `% 10`, remove it with `/ 10`, and append it to the reversed value. Check the 32-bit signed range before returning.

## C++17 solution

```cpp
#include <cstdint>
#include <limits>

std::int32_t reverseInteger(std::int32_t value) {
    std::int64_t reversed = 0;
    while (value != 0) {
        const int digit = value % 10;
        value /= 10;
        reversed = reversed * 10 + digit;

        if (reversed < std::numeric_limits<std::int32_t>::min() ||
            reversed > std::numeric_limits<std::int32_t>::max()) {
            return 0;
        }
    }
    return static_cast<std::int32_t>(reversed);
}
```

## Complexity

O(d) time · O(1) auxiliary space, where d is the number of digits.

## Correctness intuition

Take the last digit with `% 10`, remove it with `/ 10`, and append it to the reversed value. Check the 32-bit signed range before returning. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, trailing zeros, negative values, INT32_MIN, INT32_MAX, and values whose reversal overflows.

**Implementation note:** The source contained two implementations; the second relied on `long`, whose width differs across platforms. One portable int32 implementation is kept and uses int64 for the intermediate.

## Examples

### Example 1
```text
Input: x = 123
Output: 321
```

### Example 2
```text
Input: x = -123
Output: -321
```

### Example 3
```text
Input: x = 120
Output: 21
```

### Example 4
```text
Input: x = 1534236469
Output: 0
Explanation: The reversed value exceeds the signed 32-bit range.
```

## Quick revision

Try to answer these without looking at the solution:

- Why does 120 reverse to 21?
- Why is int64 used as the intermediate for a 32-bit result?

## Related problems

[Check if a number is Palindrome](../02-mathematics/check-if-a-number-is-palindrome.md) · [Count digits in num](../02-mathematics/count-digits-in-num.md) · [Sum of Digits of a Number](../02-mathematics/sum-of-digits-of-a-number.md)
