---
title: "Merge sort"
topic: "Divide & conquer, sorting & stacks"
tags: ["divide-and-conquer", "sorting", "merge", "stable-sort"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Merge sort

## Original solution notes

***Problem :***
```
Given a sequence of numbers ‘ARR’.
Your task is to return a sorted sequence of ‘ARR’ in non-descending order with help of the merge sort algorithm.
```

***Complexity :***

```
    Time Complexity : O(n * log(n))
    Space Complexity : O(n)
```


#### Recursion


```cpp
#include <vector>
using namespace std;

// Function to merge two sorted halves of an array
void merge(vector<int>& arr, int l, int m, int r) {
    int n1 = m - l + 1; // Size of the first half
    int n2 = r - m;     // Size of the second half

    vector<int> L(n1), R(n2); // Temporary arrays

    // Copy data to temporary arrays L[] and R[]
    for (int i = 0; i < n1; ++i)
        L[i] = arr[l + i];
    for (int j = 0; j < n2; ++j)
        R[j] = arr[m + 1 + j];

    // Merge the temporary arrays back into arr[l..r]
    int i = 0, j = 0, k = l; // Initial indices
    while (i < n1 && j < n2) {
        if (L[i] <= R[j]) {
            arr[k++] = L[i++];
        } else {
            arr[k++] = R[j++];
        }
    }

    // Copy the remaining elements of L[], if any
    while (i < n1) {
        arr[k++] = L[i++];
    }

    // Copy the remaining elements of R[], if any
    while (j < n2) {
        arr[k++] = R[j++];
    }
}

// Recursive function to perform merge sort
void mergeSortHelper(vector<int>& arr, int l, int r) {
    if (l < r) {
        int m = l + (r - l) / 2; // Calculate the middle point

        // Recursively sort the first and second halves
        mergeSortHelper(arr, l, m);
        mergeSortHelper(arr, m + 1, r);

        // Merge the sorted halves
        merge(arr, l, m, r);
    }
}

// Public function to start merge sort
void mergeSort(vector<int>& arr, int n) {
    mergeSortHelper(arr, 0, n - 1);
}
```

> - ![screenshot-87-6238](https://github.com/user-attachments/assets/5a8bb486-3091-47bf-97ba-ab60b3fd77ef)





#### Iterative


// Merge two sorted subarrays into a single sorted array

void merge(vector<int>& arr, int l, int m, int r)
{
    // Calculate the sizes of the two subarrays
   
    int num1 = m - l + 1;   // Stores the number of elements in the first half
   
    int num2 =  r - m;    // Stores the number of elements in the second half

    // Create temporary arrays to store the two subarrays
    vector<int> L(num1);   // Temporary array for the left subarray
    vector<int> R(num2);    // Temporary array for the right subarray

    // Copy data from arr to the temporary arrays
    for(int i = 0; i < num1; ++i) {
        L[i] = arr[l + i];
    }
    for(int j = 0; j < num2; ++j) {
        R[j] = arr[m + 1 + j];
    }

    // Merge the two temporary arrays back into arr[l..r]
    
    int i = 0; // Initial index of the first subarray
    int j = 0; // Initial index of the second subarray
    int k = l; // Initial index of the merged subarray
    while (i < num1 && j < num2)
    {
        // Compare the elements from the two subarrays and copy the smaller element to arr
        
        if (L[i] < R[j])
        {
            arr[k] = L[i];
            i++;
        }
       
        else
        {
            arr[k] = R[j];
            j++;
        }
        k++;
    }

   // Copy the remaining elements of L[], if any to array
   
    while (i < num1)
    {
        arr[k] = L[i];
        i++;
        k++;
    }

    // Copy the remaining elements of R[], if any to array

    while (j < num2)
    {
        arr[k] = R[j];
        j++;
        k++;
    }
}
  // Main function to implement merge sort
void mergeSort(vector<int>& arr, int l, int r) {
    
    // This means that there is atleast one element
    if(l < r) {
        // Find the middle point to divide the array into two halves
        int m = (l + r) / 2;
        
        // Sorting the first and second halves
        mergeSort(arr, l, m);
        mergeSort(arr, m + 1, r);
        
        // Merging the two sorted arrays
        merge(arr, l, m, r);
    }
}



***Test cases :***
```
Sample Input :
4
5 4 6 7

3
2 1 1

Sample Output :
4 5 6 7

1 1 2
```







## Learning card

**Pattern:** divide-and-conquer, sorting, merge, stable-sort

**What to focus on:** Explain the split/solve/merge recurrence and why merging equal values with <= preserves stability.

**Active recall — answer before opening the implementation:**
- [ ] State the recursive function's purpose and the meaning of every parameter.
- [ ] Write the base case and explain why it is correct.
- [ ] List the choices/transitions and show how each call makes progress.
- [ ] Identify state that must be restored after a recursive call, if applicable.
- [ ] Derive time and auxiliary-space complexity; separate output storage from working space.
- [ ] Reimplement the solution from memory and dry-run at least one edge case.

## Revision tracker

- [ ] Day 0 — Understand the pattern and implement once.
- [ ] Day 1 — Reconstruct the approach without notes.
- [ ] Day 3 — Re-solve without hints and explain complexity.
- [ ] Day 7 — Solve a variation or explain a closely related problem.
- [ ] Day 14 — Timed re-solve from a blank editor.
- [ ] Day 30 — Mixed revision; compare with related patterns.

**Review status:** Not reviewed yet. Update the front matter after validating the explanation and implementation.
