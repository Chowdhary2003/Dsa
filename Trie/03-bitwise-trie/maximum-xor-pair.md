# Maximum XOR of Two Numbers in an Array

**Pattern:** Greedy bit construction · prefix set  
**Difficulty:** Intermediate  
**Solution:** [`maximum_xor_pair.hpp`](../../solutions/bitwise-trie/maximum_xor_pair.hpp)

## Problem

Given a non-empty array of non-negative 32-bit signed integers, find the maximum `nums[i] XOR nums[j]`, where `0 <= i <= j < n`.

## Core idea

XOR is maximized by making the most significant differing bit equal to `1`. Build the answer from the highest relevant bit down.

At each bit:

1. Extend a mask to include all bits considered so far.
2. Store each number's masked prefix in a hash set.
3. Tentatively set the current answer bit.
4. For each prefix `p`, check whether `p XOR candidate` is also present. If so, two values can realize that candidate XOR.
5. Keep the bit only when feasible.

## Example

`nums = [3, 10, 5, 25, 2, 8]` → answer `28`, achieved by `5 XOR 25`.

## Complexity

For 31 non-sign bits:

- Expected time: `O(31 × n)`.
- Auxiliary space: `O(n)` for the prefix set.

## Pitfalls to remember

- The maintained API accepts non-negative `int` values.
- Use an unsigned mask (`uint32_t{1} << bit`) to avoid signed-shift undefined behavior.
- Bits `30..0` are sufficient for non-negative signed 32-bit integers.
- An empty or one-element input returns `0` under the `i <= j` formulation.
- The method is a greedy prefix-set technique, not a pointer-based binary Trie.

## Active-recall prompts

1. Why do we try to set the highest bit first?
2. What does the prefix set represent after applying the mask?
3. Why is `p XOR candidate` the partner prefix we test?
4. Why should signed left shifts be avoided here?
