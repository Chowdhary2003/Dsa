---
topic: Mathematics & number theory
pattern: Divisibility rules · string scan
difficulty: beginner
language: C++17
---

# Check if a large number is divisible by 6 or not

<small>**Topic:** Mathematics & number theory · **Pattern:** Divisibility rules · string scan · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number, the task is to check if a number is divisible by 6 or not. The input number may be large and it may not be possible to store even if we use long long int.

## Core idea

A decimal integer is divisible by 6 exactly when it is divisible by both 2 and 3. Check the last digit for evenness and accumulate the digit sum modulo 3 without converting the whole string to an integer.

## C++17 solution

```cpp
#include <string>

bool isDivisibleBy6(const std::string& number) {
    if (number.empty()) return false;

    std::size_t firstDigit = 0;
    if (number[0] == '+' || number[0] == '-') firstDigit = 1;
    if (firstDigit == number.size()) return false;

    int digitSumModulo3 = 0;
    for (std::size_t i = firstDigit; i < number.size(); ++i) {
        const char ch = number[i];
        if (ch < '0' || ch > '9') return false;
        digitSumModulo3 = (digitSumModulo3 + (ch - '0')) % 3;
    }

    const int lastDigit = number.back() - '0';
    return lastDigit % 2 == 0 && digitSumModulo3 == 0;
}
```

## Complexity

O(d) time · O(1) auxiliary space.

## Correctness intuition

A decimal integer is divisible by 6 exactly when it is divisible by both 2 and 3. Check the last digit for evenness and accumulate the digit sum modulo 3 without converting the whole string to an integer. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty input, sign-only input, invalid characters, leading zeros, zero, and very long digit strings.

**Implementation note:** The input is validated as an optional sign followed by decimal digits. The original checked the last character before validating it.

## Examples

### Example 1
```text
Input: n = 2112
Output: true
```

### Example 2
```text
Input: n = 1124
Output: false
```

### Example 3
```text
Input: n = 363588395960667043875487
Output: false
```

### Example 4
```text
Input: n = -12
Output: true
```

## Quick revision

Try to answer these without looking at the solution:

- Which two divisibility tests combine to test divisibility by 6?
- Why keep the digit sum modulo 3 instead of storing the full sum?

## Related problems

[Count digits in num](../02-mathematics/count-digits-in-num.md) · [Sum of Digits of a Number](../02-mathematics/sum-of-digits-of-a-number.md)
