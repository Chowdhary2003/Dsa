---
topic: Arrays & matrices
pattern: Partition · two pointers
difficulty: beginner
language: C++17
---

# Segregate 0s and 1s in an array

<small>**Topic:** Arrays & matrices · **Pattern:** Partition · two pointers · **Level:** Beginner · **Language:** C++17</small>

## Problem

You are given an array of 0s and 1s in random order. Segregate 0s on left side and 1s on right side of the array [Basically you have to sort the array]. Traverse array only once.

## Core idea

Scan once while maintaining the boundary for the next zero. Whenever a zero is found, swap it into the boundary and advance the boundary.

## C++17 solution

```cpp
#include <algorithm>
#include <vector>

// Precondition: every element is either 0 or 1.
void segregateZerosAndOnes(std::vector<int>& values) {
    std::size_t nextZero = 0;
    for (std::size_t current = 0; current < values.size(); ++current) {
        if (values[current] == 0) {
            std::swap(values[nextZero], values[current]);
            ++nextZero;
        }
    }
}
```

## Complexity

O(n) time · O(1) auxiliary space.

## Correctness intuition

Scan once while maintaining the boundary for the next zero. Whenever a zero is found, swap it into the boundary and advance the boundary. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty array, all zeros, all ones, alternating values, and a single element.

**Implementation note:** The problem guarantees the array contains only 0 and 1. If other values are allowed, validate or define how they should be handled.

## Examples

### Example 1
```text
Input :  [0, 1, 0, 1, 0, 0, 1, 1, 1, 0] 
Output :  [0, 0, 0, 0, 0, 1, 1, 1, 1, 1]
```

### Example 2
```text
Input :  [0, 1, 0]  
Output :  [0, 0, 1]
```

## Quick revision

Try to answer these without looking at the solution:

- What does the `left` boundary represent?
- Why does swapping a found zero into the boundary preserve the partition?

## Related problems

[Count Odd and Even](../04-arrays-and-matrices/count-odd-and-even.md) · [Find the maximum element in a Matrix](../04-arrays-and-matrices/find-the-maximum-element-in-a-matrix.md)
