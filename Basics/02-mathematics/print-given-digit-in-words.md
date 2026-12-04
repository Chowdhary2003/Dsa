---
topic: Mathematics & number theory
pattern: Number-to-string conversion
difficulty: beginner
language: C++17
---

# Print given digit in words

<small>**Topic:** Mathematics & number theory · **Pattern:** Number-to-string conversion · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a number N, the task is to convert every digit of the number into words.

## Core idea

Convert the signed integer to its decimal string, then map each digit character to its word. This preserves digit order and avoids reversing a number arithmetically.

## C++17 solution

```cpp
#include <array>
#include <cstdint>
#include <string>

std::string digitsToWords(std::int64_t number) {
    static const std::array<const char*, 10> words{
        "zero", "one", "two", "three", "four",
        "five", "six", "seven", "eight", "nine"
    };

    const std::string digits = std::to_string(number);
    std::string result;
    std::size_t index = 0;
    if (!digits.empty() && digits[0] == '-') {
        result = "minus ";
        index = 1;
    }

    bool firstWord = true;
    for (; index < digits.size(); ++index) {
        if (!firstWord) result += ' ';
        result += words[static_cast<std::size_t>(digits[index] - '0')];
        firstWord = false;
    }
    return result;
}
```

## Complexity

O(d) time · O(d) output space, where d is the number of digits.

## Correctness intuition

Convert the signed integer to its decimal string, then map each digit character to its word. This preserves digit order and avoids reversing a number arithmetically. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

0, negative values, repeated digits, and the minimum signed 64-bit value.

**Implementation note:** The upgraded function also handles negative numbers by prefixing `minus`. The output words are lowercase for consistent string output.

## Examples

### Example 1
```text
Input: N = 1234
Output: one two three four
```

### Example 2
```text
Input: N = 567
Output: five six seven
```

### Example 3
```text
Input: N = -42
Output: minus four two
```

## Quick revision

Try to answer these without looking at the solution:

- Why is converting to a string simpler than extracting and reversing digits?
- How should a negative sign be represented?

## Related problems

[Reverse digits of a number(Integer)](../02-mathematics/reverse-digits-of-a-number-integer.md) · [Count digits in num](../02-mathematics/count-digits-in-num.md)
