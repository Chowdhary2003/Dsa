# Source Note Inventory

The seven Markdown files below were present in the uploaded archive. They are preserved in `original-notes/`; the maintained problem notes and solution headers are organized separately.

| Original file | Maintained note | Main treatment |
|---|---|---|
| `Implement Trie (Prefix Tree).md` | [Implement Trie](problems/01-trie-fundamentals/implement-trie.md) | Kept the three operations; added safe alphabet handling and RAII ownership |
| `Complete string.md` | [Complete String](problems/01-trie-fundamentals/complete-string.md) | Kept prefix-terminal and tie-break logic; removed owning raw pointers |
| `No.of distinct substrings.md` | [Number of Distinct Substrings](problems/02-trie-applications/distinct-substrings.md) | Kept both Trie and hash-set ideas; corrected complexity accounting |
| `Spell Checking.md` | [Spell Checking Suggestions](problems/02-trie-applications/spell-checking.md) | Made the source-implied prefix behavior explicit; fixed early-stop DFS and ownership |
| `Maximum XOR of Two Numbers in an Array.md` | [Maximum XOR of Two Numbers](problems/03-bitwise-trie/maximum-xor-pair.md) | Replaced unsafe signed bit-mask operations |
| `Maximum XOR With an Element From Array.md` | [Maximum XOR With a Limit](problems/03-bitwise-trie/maximum-xor-with-limit.md) | Added managed nodes, non-mutating input handling, safe bit width, and query validation |
| `Power set.md` | [Power Set](problems/04-backtracking/power-set.md) | Retained backtracking; clarified duplicate-value semantics and output complexity |

`original-notes/README.md` is also retained as part of the original archive snapshot.
