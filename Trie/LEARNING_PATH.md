# Learning Path

Follow the order below. Each stage introduces one reusable idea before combining it with the next.

## Stage 1 — Trie mechanics

1. [Implement Trie](problems/01-trie-fundamentals/implement-trie.md)
2. [Complete String](problems/01-trie-fundamentals/complete-string.md)

**You should be able to:** implement insert/search/prefix lookup without notes; explain why a terminal marker is necessary; validate the alphabet safely.

## Stage 2 — Trie traversal and aggregation

3. [Spell Checking Suggestions](problems/02-trie-applications/spell-checking.md)
4. [Number of Distinct Substrings](problems/02-trie-applications/distinct-substrings.md)

**You should be able to:** walk to the longest existing prefix; enumerate a subtree with DFS; explain why each non-root suffix-Trie node represents a distinct substring.

## Stage 3 — Bitwise optimization

5. [Maximum XOR of Two Numbers](problems/03-bitwise-trie/maximum-xor-pair.md)
6. [Maximum XOR With a Limit](problems/03-bitwise-trie/maximum-xor-with-limit.md)

**You should be able to:** reason from the most significant bit; implement a binary Trie; explain offline sorting and the eligible-values invariant.

## Stage 4 — Related recursion pattern

7. [Power Set](problems/04-backtracking/power-set.md)

**You should be able to:** state the recursion invariant; draw the recursion tree; explain the output-sensitive `O(n × 2^n)` complexity.

## Mastery checkpoints

- **Checkpoint A:** implement Trie insert/search/startsWith in 15 minutes without looking.
- **Checkpoint B:** solve Complete String and explain tie-breaking.
- **Checkpoint C:** derive the distinct-substring count without memorizing the code.
- **Checkpoint D:** explain why greedy XOR chooses the opposite bit and implement offline queries.
- **Checkpoint E:** write power-set backtracking and prove that each index-subset appears exactly once.

Do not advance merely because code compiles. Advance when you can explain the key invariant, boundary cases, and complexity from memory.
