---
id: min-heap-to-max-heap
topic: 01-heap-fundamentals
pattern: "Bottom-up heapify"
difficulty: Easy
language: C++
source-preserved: true
review-status: see CODE-REVIEW.md
---

# Convert Min-Heap to Max-Heap

## Problem statement

> **Inferred summary:** Given an array representing a min-heap, convert it in place into a max-heap.
>
> The original C++ file did not include a complete problem statement; this summary is inferred from the file name and implementation.

## C++ implementation

```cpp
/*
    Time Complexity : O(N)
    Space complexity : O(log(N))

    where N is the size of the input array/heap
*/

void heapify(long *arr, int n, int currentIndex)
{
    int leftChildIndex = 2 * currentIndex + 1;
    int rightChildIndex = 2 * currentIndex + 2;
    int largestIndex = currentIndex;

    // Find the largest element among current node and its children.
    if (leftChildIndex < n && arr[leftChildIndex] > arr[currentIndex])
    {
        largestIndex = leftChildIndex;
    }
    if (rightChildIndex < n && arr[rightChildIndex] > arr[largestIndex])
    {
        largestIndex = rightChildIndex;
    }

    // In case the current node is not the largest, swap the current and smallest node.
    // Make a recursive call to the child which was the smallest after swapping.
    if (largestIndex != currentIndex)
    {
        // Swapping the value at current index and the largestIndex
        long temp = arr[currentIndex];
        arr[currentIndex] = arr[largestIndex];
        arr[largestIndex] = temp;

        // Making a recusrive call to the largest index.
        heapify(arr, n, largestIndex);
    }
}

// Converting the min heap to max heap
void minHeapToMaxHeap(long *arr, int n)
{
    // Heapifying all nodes from the bottom right
    for (int i = n / 2; i >= 0; i--)
    {
        heapify(arr, n, i);
    }
}
```


---

## Learning checkpoint

**Pattern:** Bottom-up heapify

**Core idea:** Bottom-up heap construction: call max-heapify from the last internal node toward the root.

**Invariant to remember:** After each heapify call, the subtree rooted at that index satisfies the max-heap property, assuming its child subtrees already do.

**Pitfalls and review notes:** The loop can start at `n/2 - 1`; starting at `n/2` merely processes one extra leaf. The comments incorrectly refer to a smallest node in a max-heap routine. Recursive heapify uses O(log n) call-stack space.

**Active-recall question:** Why does bottom-up heap construction run in O(n), rather than O(n log n)?

**Suggested revision:** Explain the invariant aloud, then reproduce the core heap operations or greedy decision without looking at the saved code.
