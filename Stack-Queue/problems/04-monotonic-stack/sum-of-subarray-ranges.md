---
title: "Sum of Subarray Ranges"
category: "04-monotonic-stack"
pattern: "Maximum and minimum contribution counting"
language: "C++17"
record_type: "problem-note"
---

# Sum of Subarray Ranges

> **Pattern:** Maximum and minimum contribution counting  
> **Study focus:** Compute the sum of subarray maxima minus the sum of subarray minima.

---

## Problem
```
You are given an integer array nums. The range of a subarray of nums is the difference between the largest and smallest element in the subarray.

Return the sum of all subarray ranges of nums.

A subarray is a contiguous non-empty sequence of elements within an array.
```



## Complexity
```
       Time Complexity: O(n)
       Space Complexity: O(n)
```



### C++ implementation
```cpp
#include <stack>
#include <vector>

long long subArrayRanges(const std::vector<int>& nums) {
    const int n = static_cast<int>(nums.size());
    long long totalMax = 0;
    long long totalMin = 0;

    // Maximum contribution: equal values are assigned consistently to one side.
    {
        std::stack<int> st;
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[i] > nums[st.top()])) {
                const int mid = st.top();
                st.pop();
                const int left = st.empty() ? -1 : st.top();
                const long long count =
                    static_cast<long long>(mid - left) * (i - mid);
                totalMax += static_cast<long long>(nums[mid]) * count;
            }
            if (i < n) st.push(i);
        }
    }

    // Minimum contribution.
    {
        std::stack<int> st;
        for (int i = 0; i <= n; ++i) {
            while (!st.empty() && (i == n || nums[i] < nums[st.top()])) {
                const int mid = st.top();
                st.pop();
                const int left = st.empty() ? -1 : st.top();
                const long long count =
                    static_cast<long long>(mid - left) * (i - mid);
                totalMin += static_cast<long long>(nums[mid]) * count;
            }
            if (i < n) st.push(i);
        }
    }

    return totalMax - totalMin;
}
```


## Test cases
```
Input: nums = [1,2,3]
Output: 4
Explanation: The 6 subarrays of nums are the following:
[1], range = largest - smallest = 1 - 1 = 0 
[2], range = 2 - 2 = 0
[3], range = 3 - 3 = 0
[1,2], range = 2 - 1 = 1
[2,3], range = 3 - 2 = 1
[1,2,3], range = 3 - 1 = 2
So the sum of all ranges is 0 + 0 + 0 + 1 + 1 + 2 = 4.
```

```
Input: nums = [1,3,3]
Output: 4
Explanation: The 6 subarrays of nums are the following:
[1], range = largest - smallest = 1 - 1 = 0
[3], range = 3 - 3 = 0
[3], range = 3 - 3 = 0
[1,3], range = 3 - 1 = 2
[3,3], range = 3 - 3 = 0
[1,3,3], range = 3 - 1 = 2
So the sum of all ranges is 0 + 0 + 0 + 2 + 0 + 2 = 4.
```

```
Input: nums = [4,-2,-3,4,1]
Output: 59
Explanation: The sum of all subarray ranges of nums is 59.
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Maximum and minimum contribution counting** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
- [ ] Can I explain how equal values are assigned to one side so duplicate minima/maxima are not double-counted?
