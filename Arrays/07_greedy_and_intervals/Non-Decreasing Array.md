---
title: "Non-Decreasing Array"
topic: "07_greedy_and_intervals"
language: cpp
review_status: unassessed
content_status: problem-context-present
---
***Problem***

```
You have been given an integer array/list 'ARR' of size 'N'. Write a solution to check if it could become non-decreasing by modifying at most 1 element.

We define an array as non-decreasing, if ARR[i] <= ARR[i + 1] holds for every i (0-based) such that (0 <= i <= N - 2).
```


***Complexity :***
```
    Time Complexity : O(N)
    Space Complexity : O(1)
```


***Code***
```cpp
#include <vector>

bool canBeNonDecreasing(vector<int>& arr) {
    int n = arr.size();
    int modificationCount = 0;

    for (int i = 0; i < n - 1; ++i) {
        if (arr[i] > arr[i + 1]) {
            if (++modificationCount > 1) return false;

            // Handle corner cases carefully
            if (i == 0 || arr[i - 1] <= arr[i + 1]) {
                arr[i] = arr[i + 1];  // Modify current element
            } else {
                arr[i + 1] = arr[i];  // Modify next element
            }
        }
    }
    return true;
}
```



***Testcases :***

```
Sample Input 1 :
3
8 4 6
3
8 4 2
Sample Output 1 :
true
false
Explanation to Sample Input 1 :
For Test Case 1 we can have a possible non-decreasing array : 2 4 6
Where only the element at index 0 has been modified.

For Test Case 2 there is no possible way to make the array non-decreasing by modifying at most 1 element.
```

```
Sample Input 2 :
6
-2 7 -1 0 1 2
5
-10 10 0 10 3
Sample Output 2 :
true
false
Explanation to Sample Input 2 :
For Test Case 1 we can have a possible non-decreasing array : -2 -2 -1 0 1 2
Where only the element at index 1 has been modified

For Test Case 2 there is no possible way to make the array non-decreasing by modifying at most 1 element.
```
