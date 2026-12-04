---
topic: Fundamentals
pattern: Conditional logic
difficulty: beginner
language: C++17
---

# Check if a given Year is Leap Year

<small>**Topic:** Fundamentals · **Pattern:** Conditional logic · **Level:** Beginner · **Language:** C++17</small>

## Problem

You are given an Integer n. Return true if It is a Leap Year otherwise return false. A leap year is a year that contains an additional day, February 29th, making it 366 days long instead of the usual 365 days. Leap years are necessary to keep our calendar in alignment with the Earth's revolutions around the Sun.

Note: A year is a leap year if "any one of " the following conditions are satisfied: 
1. The year is multiple of 400.
2. The year is a multiple of 4 and not a multiple of 100.

## Core idea

A year is a leap year when it is divisible by 400, or divisible by 4 but not by 100. Check the 400 rule first or express the rule directly.

## C++17 solution

```cpp
bool isLeapYear(int year) noexcept {
    return year % 400 == 0 || (year % 4 == 0 && year % 100 != 0);
}
```

## Complexity

O(1) time · O(1) auxiliary space.

## Correctness intuition

A year is a leap year when it is divisible by 400, or divisible by 4 but not by 100. Check the 400 rule first or express the rule directly. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Years divisible by 4, 100, and 400; ordinary non-leap years.

**Implementation note:** The century exception matters: 1900 is not a leap year, while 2000 is.

## Examples

### Example 1
```text
Input: n = 4
Output: true
Explanation: 4 is not divisible by 100 and is divisible by 4 so its a leap year
```

### Example 2
```text
Input: n = 2021
Output: false
Explanation: 2021 is not divisible by 100 and is also not divisible by 4 so its not a leap year
```

## Quick revision

Try to answer these without looking at the solution:

- Why is 1900 not a leap year?
- Why is 2000 a leap year?

## Related problems

[Find the Largest Number Among Three Numbers](../01-fundamentals/find-the-largest-number-among-three-numbers.md)
