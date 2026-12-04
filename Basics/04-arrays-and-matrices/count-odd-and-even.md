---
topic: Arrays & matrices
pattern: Single-pass counting
difficulty: beginner
language: C++17
---

# Count Odd and Even

<small>**Topic:** Arrays & matrices · **Pattern:** Single-pass counting · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given an array arr[] of positive integers. The task is to return the count of the number of odd and even elements in the array.

Note: Return two elements where the first one in the count of odd & second one is the count of even.

## Core idea

Traverse the array once and increment exactly one of two counters based on the remainder after division by 2. Return odd count first, even count second.

## C++17 solution

```cpp
#include <cstddef>
#include <utility>
#include <vector>

std::pair<std::size_t, std::size_t> countOddEven(const std::vector<int>& values) {
    std::size_t oddCount = 0;
    std::size_t evenCount = 0;
    for (int value : values) {
        if (value % 2 == 0) ++evenCount;
        else ++oddCount;
    }
    return {oddCount, evenCount};
}
```

## Complexity

O(n) time · O(1) auxiliary space.

## Correctness intuition

Traverse the array once and increment exactly one of two counters based on the remainder after division by 2. Return odd count first, even count second. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty array, all odd, all even, and negative values if the input contract is broadened.

**Implementation note:** The return order is part of the task contract: `{oddCount, evenCount}`. The upgraded counters use `std::size_t` to match container sizes.

## Examples

### Example 1
```text
Input: arr[] = [1, 2, 3, 4, 5]
Output: 3 2
Explanation: There are 3 odd elements (1, 3, 5) and 2 even elements (2 and 4).
```

### Example 2
```text
Input: arr[] = [1, 1]
Output: 2 0
Explanation: There are 2 odd elements (1, 1) and no even elements.
```

## Quick revision

Try to answer these without looking at the solution:

- In what order must the two counts be returned?
- Can both counters be updated in a single pass?

## Related problems

[Check whether a given number is even or odd](../01-fundamentals/check-whether-a-given-number-is-even-or-odd.md) · [Average of an array](../04-arrays-and-matrices/average-of-an-array.md)
