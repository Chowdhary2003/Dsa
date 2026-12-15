---
title: "Reverse Words in a String"
category: "parsing-and-transformation"
difficulty: "Foundational"
pattern: "Tokenize + reverse"
language: "C++17"
---

# Reverse Words in a String

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

Reverse the given string word-wise. The last word in the given string should come at 1st place, the last-second word at 2nd place, and so on. Individual words should remain as it is.

## Recognition cue

Reverse the order of words while preserving each word's internal character order.

## Core idea

Tokenize on whitespace, reverse the word list, and join with a single space.

## Invariant to remember

The output contains the original tokens in reverse order; whitespace is normalized to one space between words.

## Complexity

O(n) time, O(n) extra space.

## Edge cases to rehearse

- Leading/trailing spaces
- repeated whitespace
- empty string
- punctuation inside words.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/reverse-words.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Sample Input 1:
Welcome to Coding Ninjas
Sample Output 1:
Ninjas Coding to Welcome
```

```
Sample Input 2:
Always indent your code
Sample Output 2:
code your indent Always
```

------------------------------------------------------------------------------------------------------------------------


***Problem:***
```
Given an input string s, reverse the order of the words.

A word is defined as a sequence of non-space characters. The words in s will be separated by at least one space.

Return a string of the words in reverse order concatenated by a single space.
```

> [!Note] 
> s may contain leading or trailing spaces or multiple spaces between two words. The returned string should only have a single space separating the words. Do not include any extra spaces.




***Complexity:***
```
       Time Complexity: O(N)
       Space Complexity: O(N)

```



***Code:***
```cpp
string reverseWords(const string& s) {
    istringstream stream(s); // Tokenizes string by whitespace
    vector<string> words;
    string word;

    // Extract words, automatically skipping multiple spaces
    while (stream >> word) {
        words.push_back(word);
    }

    // Reverse the order of words
    reverse(words.begin(), words.end());

    // Pre-allocate result to avoid repeated reallocations (optional but efficient)
    string result;
    result.reserve(s.size());

    // Concatenate words with single space
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) result += ' ';
        result += words[i];
    }

    return result;
}
```


***Testcases:***
```
Input: s = "the sky is blue"
Output: "blue is sky the"
```
```
Input: s = "  hello world  "
Output: "world hello"
Explanation: Your reversed string should not contain leading or trailing spaces.
```
```
Input: s = "a good   example"
Output: "example good a"
Explanation: You need to reduce multiple spaces between two words to a single space in the reversed string.
```

## Alternative retained in the source archive

The original note contained two equivalent stream-tokenization implementations. The maintained source uses the first implementation; the second remains available in the [original note](../../source-notes/Reverse%20String%20Word%20Wise.md). Both normalize whitespace to one space between output words.

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Reverse%20String%20Word%20Wise.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
