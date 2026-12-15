# Complete String

**Pattern:** Trie · prefix validity · lexicographic tie-break  
**Difficulty:** Core application  
**Solution:** [`complete_string.hpp`](../../solutions/trie-fundamentals/complete_string.hpp)

## Problem

Given a list of words, return the longest word for which every non-empty prefix is also present in the list. If several valid words share the maximum length, return the lexicographically smallest. Return `"None"` if there is no valid word.

The solution assumes lowercase English letters.

## Core idea

Insert every word into a Trie and mark word endings. A candidate is complete only if, while walking its characters from the root, **every node reached is a word ending**.

This makes the check direct: a path existing is not enough; each prefix must itself be a dictionary word.

## Algorithm

1. Insert all words into the Trie.
2. For each original word, walk its path from the root.
3. After moving to each character node, check its terminal flag.
4. Reject the candidate immediately if an edge is absent or the node is not terminal.
5. Among valid candidates, prefer greater length; for equal lengths, prefer lexicographically smaller text.

## Example

Input: `{"n", "ni", "nin", "ninj", "ninja", "ninga"}`

`"ninja"` is complete because `"n"`, `"ni"`, `"nin"`, `"ninj"`, and `"ninja"` all exist. `"ninga"` is rejected because `"ning"` is missing.

Output: `"ninja"`.

## Complexity

Let `S` be the sum of the lengths of all words, and `W` the number of words.

- Building the Trie: `O(S)` time.
- Checking all candidates: `O(S)` time.
- Trie storage: `O(26 × S)` child slots in the fixed-array implementation.
- The answer scan uses `O(1)` extra space beyond the Trie and answer string.

## Pitfalls to remember

- A prefix node must be marked as a complete word; merely having a path is insufficient.
- Apply the lexicographic tie-break only when lengths are equal.
- The empty string is not considered a valid answer.
- The implementation ignores words containing characters outside `a`–`z`; keep input within the stated alphabet.

## Active-recall prompts

1. Why can this problem not be solved by checking only whether the full candidate exists?
2. When should the lexicographic comparison run?
3. What is the difference between a Trie path and a terminal Trie node?
