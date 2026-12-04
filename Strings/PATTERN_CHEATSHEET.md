# Pattern Cheat Sheet

Use this as a pattern-selection guide, not as a substitute for understanding each problem.

| Signal in the problem | Candidate technique | Core state / invariant | Examples in this repository |
|---|---|---|---|
| Same characters / same multiplicities | Frequency array or map | Counts balance to zero | [Valid Anagram](./problems/frequency-and-hashing/valid-anagram.md), [Ransom Note](./problems/frequency-and-hashing/ransom-note.md) |
| First item meeting a frequency condition | Count, then scan original order | Second pass preserves input order | [First Unique Character](./problems/frequency-and-hashing/first-unique-character.md) |
| One-to-one character replacement | Two directional maps | Mapping is consistent both ways | [Isomorphic Strings](./problems/frequency-and-hashing/isomorphic-strings.md) |
| Longest/shortest contiguous range with a property | Sliding window | Current window satisfies or tracks the constraint | [Longest Substring Without Repeats](./problems/sliding-window/longest-substring-without-repeats.md), [Minimum Window](./problems/sliding-window/minimum-window-substring.md) |
| Exactly K distinct values | At-most K minus at-most K-1 | Count valid suffixes ending at each right index | [Count Substrings Exactly K Distinct](./problems/sliding-window/count-substrings-exactly-k-distinct.md) |
| Fixed-size permutation/anagram window | Sliding window + frequency vectors | Window length stays equal to pattern length | [Find All Anagrams](./problems/sliding-window/find-all-anagrams.md) |
| Prefix that is also suffix | KMP prefix function | `lps[i]` is the longest proper border for the prefix ending at i | [Longest Happy Prefix](./problems/pattern-matching/longest-happy-prefix.md) |
| Search a pattern with repeated-prefix structure | KMP | On mismatch, reuse the longest proper border | [KMP](./problems/pattern-matching/kmp-search.md), [First Occurrence](./problems/pattern-matching/first-occurrence-kmp.md) |
| Match prefix against all suffix positions | Z algorithm | Reuse the current Z-box `[left, right]` | [Z Algorithm](./problems/pattern-matching/z-algorithm.md) |
| Candidate matches by rolling digest | Rabin–Karp | Update hash for one sliding window; verify matches | [Rabin–Karp](./problems/pattern-matching/rabin-karp-search.md) |
| Circular shift / rotation | Search in doubled string | Every rotation appears in `s + s` | [String Rotation](./problems/pattern-matching/string-rotation.md) |
| Nested parentheses but only depth/count needed | Balance counter | Balance equals unmatched opens in the scanned prefix | [Maximum Depth](./problems/parentheses/maximum-parentheses-depth.md), [Minimum Insertions](./problems/parentheses/minimum-parentheses-insertions.md) |
| Longest palindrome in contiguous input | Expand around centre | Every palindrome has a centre character or centre gap | [Longest Palindromic Substring](./problems/palindromes/longest-palindromic-substring.md) |
| Minimum characters prepended to make palindrome | KMP prefix function on `s + separator + reverse(s)` | Final border length is the longest palindromic prefix | [Shortest Palindrome](./problems/palindromes/shortest-palindrome.md) |
| Number represented as digits may exceed integer type | String arithmetic / normalized comparison | Process digits or compare significant digit sequences | [Add Binary](./problems/parsing-and-transformation/add-binary.md), [Compare Versions](./problems/parsing-and-transformation/compare-version-numbers.md) |
| Input has a small grammar (sign, digits, delimiters, counts) | Single-pass parser | Parser position and accumulated state are explicit | [atoi](./problems/parsing-and-transformation/string-to-integer-atoi.md), [Decrypted String](./problems/parsing-and-transformation/kth-character-decrypted-string.md) |
| Repeated timestamp queries | Hash map + sorted vector + binary search | Per-key timestamps remain sorted | [TimeMap](./problems/design-and-data-structures/time-based-key-value-store.md) |

## Quick decision rules

- **Is the answer contiguous?** Consider two pointers or a sliding window.
- **Does validity depend on counts?** Start with a frequency array/map.
- **Does the problem compare prefixes and suffixes?** Consider KMP or Z.
- **Does it ask for all pattern matches?** Consider KMP, Z, or Rabin–Karp; state collision behaviour for hashes.
- **Is only balance/depth required?** A counter may be simpler than a stack.
- **Can the input number be larger than a machine integer?** Keep it as a string and compare/compute digit-wise.
- **Does the algorithm rely on a constrained alphabet?** Record the alphabet assumption next to the frequency array.

## Three invariants worth memorizing

1. **Sliding window:** after the shrink loop, the active range satisfies the stated window condition.
2. **KMP:** the prefix-function value is the longest proper prefix that is also a suffix for the prefix processed so far.
3. **Parentheses:** the running balance is the number of unmatched opening parentheses in the processed prefix.
