# Pattern Cheat Sheet

Use this page to recognise the technique before reading a full solution.

| Pattern | Typical signal | Core invariant / idea | Common traps |
|---|---|---|---|
| Linear traversal | Count, search, reach tail | Advance one pointer until null; process each node once | Off-by-one errors; forgetting empty input |
| Dummy/sentinel node | Head may be inserted, removed or replaced | A stable node before the real head removes special cases | Returning the dummy instead of `dummy.next`; heap-allocating a temporary dummy |
| Slow and fast pointers | Middle, cycle detection, cycle entry | Move at different speeds to reveal midpoint or cycle structure | Wrong loop guard before `fast->next->next`; even-length middle convention |
| Fixed pointer gap | Nth from end | Keep a fixed distance between two pointers | Forgetting whether the gap is `n` or `n+1`; removing the head |
| Pointer reversal | Reverse list, palindrome, arithmetic carry | Save the next node before overwriting the current link | Losing the remainder of the list; failing to reconnect the reversed segment |
| Stable partition | Odd/even groups or value classes | Build ordered subchains and concatenate them | Forgetting to terminate the final tail; confusing index parity with value parity |
| Sorted merge | Merge lists, merge sort, flatten | Repeatedly choose the smaller current head | Losing a remainder; incorrect `next`/`child` link; recursive stack cost |
| Hash map + cloned nodes | Random-pointer deep copy | Create all copies first, then resolve copied relationships | Accidentally pointing a clone into the original list; handling null pointers |
| Doubly linked rewiring | Insert/delete/reverse in DLL | Keep `next` and `prev` mutually consistent | Updating only one direction; stale tail/head links |
| Heap-based k-way merge | Many sorted child chains | Keep the smallest current node from every chain in a min-heap | Pushing the wrong successor; failing to detach/rewire the output links |
| Hash map + DLL | LRU cache | Map gives average O(1) lookup; list gives O(1) recency movement/eviction | Stale iterators; evicting before handling an existing key |
| Carry propagation | Add numbers represented as digits | Process one digit at a time and carry overflow | Stopping before a final carry; lists may have different lengths |

## Before you code: choose a pattern

1. **Need a count/search?** Start with one-pass traversal.
2. **Need a middle or cycle property?** Consider slow/fast pointers.
3. **Need to remove a node near a boundary?** Consider a dummy node or fixed pointer gap.
4. **Need to change order without allocating nodes?** Consider pointer reversal or stable sublists.
5. **Need sorted output?** Reuse merge; for many sorted chains, compare pairwise merge with a heap.
6. **Need arbitrary cross-links?** Create cloned nodes before wiring relationships.

A pattern is not a substitute for proving the pointer invariant. Write down what each pointer represents before changing links.
