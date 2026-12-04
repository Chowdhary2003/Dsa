# Solution Review

This file records substantive findings from the original archive and how the maintained repository handles them.

| Area | Finding in source note | Maintained treatment |
|---|---|---|
| Implement Trie | Array index computed directly from character; invalid input could index out of bounds | Validate lowercase insert input; invalid search/prefix queries return false |
| Complete String | Raw owning pointers had no cleanup | Replaced with vector-backed nodes; terminal-prefix checks retained |
| Distinct Substrings | Trie count complexity was stated as cubic and raw pointers/global state were used | Local vector-backed suffix Trie; counts nodes at creation; documents `O(n²)` Trie traversal and `O(n³)` hash-set reference method |
| Spell Checking | DFS returned immediately after finding a terminal word and skipped longer descendants; root pointer was advanced | Local vector-backed Trie; full subtree enumeration continues after terminal words |
| Maximum XOR Pair | Signed `1 << bit` pattern included bit 31 and can invoke undefined behavior | Uses `uint32_t` masks and bits 30..0 for non-negative signed `int` |
| Maximum XOR With Limit | Raw Trie nodes leaked; signed bit shifts; input vector was sorted in place | Vector-backed Binary Trie, bits 30..0, non-mutating `nums` parameter, original query indices preserved |
| Power Set | Core backtracking idea was sound but lacked explicit duplicate-value semantics and complexity nuance | Retained index-based subset generation; documents duplicate behavior and output-sensitive complexity |

## Validation scope

The repository includes regression tests for normal cases and important boundaries, plus a C++17 build target. Passing these tests is evidence for the covered cases, not a formal proof of all possible inputs.
