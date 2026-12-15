---
title: "Trapping Rain Water"
category: "05-greedy-stack-applications"
pattern: "Two pointers with running maxima"
language: "C++17"
record_type: "problem-note"
---

# Trapping Rain Water

> **Pattern:** Two pointers with running maxima  
> **Study focus:** Advance the side with the smaller boundary because its water level is determined.

---

## Problem
```
Given n non-negative integers representing an elevation map where the width of each bar is 1, compute how much water it can trap after raining.
```



## Complexity
```
       Time Complexity: O(n)
       Space Complexity: O(1)
```



### C++ implementation
```cpp
#include <vector>
#include <algorithm>

int trap(const std::vector<int>& height) {
    int n = height.size();
    if (n < 3) return 0; // At least 3 bars needed to trap water

    int left = 0, right = n - 1;
    int maxLeft = 0, maxRight = 0;
    int waterTrapped = 0;

    while (left < right) {
        if (height[left] < height[right]) {
            if (height[left] >= maxLeft) {
                maxLeft = height[left];
            } else {
                waterTrapped += maxLeft - height[left];
            }
            ++left;
        } else {
            if (height[right] >= maxRight) {
                maxRight = height[right];
            } else {
                waterTrapped += maxRight - height[right];
            }
            --right;
        }
    }

    return waterTrapped;
}
```


## Test cases


<img width="945" height="892" alt="Screenshot 2025-07-13 074704" src="https://github.com/user-attachments/assets/7b80e47a-56ad-46e0-90e2-68e8ca2e253d" />


---

## Active-recall checkpoints

- [ ] Can I explain the **Two pointers with running maxima** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
