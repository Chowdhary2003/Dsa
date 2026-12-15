# Spell Checking Suggestions

**Pattern:** Trie · longest matched prefix · DFS enumeration  
**Difficulty:** Intermediate  
**Solution:** [`spell_checking.hpp`](../../solutions/trie-applications/spell_checking.hpp)

## Behavior represented by the supplied note

The source note implies this behavior: build a Trie from a lowercase dictionary, then find the longest prefix of the query that is present as a Trie path and collect dictionary words below that prefix. If the query is already a complete dictionary word, return an empty suggestion list.

The original traversal stopped as soon as it reached a terminal word, which prevented longer words below that same node from being collected. The maintained implementation continues the DFS after recording a terminal word.

## Core idea

1. Insert dictionary words into a Trie.
2. Walk the query from the root until its next character edge is missing or the query ends.
3. If the entire query is a terminal word, return no suggestions.
4. Otherwise, DFS from the deepest node reached and collect all terminal words below it.
5. Traverse child edges from `a` to `z` so results are lexicographically ordered.

## Example

Dictionary: `{"cat", "car", "cart", "dog"}`

- Query `"cat"` → `[]` because it is already a dictionary word.
- Query `"ca"` → `["car", "cart", "cat"]`.
- Query `"can"` → `["car", "cart", "cat"]`; the longest matched query prefix is `"ca"`.

## Complexity

Let `D` be the total number of characters in the dictionary, `Q` the query length, and `R` the total characters visited/emitted while enumerating suggestions.

- Build: `O(D)`.
- Find matched prefix: `O(Q)`.
- Collect suggestions: `O(R)` traversal work, plus the cost of copying output strings.
- Trie storage: `O(26 × D)` child slots in this fixed-array representation.

## Important interpretation note

“Spell checking” can mean several different products: edit-distance ranking, one-character substitutions, or prefix autocomplete. This repository preserves the prefix-based behavior implied by the supplied source. It does **not** implement Levenshtein distance or rank suggestions by edit distance.

## Pitfalls to remember

- Keep the root pointer/index unchanged while walking the query.
- Recording a word must not stop traversal; longer dictionary words may share that prefix.
- A terminal query is treated as correctly spelled and returns no suggestions.
- The implementation ignores dictionary entries containing non-lowercase characters and returns no suggestions for a non-lowercase query.
- DFS output order is lexicographic because children are visited alphabetically.

## Active-recall prompts

1. What is the longest matched prefix when the query first diverges at character `i`?
2. Why should collecting a terminal word not necessarily return from DFS?
3. Does this implementation rank by edit distance?
4. Why are duplicate dictionary entries returned only once?
