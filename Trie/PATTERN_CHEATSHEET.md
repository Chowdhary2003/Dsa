# Pattern Cheat Sheet

| Signal in the problem | Likely pattern | Key invariant / question | Repository example |
|---|---|---|---|
| Many words share prefixes | Trie | Does this node mark a complete word or only a prefix? | Implement Trie |
| Every prefix must be a valid word | Trie + terminal flags | Is every node reached along the candidate terminal? | Complete String |
| Need all words under a matched prefix | Trie + DFS | What is the deepest query prefix still present? | Spell Checking |
| Count distinct substrings | Suffix Trie | Does each new non-root node represent one unseen substring? | Distinct Substrings |
| Maximize XOR | Greedy bits / Binary Trie | Can the current answer prefix be formed by two available prefixes? | Maximum XOR Pair |
| XOR subject to a threshold | Offline queries + Binary Trie | Have all values `<= limit` been inserted and no larger value? | Maximum XOR With a Limit |
| Enumerate all subsets | Backtracking | Is `current` restored after each recursive branch? | Power Set |

## Trie node design

- **Fixed array (`26` children):** fast and compact for a known lowercase alphabet.
- **Hash map / ordered map:** useful for larger or sparse alphabets, at added per-edge overhead.
- **Terminal flag:** distinguishes a full key from a path that is only a prefix.
- **Ownership:** prefer value storage or smart pointers over unmanaged raw pointers.

## Binary Trie for XOR

For each bit from high to low:
- Prefer the opposite bit of the query value when that branch exists.
- Otherwise take the matching bit.
- For threshold-constrained queries, insert values in sorted-limit order before querying.

Use an unsigned mask when manipulating bit patterns. This repository's integer APIs constrain values to non-negative signed 32-bit integers and therefore use bits `30..0`.

## Backtracking checklist

1. Define what `current` means at function entry.
2. Record a result at the correct recursion point.
3. Choose an unused next index.
4. Recurse.
5. Undo the choice before exploring the next branch.

## Complexity traps

- A Trie lookup is `O(L)` in key length; it is not `O(1)`.
- Inserting every suffix into a Trie takes `O(n²)` character steps.
- Hashing/copying every substring costs `O(n³)` total character work in the straightforward solution.
- Enumerating all subsets and copying each one costs `O(n × 2^n)`, not merely `O(2^n)`.
- Offline query sorting contributes `O(N log N + Q log Q)` in addition to bitwise Trie operations.
