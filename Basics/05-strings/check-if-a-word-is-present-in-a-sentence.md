---
topic: Strings
pattern: Tokenization
difficulty: beginner
language: C++17
---

# Check if a word is present in a sentence

<small>**Topic:** Strings · **Pattern:** Tokenization · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a sentence and a target word, determine whether the target appears as a complete whitespace-delimited token, not merely as a substring.

## Core idea

Read whitespace-delimited tokens and compare each token with the target. This checks whole-word equality rather than substring containment.

## C++17 solution

```cpp
#include <sstream>
#include <string>

bool isWordPresent(const std::string& sentence, const std::string& target) {
    std::istringstream words(sentence);
    std::string word;
    while (words >> word) {
        if (word == target) return true;
    }
    return false;
}
```

## Complexity

O(n) time · O(w) auxiliary space, where w is the longest token.

## Correctness intuition

Read whitespace-delimited tokens and compare each token with the target. This checks whole-word equality rather than substring containment. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty sentence, empty target, repeated words, leading/trailing whitespace, and substring-only matches.

**Implementation note:** Punctuation remains attached to a token: `word,` is not equal to `word`. The definition of a word here uses whitespace as the separator.

## Examples

### Example 1
```text
Input: str = "Geeks for Geeks", word = "Geeks" 
Output: Word is present in the sentence
```

### Example 2
```text
Input: str = "Geeks for Geeks", word = "eeks" 
Output: Word is not present in the sentence
```

## Quick revision

Try to answer these without looking at the solution:

- How is an exact word match different from `find()` substring search?
- What does the stream treat as a word separator?

## Related problems

[Count vowels in a string](../05-strings/count-vowels-in-a-string.md) · [Display the Longest Name](../05-strings/display-the-longest-name.md)
