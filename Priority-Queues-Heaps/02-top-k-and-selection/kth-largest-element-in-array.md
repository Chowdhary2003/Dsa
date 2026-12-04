---
id: kth-largest-element-in-array
topic: 02-top-k-and-selection
pattern: "Bounded min-heap"
difficulty: Medium
language: C++
source-preserved: true
review-status: see CODE-REVIEW.md
---

***Problem:***
```
Given an integer array nums and an integer k, return the kth largest element in the array.

Note that it is the kth largest element in the sorted order, not the kth distinct element.

Can you solve it without sorting?
```



***Complexity:***
```
       Time Complexity: O(n log k)
       Space Complexity: O(k)
```



***Code:***
```cpp
#include <vector>
#include <queue>
#include <functional>

int findKthLargest(const std::vector<int>& nums, int k) {
    // Min-heap to store the k largest elements
    std::priority_queue<int, std::vector<int>, std::greater<>> minHeap;

    for (int num : nums) {
        minHeap.push(num); // Add the current number
        if (minHeap.size() > k) {
            minHeap.pop(); // Remove the smallest among the k+1 elements
        }
    }

    // Top of the heap is the k-th largest element
    return minHeap.top();
}
```


***Testcases:***
```
Input: nums = [3,2,1,5,6,4], k = 2
Output: 5
```

```
Input: nums = [3,2,3,1,2,4,5,5,6], k = 4
Output: 4
```


---

## Learning checkpoint

**Pattern:** Bounded min-heap

**Core idea:** Maintain a min-heap of the k largest values while scanning the array; the heap root is the kth largest.

**Invariant to remember:** The heap size never exceeds k and contains the largest k values seen so far.

**Pitfalls and review notes:** Validate `1 <= k <= nums.size()` outside judge-guaranteed inputs. The heap approach is O(n log k) time and O(k) extra space; quickselect is an alternative when average linear time is desired.

**Active-recall question:** Why do we discard the heap root whenever its size becomes k+1?

**Suggested revision:** Explain the invariant aloud, then reproduce the core heap operations or greedy decision without looking at the saved code.
