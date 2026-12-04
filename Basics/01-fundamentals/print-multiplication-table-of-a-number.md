---
topic: Fundamentals
pattern: Iteration
difficulty: beginner
language: C++17
---

# Print multiplication table of a number

<small>**Topic:** Fundamentals · **Pattern:** Iteration · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given an integer n and a limit (default 10), print n multiplied by each integer from 1 through the limit.

## Core idea

For each multiplier from 1 through `limit`, output the number and its product. The running loop variable is the only auxiliary state.

## C++17 solution

```cpp
#include <cstdint>
#include <iostream>

void printMultiplicationTable(std::int64_t n, int limit = 10,
                              std::ostream& out = std::cout) {
    for (int i = 1; i <= limit; ++i) {
        out << n << " x " << i << " = " << n * i << '\n';
    }
}
```

## Complexity

O(limit) time · O(1) auxiliary space.

## Correctness intuition

For each multiplier from 1 through `limit`, output the number and its product. The running loop variable is the only auxiliary state. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

`limit` equal to 0 or negative; `n` equal to 0 or negative.

**Implementation note:** The source labelled this O(1), but the function accepts a variable limit, so its running time is O(limit). Use inputs whose products fit in the output integer type.

## Examples

### Example 1
```text
Input: n = 5, limit = 10
Output:
5 x 1 = 5
5 x 2 = 10
5 x 3 = 15
5 x 4 = 20
5 x 5 = 25
5 x 6 = 30
5 x 7 = 35
5 x 8 = 40
5 x 9 = 45
5 x 10 = 50
```

### Example 2
```text
Input: n = 2, limit = 10
Output:
2 x 1 = 2
2 x 2 = 4
2 x 3 = 6
2 x 4 = 8
2 x 5 = 10
2 x 6 = 12
2 x 7 = 14
2 x 8 = 16
2 x 9 = 18
2 x 10 = 20
```

## Quick revision

Try to answer these without looking at the solution:

- Why is the complexity O(limit), not O(1)?
- What changes if the table must stop at a custom limit?

## Related problems

[Print a name N times](../03-recursion/print-a-name-n-times.md)
