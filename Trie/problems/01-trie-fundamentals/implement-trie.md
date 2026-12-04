# Implement Trie (Prefix Tree)

**Pattern:** Trie fundamentals · exact lookup · prefix lookup  
**Difficulty:** Core data-structure implementation  
**Solution:** [`implement_trie.hpp`](../../solutions/trie-fundamentals/implement_trie.hpp)

## Problem

Implement a `Trie` with three operations:

- `insert(word)`: store a word.
- `search(word)`: report whether the complete word was inserted.
- `startsWith(prefix)`: report whether at least one inserted word begins with the prefix.

The implementation in this repository supports lowercase English letters (`a`–`z`).

## Core idea

Each node represents a prefix. Its 26 child links represent the next possible lowercase letter. A separate `is_word_end` flag distinguishes a complete stored word from a prefix that merely leads to longer words.

For example, after inserting `apple`, the path `a → p → p` exists, but `app` is not a complete word until it is inserted separately.

## Invariant

After every insertion, the root-to-node path spells a prefix of an inserted word. `is_word_end` is true **only** when that exact path is an inserted word.

## Operations

1. Start at the root.
2. For each character, follow its child edge; create the edge during insertion when absent.
3. `search` succeeds only when the final node exists and is marked as a word end.
4. `startsWith` succeeds when the final node exists, regardless of its word-end flag.

Empty-string behavior is well-defined: inserting `""` marks the root as a word; `search("")` is then true. `startsWith("")` is always true because the root exists.

## Complexity

Let `L` be the length of the input word or prefix.

| Operation | Time | Extra space |
|---|---:|---:|
| `insert` | `O(L)` | `O(L)` new nodes in the worst case |
| `search` | `O(L)` | `O(1)` |
| `startsWith` | `O(L)` | `O(1)` |

The Trie stores up to `O(26 × total characters)` child slots with this fixed-array representation.

## Example

Operations: `insert("apple")`, `search("apple")`, `search("app")`, `startsWith("app")`, `insert("app")`, `search("app")`.

Results: `true`, `false`, `true`, `true`.

## Pitfalls to remember

- Do not confuse “path exists” with “word exists.”
- Never index a 26-element array before checking that the character is in `a`–`z`.
- In this implementation, invalid insert input throws `std::invalid_argument`; invalid queries return `false`.
- `std::unique_ptr` gives automatic ownership and cleanup; do not manually `delete` Trie nodes.

## Active-recall prompts

1. Why is a terminal flag needed if the path itself already exists?
2. What should `search("app")` return after inserting only `"apple"`?
3. How does `startsWith` differ from `search`?
4. What is the complexity in terms of key length, not number of stored words?
