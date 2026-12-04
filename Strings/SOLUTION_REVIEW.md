# Solution Review Notes

This file records the most consequential differences between the maintained C++17 sources and the archived notes.

| Problem / area | Maintained change | Why it matters |
|---|---|---|
| Next Smallest Palindrome | Rewrote prefix mirroring and carry; corrected the `isPalindrome` helper to return `bool`; handles empty input. | The archived helper had the wrong return type/behaviour, and carry logic is easier to verify explicitly. |
| Exactly K Distinct Substrings | Handles `k <= 0`; passes input by reference. | Avoids invalid window behaviour and an unnecessary full-string copy. |
| K-th Decrypted Character | Parses multi-digit repeat counts and guards invalid/out-of-range queries. | Prevents an uninitialized return value when `k` is outside the decoded text. |
| KMP | Defines empty-pattern behaviour and uses C++17-safe indices. | Prevents indexing the pattern at position zero when its length is zero. |
| Version Comparison | Compares normalized revision digit strings rather than converting them to `int`. | Very long version components cannot overflow an integer accumulator. |
| First Unique / First Non-Repeating | Uses a byte-sized frequency table and handles empty input. | Avoids indexing `str[0]` on empty strings and expands the supported byte range. |
| Find All Anagrams | Handles an empty pattern and keeps the window exactly the pattern size. | Avoids negative indexing in the zero-length-window case. |
| Longest Happy Prefix | Handles empty strings before reading the final prefix-function entry. | Prevents access to `lps[-1]`. |
| Rabin–Karp | Guards pattern-longer-than-text and uses a rolling polynomial hash with byte comparison after hash matches. | Prevents out-of-bounds reads and reduces repeated hash recomputation; collision verification remains essential. |
| Shortest Palindrome | Uses an integer separator outside the byte range and handles empty input. | A literal `#` in the input can no longer collide with the separator. |
| atoi | Uses a sign-aware magnitude bound and unsigned-char-safe `<cctype>` calls. | Correctly accepts `INT_MIN` while clamping positive/negative overflow safely. |
| Longest Substring Without Repeats | Replaced `unordered_map::contains` with `find`. | Keeps the code compatible with the repository's C++17 target. |
| Z Algorithm | Adds explicit byte/sentinel separation and empty-pattern behaviour. | A separator-like input character cannot corrupt pattern matching. |
| Roman Numerals | Added the missing `intToRoman` direction and bounded its supported range. | The original titled note included only the parsing direction plus an incomplete value table. |
| TimeMap | Removed an unused comparator and documented increasing timestamps per key. | Makes the binary-search precondition explicit. |
| String argument passing | Read-only strings use `const string&` where practical. | Avoids unnecessary input copies. |

## Deliberate limitations

- Several source-platform tasks assume a constrained alphabet (usually lowercase English). Those assumptions are recorded in the corresponding notes and in `ASSUMPTIONS.md`.
- `std::string` algorithms here are byte-oriented, not Unicode-aware.
- The solution files are individual snippets and are not meant to be linked into one executable together.
- Some original statements and test sets are platform-specific; the original files remain available under `source-notes/`.
