# Number of Distinct Substrings

**Pattern:** Suffix Trie · shared-prefix compression · node counting  
**Difficulty:** Intermediate  
**Solution:** [`distinct_substrings.hpp`](../../solutions/trie-applications/distinct_substrings.hpp)

## Problem

Given a lowercase string `text`, count its distinct **non-empty** substrings.

## Core idea: insert every suffix

For each starting index `i`, insert the suffix `text[i..n-1]` into a Trie. Every non-root Trie node corresponds to one distinct substring: its root-to-node path spells that substring. Common prefixes are shared, so the same substring creates a node only once.

The implementation increments the answer exactly when it creates a new node.

A hash-set implementation is also included as a simple reference method. It is easier to understand, but repeatedly building/hashing substring strings is more expensive.

## Example

For `text = "aba"`, the distinct non-empty substrings are:

`"a"`, `"ab"`, `"aba"`, `"b"`, `"ba"`.

Answer: `5`.

For `text = "aaa"`, the distinct substrings are `"a"`, `"aa"`, and `"aaa"`, so the answer is `3`.

## Complexity

Let `n` be the string length.

| Approach | Time | Space |
|---|---:|---:|
| Suffix Trie | `O(n²)` | `O(n²)` nodes |
| Hash set of substrings | `O(n³)` expected character work | `O(n³)` stored characters in the worst case, across `O(n²)` entries |

The Trie visits each suffix character once, for `1 + 2 + ... + n = O(n²)` character steps. The hash-set approach may hash/copy each substring, whose lengths sum to `O(n³)`.

## Pitfalls to remember

- Do not count the root: it represents the empty string, which the problem excludes.
- Count a node once, when it is first created. Repeated paths represent repeated substrings.
- Be careful with complexity: inserting all suffixes into a Trie is `O(n²)`, not `O(n³)`.
- The implementation uses a 26-way array and therefore validates lowercase `a`–`z`.
- For very large strings, a suffix automaton or suffix array can reduce memory/time; those are different data structures and are not the implementation being taught here.

## Active-recall prompts

1. Why does every non-root node correspond to exactly one distinct substring?
2. Why are common prefixes useful?
3. Why does the hash-set version have cubic character work?
4. Why must the root not be counted?
