---
topic: Mathematics & number theory
pattern: Half reversal
difficulty: beginner
language: C++17
---

# Check if a number is Palindrome

<small>**Topic:** Mathematics & number theory · **Pattern:** Half reversal · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given an integer n, determine whether its decimal representation reads the same forwards and backwards. Negative values are not palindromes.

## Core idea

Reverse only the trailing half of the number. When the leading half is no larger than the reversed half, compare the halves; discard the middle digit for odd-length values.

## C++17 solution

```cpp
bool isPalindrome(int n) {
    if (n < 0 || (n % 10 == 0 && n != 0)) return false;

    int reversedHalf = 0;
    while (n > reversedHalf) {
        reversedHalf = reversedHalf * 10 + n % 10;
        n /= 10;
    }
    return n == reversedHalf || n == reversedHalf / 10;
}
```

## Complexity

O(d) time · O(1) auxiliary space, where d is the number of digits.

## Correctness intuition

Reverse only the trailing half of the number. When the leading half is no larger than the reversed half, compare the halves; discard the middle digit for odd-length values. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, negative numbers, numbers ending in zero, odd digit counts, and even digit counts.

**Implementation note:** Negative integers are not palindromes under the usual decimal representation. A non-zero number ending in zero cannot be a palindrome.

## Examples

### Example 1
```text
Input: n = 12321
Output: Yes
Explanation: 12321 is a Palindrome number because after reversing its digits, the number becomes 12321 which is the same as the original number.
```

### Example 2
```text
Input: n = 1234
Output: No
Explanation: 1234 is not a Palindrome number because after reversing its digits, the number becomes 4321 which is different from the original number.
```

### Example 3
```text
Input: n = 0
Output: true
```

### Example 4
```text
Input: n = -121
Output: false
```

## Quick revision

Try to answer these without looking at the solution:

- Why can the algorithm reverse only half the digits?
- Why does it divide the reversed half by 10 for odd-length values?

## Related problems

[Reverse digits of a number(Integer)](../02-mathematics/reverse-digits-of-a-number-integer.md) · [Count digits in num](../02-mathematics/count-digits-in-num.md)
