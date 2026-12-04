# Revision Cards — Active Recall

Answer each prompt with the code closed. Then check your corresponding note. Do not turn these into passive rereading.

## Implement Max Heap

**Recall:** Why does increasing a key require sift-up, while decreasing a key requires sift-down?

**Check the note:** [Implement Max Heap](./01-heap-fundamentals/implement-max-heap.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Implement a priority queue

**Recall:** What is the parent index of a zero-based heap node i, and what are its child indices?

**Check the note:** [Implement a priority queue](./01-heap-fundamentals/implement-priority-queue.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Min heap

**Recall:** After removing the root, why is the final array element moved to index 0 before sift-down?

**Check the note:** [Min heap](./01-heap-fundamentals/min-heap-implementation.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Convert Min-Heap to Max-Heap

**Recall:** Why does bottom-up heap construction run in O(n), rather than O(n log n)?

**Check the note:** [Convert Min-Heap to Max-Heap](./01-heap-fundamentals/min-heap-to-max-heap.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## K Closest Points to Origin

**Recall:** Why is a max-heap used to retain the k smallest distances?

**Check the note:** [K Closest Points to Origin](./02-top-k-and-selection/k-closest-points.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Kth Largest Element in an Array

**Recall:** Why do we discard the heap root whenever its size becomes k+1?

**Check the note:** [Kth Largest Element in an Array](./02-top-k-and-selection/kth-largest-element-in-array.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## kth largest subarray sum

**Recall:** Why does the bounded min-heap keep the smallest of the current top k at its root?

**Check the note:** [kth largest subarray sum](./02-top-k-and-selection/kth-largest-subarray-sum.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Kth smallest & largest element

**Recall:** For an ascending partition, what zero-based target index represents the kth-largest element?

**Check the note:** [Kth smallest & largest element](./02-top-k-and-selection/kth-smallest-largest-quickselect.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Maximum Sum Combination

**Recall:** Why do we only need to expand the right and down neighbors of a popped grid cell?

**Check the note:** [Maximum Sum Combination](./02-top-k-and-selection/maximum-sum-combinations.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Top K Frequent Elements

**Recall:** Why does the min-heap root represent the weakest member of the current top-k set?

**Check the note:** [Top K Frequent Elements](./02-top-k-and-selection/top-k-frequent-elements.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Connect N Ropes With Minimum Cost

**Recall:** Why is merging the two shortest ropes optimal at each step?

**Check the note:** [Connect N Ropes With Minimum Cost](./03-k-way-merge-and-aggregation/connect-n-ropes-minimum-cost.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Merge K Sorted Arrays

**Recall:** Why does the heap never need more than one active element per input array?

**Check the note:** [Merge K Sorted Arrays](./03-k-way-merge-and-aggregation/merge-k-sorted-arrays.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Merge k Sorted Lists

**Recall:** Why is it sufficient to keep at most one candidate node from each list in the heap?

**Check the note:** [Merge k Sorted Lists](./03-k-way-merge-and-aggregation/merge-k-sorted-lists.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Find Median from Data Stream

**Recall:** Why is the median available from one or two heap tops without sorting the entire stream?

**Check the note:** [Find Median from Data Stream](./04-streaming-and-online/find-median-from-data-stream.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Kth Largest Element in a Stream

**Recall:** Why should the heap be a min-heap rather than a max-heap when tracking the kth largest value?

**Check the note:** [Kth Largest Element in a Stream](./04-streaming-and-online/kth-largest-in-stream.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Hand of Straights

**Recall:** Why must each new group start with the smallest card value that still has positive frequency?

**Check the note:** [Hand of Straights](./05-greedy-scheduling/hand-of-straights.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Minimum Number of Refueling Stops

**Recall:** Why is choosing the largest fuel amount among all stations already passed safe, even though the car did not stop there when it passed?

**Check the note:** [Minimum Number of Refueling Stops](./05-greedy-scheduling/minimum-refueling-stops.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---

## Task Scheduler

**Recall:** What do `(maxFrequency - 1) * (cooldown + 1) + numberOfMaxFrequencyTasks` represent?

**Check the note:** [Task Scheduler](./05-greedy-scheduling/task-scheduler.md)

**Reproduce:** Write the key invariant and the operation that restores it.

---
