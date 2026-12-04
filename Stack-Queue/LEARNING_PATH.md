# Learning Path

Work through the stages in order. The objective is to learn reusable invariants, not to finish the list as quickly as possible.

## Stage 1 — Build the data structures

Implement each structure yourself. Be able to describe the representation invariant and what changes after every operation.

- [ ] [Implement Stack Using Array](problems/01-data-structure-implementations/implement-stack-using-array.md) — Track the next free index and grow capacity without losing existing elements.
- [ ] [Implement Stack Using Linked List](problems/01-data-structure-implementations/implement-stack-using-linked-list.md) — Keep the top pointer at the head so push and pop remain constant time.
- [ ] [Implement Queue Using Array](problems/01-data-structure-implementations/implement-queue-using-array.md) — Use front, rear, and size; wrap both indices modulo capacity.
- [ ] [Implement Queue Using Linked List](problems/01-data-structure-implementations/implement-queue-using-linked-list.md) — Maintain both front and rear pointers; reset rear when the final node is removed.
- [ ] [Implement Queue Using Two Stacks — Lazy Transfer](problems/01-data-structure-implementations/implement-queue-using-two-stacks-lazy.md) — Transfer input to output only when the output stack is empty; explain amortized complexity.
- [ ] [Implement Queue Using Two Stacks — Query API](problems/01-data-structure-implementations/implement-queue-using-two-stacks-query-api.md) — Separate the enqueue/dequeue interface from the underlying two-stack invariant.
- [ ] [Implement Stack Using Two Queues](problems/01-data-structure-implementations/implement-stack-using-two-queues.md) — Reorder the queues on push so the stack top is always at the front of the active queue.
- [ ] [Implement Stack Using One Queue](problems/01-data-structure-implementations/implement-stack-using-single-queue.md) — Rotate the queue after each push so the newest value remains at the front.
- [ ] [N Stacks Using One Array](problems/01-data-structure-implementations/n-stacks-in-one-array.md) — Use one top index per stack and a free-list to allocate and recycle shared slots.
- [ ] [N Queues Using One Array](problems/01-data-structure-implementations/n-queues-using-one-array.md) — Use front/rear per queue and a free-list to allocate and recycle shared slots.

## Stage 2 — Apply stack fundamentals

Move from LIFO mechanics to parsing and elimination. Trace the stack after every input character or operation.

- [ ] [Valid Parentheses](problems/02-stack-fundamentals/valid-parentheses.md) — Use a stack of opening brackets and reject unmatched or mismatched closing brackets.
- [ ] [Balanced Parentheses](problems/02-stack-fundamentals/balanced-parentheses.md) — Push opening delimiters and match each closing delimiter against the most recent unmatched opener.
- [ ] [Sort a Stack](problems/02-stack-fundamentals/sort-a-stack.md) — Sort the remainder recursively, then insert the held value in sorted order.
- [ ] [Evaluate Reverse Polish Notation](problems/02-stack-fundamentals/evaluate-reverse-polish-notation.md) — For each operator, pop operands in the correct order; remember subtraction and division are not commutative.
- [ ] [Basic Calculator](problems/02-stack-fundamentals/basic-calculator.md) — Trace the current number, sign/operator, and saved state when entering or leaving parentheses.
- [ ] [The Celebrity Problem](problems/02-stack-fundamentals/celebrity-problem.md) — Eliminate one candidate per comparison, then verify the surviving candidate against everyone.

## Stage 3 — Master monotonic stacks

For every problem, state what order the stack maintains and the exact condition that causes a pop. Then explain how each popped index receives its answer.

