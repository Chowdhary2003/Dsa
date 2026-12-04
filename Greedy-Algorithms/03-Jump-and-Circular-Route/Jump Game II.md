# Jump Game II

> **Pattern:** Greedy minimum jumps / BFS-like range expansion

## Problem / source context

You are given a 0-indexed array of integers nums of length n. You are initially positioned at nums[0].

Each element nums[i] represents the maximum length of a forward jump from index i. In other words, if you are at nums[i], you can jump to any nums[i + j] where:
- 0 <= j <= nums[i] and
- i + j < n
Return the minimum number of jumps to reach nums[n - 1]. The test cases are generated such that you can reach nums[n - 1].

## Core idea

Treat indices reachable with the current number of jumps as a range. While scanning that range, compute the farthest next boundary; when the current boundary is reached, commit one jump and expand to that farthest boundary.

## Greedy choice and correctness

All indices in the current range are reachable with the same number of jumps. The farthest point reachable from this range is the largest next range available after one additional jump. Expanding only at the range boundary therefore uses the fewest jumps.

## Complexity

Time O(n); auxiliary space O(1).

## Pitfalls and assumptions

The original problem guarantees the last index is reachable. The upgraded function additionally returns -1 for an empty or unreachable input. Do not increment the jump count for every index; increment only at the current range boundary.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

// Returns the minimum number of jumps, or -1 if the last index is unreachable.
int jump(const std::vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    if (n == 0) return -1;
    if (n == 1) return 0;

    int jumps = 0;
    int currentEnd = 0;
    int farthest = 0;

    for (int i = 0; i < n - 1; ++i) {
        if (i > farthest) return -1;

        farthest = std::max(farthest, i + nums[i]);

        if (i == currentEnd) {
            if (farthest == currentEnd) return -1;
            ++jumps;
            currentEnd = farthest;

            if (currentEnd >= n - 1) return jumps;
        }
    }
    return -1;
}
```

## Original examples

```
Input: nums = [2,3,1,1,4]
Output: 2
Explanation: The minimum number of jumps to reach the last index is 2. Jump 1 step from index 0 to 1, then 3 steps to the last index.
```

```
Input: nums = [2,3,0,1,4]
Output: 2
```

## Edge cases to rehearse

One element; [2,3,1,1,4]; [2,3,0,1,4]; unreachable [0,1]; an index that cannot extend the frontier.

## Active recall

- What is the difference between farthest and currentEnd? Why does the algorithm count a jump only at currentEnd?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
