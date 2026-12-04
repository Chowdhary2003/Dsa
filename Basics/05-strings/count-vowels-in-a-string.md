---
topic: Strings
pattern: Character classification · iteration and recursion
difficulty: beginner
language: C++17
---

# Count vowels in a string

<small>**Topic:** Strings · **Pattern:** Character classification · iteration and recursion · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a string, count the occurrences of the vowels a, e, i, o, and u, case-insensitively. Both iterative and recursive methods are shown.

## Core idea

Normalize each character to lowercase and count a/e/i/o/u. The iterative version scans in a loop; the recursive version counts the current character plus the suffix result.

## C++17 solution

```cpp
#include <cctype>
#include <string>

bool isVowel(char ch) {
    const unsigned char value = static_cast<unsigned char>(ch);
    switch (std::tolower(value)) {
        case 'a': case 'e': case 'i': case 'o': case 'u': return true;
        default: return false;
    }
}

std::size_t countVowelsIterative(const std::string& text) {
    std::size_t count = 0;
    for (char ch : text) {
        if (isVowel(ch)) ++count;
    }
    return count;
}

std::size_t countVowelsRecursiveHelper(const std::string& text,
                                       std::size_t index) {
    if (index == text.size()) return 0;
    return (isVowel(text[index]) ? 1U : 0U)
         + countVowelsRecursiveHelper(text, index + 1);
}

std::size_t countVowelsRecursive(const std::string& text) {
    return countVowelsRecursiveHelper(text, 0);
}
```

## Complexity

O(n) time · O(1) iterative auxiliary space; O(n) recursive call-stack space.

## Correctness intuition

Normalize each character to lowercase and count a/e/i/o/u. The iterative version scans in a loop; the recursive version counts the current character plus the suffix result. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty string, uppercase vowels, lowercase vowels, punctuation, digits, and strings without vowels.

**Implementation note:** Pass characters to `std::tolower` as `unsigned char` to avoid undefined behavior for negative signed-char values. This ASCII-oriented solution does not count accented vowels.

## Examples

### Example 1
```text
Input : abc de
Output : 2
```

### Example 2
```text
Input : geeksforgeeks portal
Output : 7
```

### Example 3
```text
Input: text = "AEIOU"
Output: 5
```

### Example 4
```text
Input: text = "rhythm"
Output: 0
```

## Quick revision

Try to answer these without looking at the solution:

- Why cast to `unsigned char` before calling `tolower`?
- What is the recursive base case?

## Related problems

[Check if a word is present in a sentence](../05-strings/check-if-a-word-is-present-in-a-sentence.md) · [Display the Longest Name](../05-strings/display-the-longest-name.md)
