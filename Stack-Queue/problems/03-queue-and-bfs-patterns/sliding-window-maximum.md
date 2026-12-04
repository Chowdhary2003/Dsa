---
title: "Sliding Window Maximum"
category: "03-queue-and-bfs-patterns"
pattern: "Monotonic deque"
language: "C++17"
record_type: "problem-note"
---

# Sliding Window Maximum

> **Pattern:** Monotonic deque  
> **Study focus:** Store indices in decreasing value order, expire old indices, and discard dominated values.

---

## Problem
```
You are given an array of integers nums, there is a sliding window of size k which is moving from the very left of the array to the very right. You can only see the k numbers in the window. Each time the sliding window moves right by one position.

Return the max sliding window.
```



## Complexity
```
       Time Complexity: O(n)
       Space Complexity: O(k) for deque, O(n-k+1) for result vector.
```



### C++ implementation
```cpp
#include <vector>
#include <deque>

using namespace std;

class Solution {
public:
    vector<int> maxSlidingWindow(const vector<int>& nums, int k) {
        if (nums.empty() || k <= 0 || k > static_cast<int>(nums.size())) return {};

         deque<int> dq;
         vector<int> result;
         result.reserve(nums.size() - k + 1);

        for (int i = 0; i < (int)nums.size(); ++i) {
            // Remove indices of elements not in the current window
            while (!dq.empty() && dq.front() <= i - k)
                dq.pop_front();

            // Remove indices of all elements smaller than current element
            while (!dq.empty() && nums[dq.back()] <= nums[i])
                dq.pop_back();

            dq.push_back(i);

            // Start adding to result from the first full window
            if (i >= k - 1)
                result.push_back(nums[dq.front()]);
        }

        return result;
    }
};
```


## Test cases
```
Input: nums = [1,3,-1,-3,5,3,6,7], k = 3
Output: [3,3,5,5,6,7]

Explanation: 
Window position                Max
---------------               -----
[1  3  -1] -3  5  3  6  7       3
 1 [3  -1  -3] 5  3  6  7       3
 1  3 [-1  -3  5] 3  6  7       5
 1  3  -1 [-3  5  3] 6  7       5
 1  3  -1  -3 [5  3  6] 7       6
 1  3  -1  -3  5 [3  6  7]      7
```

```
Input: nums = [1], k = 1
Output: [1]
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Monotonic deque** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
- [ ] Can I explain why the deque stores indices rather than values and when an index expires?
