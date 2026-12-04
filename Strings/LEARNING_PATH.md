# Learning Path

The order below moves from direct scans to frequency techniques, windows, parsing, then specialized pattern algorithms. It is a suggested progression; revisit earlier stages whenever a later solution feels like memorizing code.

## Stage 1 — Build string-handling fluency

Goal: become comfortable with indexing, prefix/suffix reasoning, two pointers, and byte/character constraints.

1. [Longest Common Prefix](./problems/greedy-and-basics/longest-common-prefix.md)
2. [Is Subsequence](./problems/two-pointers/is-subsequence.md)
3. [Valid Palindrome](./problems/two-pointers/valid-palindrome.md)
4. [Beautiful String](./problems/greedy-and-basics/beautiful-string.md)
5. [Largest Odd Number in a String](./problems/parsing-and-transformation/largest-odd-number-in-string.md)
6. [Reverse Words in a String](./problems/parsing-and-transformation/reverse-words.md)

Checkpoint: explain when a two-pointer scan is enough and when a frequency table is needed.

## Stage 2 — Frequency counting and hashing

Goal: translate “same characters”, “first unique”, and “mapping” into small maintained state.

1. [Valid Anagram](./problems/frequency-and-hashing/valid-anagram.md)
2. [Ransom Note](./problems/frequency-and-hashing/ransom-note.md)
3. [First Unique Character](./problems/frequency-and-hashing/first-unique-character.md)
4. [First Non-Repeating Character](./problems/frequency-and-hashing/first-non-repeating-character.md)
5. [Isomorphic Strings](./problems/frequency-and-hashing/isomorphic-strings.md)
6. [Group Anagrams](./problems/frequency-and-hashing/group-anagrams.md)
7. [Longest Palindrome](./problems/palindromes/longest-palindrome-from-characters.md)
8. [Sort Characters By Frequency](./problems/frequency-and-hashing/sort-characters-by-frequency.md)
9. [Find All Anagrams in a String](./problems/sliding-window/find-all-anagrams.md)

Checkpoint: distinguish a frequency balance, a canonical key, and a bidirectional mapping.

## Stage 3 — Two pointers and sliding windows

Goal: maintain a valid range while advancing through the string.

1. [Longest Substring Without Repeating Characters](./problems/sliding-window/longest-substring-without-repeats.md)
2. [Count Substrings with Exactly K Distinct Characters](./problems/sliding-window/count-substrings-exactly-k-distinct.md)
3. [Minimum Window Substring](./problems/sliding-window/minimum-window-substring.md)
4. [Sum of Beauty of All Substrings](./problems/sliding-window/sum-of-substring-beauty.md)

Checkpoint: state exactly what makes a window valid, when to shrink it, and why every start/end pair is counted once.

## Stage 4 — Parentheses and structured scans

Goal: model nested structure with a balance counter rather than a stack when only counts/depth are needed.

1. [Maximum Nesting Depth of Parentheses](./problems/parentheses/maximum-parentheses-depth.md)
2. [Remove Outermost Parentheses](./problems/parentheses/remove-outermost-parentheses.md)
3. [Minimum Parentheses Insertions](./problems/parentheses/minimum-parentheses-insertions.md)

Checkpoint: explain what a positive, zero, and negative running balance means.

## Stage 5 — Parsing and string transformation

Goal: parse tokens safely and handle carry, overflow, encoding, and output construction.

1. [Add Binary](./problems/parsing-and-transformation/add-binary.md)
2. [String to Integer (atoi)](./problems/parsing-and-transformation/string-to-integer-atoi.md)
3. [Compare Version Numbers](./problems/parsing-and-transformation/compare-version-numbers.md)
4. [Roman Numerals](./problems/parsing-and-transformation/roman-numerals.md)
5. [Encode the Message (Run-Length Encoding)](./problems/parsing-and-transformation/run-length-encode.md)
6. [Count and Say](./problems/parsing-and-transformation/count-and-say.md)
7. [K-th Character of Decrypted String](./problems/parsing-and-transformation/kth-character-decrypted-string.md)
8. [Repeated String Match](./problems/pattern-matching/repeated-string-match.md)
9. [Time-Based Key-Value Store](./problems/design-and-data-structures/time-based-key-value-store.md)

Checkpoint: identify input grammar, overflow boundaries, and whether an operation can be done without materializing the whole expanded string.

## Stage 6 — Prefix functions and pattern matching

Goal: recognize when prefix/suffix overlap or repeated comparisons call for a dedicated matching algorithm.

1. [KMP Algorithm](./problems/pattern-matching/kmp-search.md)
2. [Find the First Occurrence in a String](./problems/pattern-matching/first-occurrence-kmp.md)
3. [Longest Happy Prefix](./problems/pattern-matching/longest-happy-prefix.md)
4. [Z Algorithm](./problems/pattern-matching/z-algorithm.md)
5. [Rabin–Karp](./problems/pattern-matching/rabin-karp-search.md)
6. [Check String Rotation](./problems/pattern-matching/string-rotation.md)

Checkpoint: compare the KMP prefix function, Z-box, and rolling hash. Know when hash verification is needed.

## Stage 7 — Palindrome construction and optimization

Goal: combine palindrome structure with prefix/suffix matching and carry.

1. [Longest Palindromic Substring](./problems/palindromes/longest-palindromic-substring.md)
2. [Shortest Palindrome](./problems/palindromes/shortest-palindrome.md)
3. [Next Smallest Palindrome](./problems/palindromes/next-palindrome.md)

Checkpoint: distinguish palindromic substring, palindrome constructible from a multiset, and minimum characters to prepend.

## Completion standard

A problem is learned when you can:

- Recognize the pattern before seeing the solution.
- Rebuild the main loop and invariant from a blank editor.
- Explain time and auxiliary space.
- Pass normal, boundary, and adversarial cases.
- Re-solve it after a gap without copying the old code.