- [ ] [Next Greater Element (Array)](problems/04-monotonic-stack/next-greater-element.md) — Resolve waiting elements when a larger value appears to their right.
- [ ] [Next Greater Element I](problems/04-monotonic-stack/next-greater-element-i.md) — Precompute next-greater values in the reference array, then answer subset queries.
- [ ] [Next Greater Element II](problems/04-monotonic-stack/next-greater-element-ii.md) — Simulate two passes over the array while writing answers only for original indices.
- [ ] [Next Smaller Element](problems/04-monotonic-stack/next-smaller-element.md) — Resolve waiting indices when a smaller value appears to their right.
- [ ] [Online Stock Span](problems/04-monotonic-stack/online-stock-span.md) — Remove previous prices less than or equal to today and accumulate their spans.
- [ ] [Largest Rectangle in Histogram](problems/04-monotonic-stack/largest-rectangle-in-histogram.md) — When a bar is popped, its next smaller boundary is known; derive the maximal width.
- [ ] [Maximum of Minimums for Every Window Size](problems/04-monotonic-stack/maximum-of-minimums-for-every-window-size.md) — Find each value’s maximal span as a window minimum, then propagate answers to smaller windows.
- [ ] [Sum of Subarray Minimums](problems/04-monotonic-stack/sum-of-subarray-minimums.md) — Count the subarrays for which each index is the uniquely assigned minimum.
- [ ] [Sum of Subarray Ranges](problems/04-monotonic-stack/sum-of-subarray-ranges.md) — Compute the sum of subarray maxima minus the sum of subarray minima.
- [ ] [Maximal Rectangle](problems/04-monotonic-stack/maximal-rectangle.md) — Convert each matrix row into histogram heights, then reuse largest-rectangle logic.

## Stage 4 — Queue, deque, and BFS

Distinguish FIFO traversal, monotonic deque maintenance, and level-by-level BFS.

- [ ] [Reverse Queue](problems/03-queue-and-bfs-patterns/reverse-queue.md) — Transfer all queue elements to a stack, then move them back.
- [ ] [Reverse First K Elements of a Queue](problems/03-queue-and-bfs-patterns/reverse-first-k-of-a-queue.md) — Reverse the first k items, then rotate the untouched suffix to restore its order.
- [ ] [Sliding Window Maximum](problems/03-queue-and-bfs-patterns/sliding-window-maximum.md) — Store indices in decreasing value order, expire old indices, and discard dominated values.
- [ ] [Rotting Oranges](problems/03-queue-and-bfs-patterns/rotting-oranges.md) — Start BFS from every rotten orange and process one distance layer per minute.

## Stage 5 — Greedy stack and two-pointer patterns

Identify why a local decision is safe and what information the stack or two pointers preserve.

- [ ] [Asteroid Collision](problems/05-greedy-stack-applications/asteroid-collision.md) — Track surviving objects; only a positive value followed by a negative value can collide.
- [ ] [Remove K Digits](problems/05-greedy-stack-applications/remove-k-digits.md) — Remove a larger previous digit when a smaller digit arrives and removals remain.
- [ ] [Trapping Rain Water](problems/05-greedy-stack-applications/trapping-rain-water.md) — Advance the side with the smaller boundary because its water level is determined.

## Stage 6 — Design composite data structures

Explain which structures cooperate to make every required operation efficient, and maintain their invariants after each operation.

- [ ] [Min Stack](problems/06-data-structure-design/min-stack.md) — Keep the current minimum available in constant time, including when duplicate minima are pushed.
- [ ] [LRU Cache](problems/06-data-structure-design/lru-cache.md) — Keep most-recent at the front and least-recent at the back; map each key to its list node.
- [ ] [LFU Cache](problems/06-data-structure-design/lfu-cache.md) — Track key-to-value/frequency, frequency-to-recency-list, and the current minimum frequency.

## How to pass a stage

Move on only when you can:

- Explain the invariant without reading the code.
- Rebuild the core implementation from a blank editor.
- Explain the time and space complexity, including amortised costs.
- Solve at least one edge case not shown in the note.

For monotonic-stack problems, do not advance until you can derive the pop condition and duplicate/tie policy yourself.
