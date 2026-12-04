---
topic: Arrays & matrices
pattern: Traversal · accumulation
difficulty: beginner
language: C++17
---

# Average of an array

<small>**Topic:** Arrays & matrices · **Pattern:** Traversal · accumulation · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a non-empty array of integers, return its arithmetic mean as a double. The implementation rejects an empty array.

## Core idea

Accumulate all values once using a wider integer accumulator, then divide by the element count as a floating-point operation.

## C++17 solution

```cpp
#include <numeric>
#include <stdexcept>
#include <vector>

double average(const std::vector<int>& values) {
    if (values.empty()) {
        throw std::invalid_argument("array must not be empty");
    }
    const long long sum = std::accumulate(values.begin(), values.end(), 0LL);
    return static_cast<double>(sum) / static_cast<double>(values.size());
}
```

## Complexity

O(n) time · O(1) auxiliary space.

## Correctness intuition

Accumulate all values once using a wider integer accumulator, then divide by the element count as a floating-point operation. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty array, one element, negative values, and averages with fractional parts.

**Implementation note:** An empty array has no defined average, so the function throws `std::invalid_argument`. The 64-bit sum reduces overflow risk for typical int arrays.

## Examples

### Example 1
```text
Input : arr[] = {1, 2, 3, 4, 5}
Output : 3
Sum of the elements is 1+2+3+4+5 = 15 
and total number of elements is 5.
So average is 15/5 = 3
```

### Example 2
```text
Input : arr[] = {5, 3, 6, 7, 5, 3}
Output : 4.83333
Sum of the elements is 5+3+6+7+5+3 = 29
and total number of elements is 6.
So average is 29/6 = 4.83333.
```

### Example 3
```text
Input: arr = []
Output: throws std::invalid_argument
```

## Quick revision

Try to answer these without looking at the solution:

- Why initialize `accumulate` with `0LL`?
- Why should the division happen in floating point?

## Related problems

[Compute average of two numbers without overflow](../01-fundamentals/compute-average-of-two-numbers-without-overflow.md) · [Count Odd and Even](../04-arrays-and-matrices/count-odd-and-even.md)
