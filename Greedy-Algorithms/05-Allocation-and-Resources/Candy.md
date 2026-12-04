# Candy

> **Pattern:** Two directional greedy passes

## Problem / source context

There are n children standing in a line. Each child is assigned a rating value given in the integer array ratings.

You are giving candies to these children subjected to the following requirements:
- Each child must have at least one candy.
- Children with a higher rating get more candies than their neighbors.
Return the minimum number of candies you need to have to distribute the candies to the children.

## Core idea

Give every child one candy. A left-to-right pass enforces the left-neighbor condition; a right-to-left pass enforces the right-neighbor condition by taking the maximum of the current allocation and the required right-side allocation.

## Greedy choice and correctness

The first pass establishes every increasing-rating constraint from left to right. The second pass establishes constraints from right to left without breaking the first pass, because it only increases a child's candy count.

## Complexity

Time O(n); auxiliary space O(n) for the candy array.

## Pitfalls and assumptions

Both directions are necessary. Use max during the second pass so a count required by the first pass is never reduced. The source omitted <numeric> for accumulate and mixed qualified/unqualified standard-library names; both are fixed.

## C++17 implementation

```cpp
#include <algorithm>
#include <numeric>
#include <vector>

int candy(const std::vector<int>& ratings) {
    const int n = static_cast<int>(ratings.size());
    if (n == 0) return 0;

    std::vector<int> candies(n, 1);

    // Enforce the constraint relative to the left neighbour.
    for (int i = 1; i < n; ++i) {
        if (ratings[i] > ratings[i - 1]) {
            candies[i] = candies[i - 1] + 1;
        }
    }

    // Enforce the constraint relative to the right neighbour.
    // max() preserves any larger value assigned by the first pass.
    for (int i = n - 2; i >= 0; --i) {
        if (ratings[i] > ratings[i + 1]) {
            candies[i] = std::max(candies[i], candies[i + 1] + 1);
        }
    }

    return std::accumulate(candies.begin(), candies.end(), 0);
}
```

## Original examples

```
Input: ratings = [1,0,2]
Output: 5
Explanation: You can allocate to the first, second and third child with 2, 1, 2 candies respectively.
```

```
Input: ratings = [1,2,2]
Output: 4
Explanation: You can allocate to the first, second and third child with 1, 2, 1 candies respectively.
The third child gets 1 candy because it satisfies the above two conditions.
```

## Edge cases to rehearse

Empty ratings; one child; strictly increasing; strictly decreasing; equal adjacent ratings; [1,0,2] and [1,2,2].

## Active recall

- What constraint does each pass establish? Why is max used in the right-to-left pass?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
