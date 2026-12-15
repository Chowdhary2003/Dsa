---
title: "Sum of Subarray Minimums"
category: "04-monotonic-stack"
pattern: "Monotonic stack contribution counting"
language: "C++17"
record_type: "problem-note"
---

# Sum of Subarray Minimums

> **Pattern:** Monotonic stack contribution counting  
> **Study focus:** Count the subarrays for which each index is the uniquely assigned minimum.

---

## Problem
```
Given an array of integers arr, find the sum of min(b), where b ranges over every (contiguous) subarray of arr. Since the answer may be large, return the answer modulo 10^9 + 7.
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

constexpr long long MOD = 1'000'000'007LL;

int sumSubarrayMins(const std::vector<int>& arr) {
    const int n = static_cast<int>(arr.size());
    std::stack<int> st;
    long long result = 0;

    // The remaining stack indices have non-decreasing values.
    // A strictly smaller value on the right closes the contribution span.
    for (int i = 0; i <= n; ++i) {
        while (!st.empty() && (i == n || arr[st.top()] > arr[i])) {
            const int mid = st.top();
            st.pop();

            const long long left = st.empty() ? mid + 1LL : mid - st.top();
            const long long right = i - mid;
            const long long contribution =
                (static_cast<long long>(arr[mid]) * left % MOD) * right % MOD;
            result = (result + contribution) % MOD;
        }
        if (i < n) st.push(i);
    }

    return static_cast<int>(result);
}
```


## Test cases
```
Input: arr = [3,1,2,4]
Output: 17
Explanation: 
Subarrays are [3], [1], [2], [4], [3,1], [1,2], [2,4], [3,1,2], [1,2,4], [3,1,2,4]. 
Minimums are 3, 1, 2, 4, 1, 1, 2, 1, 1, 1.
Sum is 17.
```

```
Input: arr = [11,81,94,43,3]
Output: 444
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Monotonic stack contribution counting** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
- [ ] Can I explain how equal values are assigned to one side so duplicate minima/maxima are not double-counted?
