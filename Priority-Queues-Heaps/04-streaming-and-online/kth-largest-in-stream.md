---
id: kth-largest-in-stream
topic: 04-streaming-and-online
pattern: "Fixed-size min-heap"
difficulty: Medium
language: C++
source-preserved: true
review-status: see CODE-REVIEW.md
---

***Problem:***
```
You are part of a university admissions office and need to keep track of the kth highest test score from applicants in real-time. This helps to determine cut-off marks for interviews and admissions dynamically as new applicants submit their scores.

You are tasked to implement a class which, for a given integer k, maintains a stream of test scores and continuously returns the kth highest test score after a new score has been submitted. More specifically, we are looking for the kth highest score in the sorted list of all scores.

Implement the KthLargest class:
- KthLargest(int k, int[] nums) Initializes the object with the integer k and the stream of test scores nums.
- int add(int val) Adds a new test score val to the stream and returns the element representing the kth largest element in the pool of test scores so far.
```



***Complexity:***
```
       Time Complexity: O(n log k)
       Space Complexity: O(k)
```



***Code:***
```cpp
#include <iostream>
#include <queue>
#include <vector>

class KthLargest {
private:
    int k;
    priority_queue<int, vector<int>, greater<int>> minHeap;

public:
    // Constructor: Initializes the object with the integer k and initial stream of scores
    KthLargest(int k, vector<int>& nums) : k(k) {
        for (int num : nums) {
            add(num); // Add each number in the input list to initialize the heap
        }
    }
    
    // Method to add a new test score and return the kth largest score
    int add(int val) {
        if (minHeap.size() < k) {
            minHeap.push(val); // If heap is smaller than k, just push the new score
        } else if (val > minHeap.top()) {
            minHeap.pop();  // Remove the smallest element (top)
            minHeap.push(val); // Add the new element
        }
        
        return minHeap.top(); // The top of the heap is always the kth largest score
    }
};
```


***Testcases:***
```
Input:
["KthLargest", "add", "add", "add", "add", "add"]
[[3, [4, 5, 8, 2]], [3], [5], [10], [9], [4]]

Output: [null, 4, 5, 5, 8, 8]

Explanation:
KthLargest kthLargest = new KthLargest(3, [4, 5, 8, 2]);
kthLargest.add(3); // return 4
kthLargest.add(5); // return 5
kthLargest.add(10); // return 5
kthLargest.add(9); // return 8
kthLargest.add(4); // return 8
```

```
Input:
["KthLargest", "add", "add", "add", "add"]
[[4, [7, 7, 7, 7, 8, 3]], [2], [10], [9], [9]]

Output: [null, 7, 7, 7, 8]

Explanation:
KthLargest kthLargest = new KthLargest(4, [7, 7, 7, 7, 8, 3]);
kthLargest.add(2); // return 7
kthLargest.add(10); // return 7
kthLargest.add(9); // return 7
kthLargest.add(9); // return 8
```


---

## Learning checkpoint

**Pattern:** Fixed-size min-heap

**Core idea:** Keep only the k largest values seen so far in a min-heap of maximum size k.

**Invariant to remember:** When the heap has k elements, its top is the kth largest value among all values processed so far.

**Pitfalls and review notes:** The source code uses unqualified standard-library names without `using namespace std` or `std::` and omits `<functional>`. The API also assumes the heap has at least k values when `add` returns its top.

**Active-recall question:** Why should the heap be a min-heap rather than a max-heap when tracking the kth largest value?

**Suggested revision:** Explain the invariant aloud, then reproduce the core heap operations or greedy decision without looking at the saved code.
