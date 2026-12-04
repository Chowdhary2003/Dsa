---
title: "Squares of a Sorted Array"
topic: "02_two_pointers_and_partitioning"
language: cpp
review_status: unassessed
content_status: problem-context-present
---
***Problem:***
```
Given an integer array nums sorted in non-decreasing order, return an array of the squares of each number sorted in non-decreasing order.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(1), Output array: O(n)
```



***Code:***
```cpp
#include <vector>
#include <algorithm>
#include <cmath>

std::vector<int> sortedSquares(const std::vector<int>& nums) {
    int n = nums.size();
    std::vector<int> result(n);
    int left = 0, right = n - 1;
    
    // Fill result from back to front
    for (int i = n - 1; i >= 0; --i) {
        int leftVal = nums[left];
        int rightVal = nums[right];
        
        if (std::abs(leftVal) > std::abs(rightVal)) {
            result[i] = leftVal * leftVal;
            ++left;
        } else {
            result[i] = rightVal * rightVal;
            --right;
        }
    }
    
    return result;
}
```


***Testcases:***
```
Input: nums = [-4,-1,0,3,10]
Output: [0,1,9,16,100]
Explanation: After squaring, the array becomes [16,1,0,9,100].
After sorting, it becomes [0,1,9,16,100].
```

```
Input: nums = [-7,-3,2,3,11]
Output: [4,9,9,49,121]
```
