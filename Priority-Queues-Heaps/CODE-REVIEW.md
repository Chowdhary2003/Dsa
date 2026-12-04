# Code Review — Priority Queues & Heaps

This review distinguishes **confirmed correctness/compile issues** from **assumption-dependent caveats**. Original snippets are retained in the problem notes. Corrected examples are placed in `reference/` rather than silently rewriting the source.

## High-priority fixes

| Problem | Finding | Impact | Recommended action |
|---|---|---|---|
| Kth smallest & largest element | The partition code can access pointer positions after they cross; the kth-largest wrapper uses `k-1` although its partition order is ascending. Invalid k is not safely handled. | Incorrect answers / undefined behavior | Use `reference/quickselect.cpp`; target `k-1` for kth-smallest and `n-k` for kth-largest. |
| Task Scheduler | Empty input is not handled. With no tasks, `max_freq` is 0 and the frame formula can return a positive value. | Incorrect empty-input result | Return 0 before computing the frequency formula; see `reference/task-scheduler.cpp`. |
| Top K Frequent Elements | The third saved testcase lists `[-1]` as output, but the correct top two are `[1,2]` (both occur four times). | Misleading test data | Correct the expected output to `[1,2]` (or `[2,1]`). |
| Kth Largest Element in a Stream | Uses `priority_queue`, `vector`, and `greater` without `std::` qualification or a `using` declaration; `<functional>` is not included explicitly. | Standalone compilation failure | Add `<functional>`, qualify standard names, and state that a kth value must exist when `top()` is read. |
| Connect N Ropes With Minimum Cost | Uses unqualified standard-library names and `greater` without explicitly including `<functional>`. | Standalone compilation failure | Add `<functional>` and use `std::priority_queue`, `std::vector`, and `std::greater`. |
| Hand of Straights | Uses `vector`, `unordered_map`, and algorithms without namespace qualification or a `using` declaration. | Standalone compilation failure | Add explicit `std::` qualification (or an intentional using declaration). |
| Implement a priority queue | Uses `vector`, `swap`, and `INT_MIN` without explicit headers / namespace setup. | Standalone compilation failure | Add `<vector>`, `<algorithm>` or `<utility>`, `<climits>`, and explicit `std::` names. |
| Min heap | Uses `std::vector`, `std::swap`, and `std::out_of_range` without including their defining headers. | Standalone compilation failure | Add `<vector>`, `<utility>` (or `<algorithm>`) and `<stdexcept>`. |
| Find Median from Data Stream | Uses `std::greater` without explicitly including `<functional>`. Also adds two `int` values before converting to `double`. | Portability / overflow risk | Include `<functional>` and compute `(static_cast<double>(lowerTop) + upperTop) / 2.0`. |

## Complexity and contract corrections

| Problem | Original note | More precise statement |
|---|---|---|
| Maximum Sum Combination | `O((n + m) log n + k log k)`; `O(k)` space | Sorting both arrays costs `O(n log n + m log m)`. Each of up to k popped states can generate at most two states; heap and `set` operations are logarithmic in the explored state count. A useful bound is `O(n log n + m log m + k log k)` time and `O(k)` auxiliary state, assuming k is not larger than the number of pairs. Guard empty arrays and `k <= 0`; the current function sorts inputs in place. |
| Merge K Sorted Arrays | `O(k² log k)` and mixed space expression | If there are N total values and k source arrays: `O(N log k)` time, `O(k)` heap space, plus `O(N)` output. `reserve(k*k)` is only justified when each array has exactly k elements. Add `<functional>` for `std::greater`. |
| Implement Max Heap | `initializeHeap()` marked O(1) | `vector::clear()` destroys the stored elements and should not generally be advertised as O(1) in element count. The heap's backing storage is O(n). |
| Implement a priority queue | Space listed as O(1) | O(1) is the auxiliary space for a sift operation; the heap itself stores O(n) values. |
| Kth largest subarray sum | Two `getKthLargest` functions in one file | The alternatives cannot coexist in the same translation unit because their signatures are identical. Put each approach in a separate file or rename one. Validate k and consider `long long` sums for larger constraints. |
| K Closest Points to Origin | Squared distance uses `int` | Safe under the common small-coordinate constraints, but use `long long` for general coordinate ranges to avoid multiplication overflow. |
| Convert Min-Heap to Max-Heap | Loop begins at `n/2` | Correct but does one unnecessary leaf heapify. The last internal index is `n/2 - 1`. Comments also say "smallest" in a max-heap routine; clarify this to "largest". |

## Assumption-dependent notes

- **Minimum Number of Refueling Stops:** Stations must be sorted by position. The algorithm uses current reachable distance and is correct under that ordering.
- **Find Median from Data Stream:** `findMedian()` assumes at least one value has been added.
- **Kth Largest Element in a Stream:** `minHeap.top()` assumes at least k values have been supplied. Many judge contracts guarantee this; document it if used elsewhere.
- **Maximum Sum Combination:** Both inputs must be non-empty before `(0,0)` is inserted. The source mutates both vectors by sorting them descending.
- **Merge k Sorted Lists:** The solution reuses input nodes; callers should understand the ownership/lifetime implications.
- **Hand of Straights:** `groupSize` must be positive. If not guaranteed by the problem contract, guard `groupSize <= 0` before modulo.
- **All judge-style snippets:** A snippet can depend on a platform-provided class or node definition. Do not call it standalone-compilable unless it includes all required definitions and headers.

## Validation status

- All 18 notes have been retained and reorganized.
- Every note now has metadata and a learning checkpoint.
- Two confirmed logic defects have corrected, compile-ready reference implementations: Quickselect and Task Scheduler.
- Repository structure and Markdown links are checked by `scripts/validate_repository.py`.
- This does **not** claim that all original judge snippets have been compiled against their platform-specific interfaces.
