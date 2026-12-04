---
topic: Arrays & matrices
pattern: Nested traversal
difficulty: beginner
language: C++17
---

# Find the maximum element in a Matrix

<small>**Topic:** Arrays & matrices · **Pattern:** Nested traversal · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given an NxM matrix. The task is to find the maximum element in this matrix.

## Core idea

Visit every element and keep the largest value seen so far. A boolean tracks whether any element has been encountered, so the algorithm works for all-negative matrices too.

## C++17 solution

```cpp
#include <limits>
#include <stdexcept>
#include <vector>

int findMaxElement(const std::vector<std::vector<int>>& matrix) {
    bool found = false;
    int maximum = std::numeric_limits<int>::lowest();

    for (const auto& row : matrix) {
        for (int value : row) {
            if (!found || value > maximum) maximum = value;
            found = true;
        }
    }

    if (!found) throw std::invalid_argument("matrix must contain an element");
    return maximum;
}
```

## Complexity

O(R × C) time · O(1) auxiliary space, where R × C is the number of elements.

## Correctness intuition

Visit every element and keep the largest value seen so far. A boolean tracks whether any element has been encountered, so the algorithm works for all-negative matrices too. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty outer vector, empty rows, all-negative values, one element, and rectangular or ragged rows.

**Implementation note:** The original omitted `<stdexcept>` and assumed the first row was non-empty. The upgraded version rejects a matrix with no elements, including matrices containing only empty rows.

## Examples

### Example 1
```text
Input: [[1, 2, 3, 4], [25, 6, 7, 8], [9, 10, 11, 12]]
Output: 25
```

### Example 2
```text
Input: [[9, 8, 7], [5, 4, 3], [1, 0, 12]]
Output: 12
```

### Example 3
```text
Input: [[], []]
Output: throws std::invalid_argument
```

## Quick revision

Try to answer these without looking at the solution:

- Why is initializing the maximum to zero incorrect for all-negative matrices?
- Why must an empty matrix be handled explicitly?

## Related problems

[Average of an array](../04-arrays-and-matrices/average-of-an-array.md) · [Segregate 0s and 1s in an array](../04-arrays-and-matrices/segregate-0s-and-1s-in-an-array.md)
