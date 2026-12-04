---
topic: Strings
pattern: Single-pass maximum tracking
difficulty: beginner
language: C++17
---

# Display the Longest Name

<small>**Topic:** Strings · **Pattern:** Single-pass maximum tracking · **Level:** Beginner · **Language:** C++17</small>

## Problem

Given a list of names, return every name whose length equals the maximum name length. Preserve input order.

## Core idea

Track the greatest name length seen. Clear the result when a longer name appears, and append every name tied at the current maximum.

## C++17 solution

```cpp
#include <string>
#include <vector>

std::vector<std::string> findLongestNames(
    const std::vector<std::string>& names) {
    std::size_t longest = 0;
    std::vector<std::string> result;

    for (const std::string& name : names) {
        if (name.size() > longest) {
            longest = name.size();
            result.clear();
        }
        if (name.size() == longest) result.push_back(name);
    }
    return result;
}
```

## Complexity

O(total characters) time · O(output size) auxiliary space.

## Correctness intuition

Track the greatest name length seen. Clear the result when a longer name appears, and append every name tied at the current maximum. The implementation maintains this idea throughout the scan or recursive process and returns the value only after the required input has been processed.

## Edge cases and assumptions

Empty list, one name, ties, empty strings, and names with different lengths.

**Implementation note:** All names tied for the maximum length must be returned. An empty input returns an empty result. The unused C++20 `<ranges>` include was removed; the repository targets C++17.

## Examples

### Example 1
```text
Input: arr[] = {"GeeksforGeeks", "FreeCodeCamp", "StackOverFlow",  "MyCodeSchool"}
Output: GeeksforGeeks StackOverFlow
Explanation: size of arr[0] and arr[2] i.e., 13 > size of arr[1]  and arr[3] i.e., 12
```

### Example 2
```text
Input:  arr[] = {"Akash", "Adr"}
Output: Akash
```

## Quick revision

Try to answer these without looking at the solution:

- Why must the result be cleared when a longer name appears?
- How are ties preserved?

## Related problems

[Count vowels in a string](../05-strings/count-vowels-in-a-string.md) · [Check if a word is present in a sentence](../05-strings/check-if-a-word-is-present-in-a-sentence.md)
