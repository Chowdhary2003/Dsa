# Jump Game

> **Pattern:** Greedy reachability / maintain farthest frontier

## Problem / source context

You are given an integer array nums. You are initially positioned at the array's first index, and each element in the array represents your maximum jump length at that position.

Return true if you can reach the last index, or false otherwise.

## Core idea

Maintain the farthest index reachable from any position visited so far. If the scan reaches an index beyond that frontier, it is unreachable; otherwise extend the frontier using i + nums[i].

## Greedy choice and correctness

The invariant is that farthest is the maximum reachable index from all reachable positions before or at i. If i exceeds farthest, no path can reach i; otherwise i is reachable and can extend the frontier.

## Complexity

Time O(n); auxiliary space O(1).

## Pitfalls and assumptions

The original constraints imply a non-empty array; this version returns false for empty input. Do not confuse maximum jump length with an exact jump length.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

class Solution {
public:
    bool canJump(const std::vector<int>& nums) {
        if (nums.empty()) return false;

        int farthest = 0;
        const int n = static_cast<int>(nums.size());

        for (int i = 0; i < n; ++i) {
            if (i > farthest) return false;

            farthest = std::max(farthest, i + nums[i]);
            if (farthest >= n - 1) return true;
        }
        return true;
    }
};
```

## Original examples

```
Input: nums = [2,3,1,1,4]
Output: true
Explanation: Jump 1 step from index 0 to 1, then 3 steps to the last index.
```

```
Input: nums = [3,2,1,0,4]
Output: false
Explanation: You will always arrive at index 3 no matter what. Its maximum jump length is 0, which makes it impossible to reach the last index.
```

## Edge cases to rehearse

One element; [0]; [2,0,0]; a zero blocking the path; [3,2,1,0,4].

## Active recall

- What does farthest represent after processing index i? Why is checking i > farthest sufficient?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
