---
title: "String to Integer (atoi)"
topic: "Recursion fundamentals"
tags: ["recursion", "string-parsing", "overflow", "state"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# String to Integer (atoi)

## Original solution notes

***Problem:***
```
Implement the myAtoi(string s) function, which converts a string to a 32-bit signed integer.

The algorithm for myAtoi(string s) is as follows:
Whitespace: Ignore any leading whitespace (" ").
Signedness: Determine the sign by checking if the next character is '-' or '+', assuming positivity if neither present.
Conversion: Read the integer by skipping leading zeros until a non-digit character is encountered or the end of the string is reached. If no digits were read, then the result is 0.
Rounding: If the integer is out of the 32-bit signed integer range [-2^31, 2^31 - 1], then round the integer to remain in the range. Specifically, integers less than -2^31 should be rounded to -2^31, and integers greater than 2^31 - 1 should be rounded to 2^31 - 1.

Return the integer as the final result.
```



***Complexity:***
```
       Time Complexity: O(n)
       Space Complexity: O(1)
```



***Code:***
```cpp

#include <string>
#include <climits>

int myAtoi(const std::string& s) {
    int i = 0;
    int n = s.length();
    
    // Skip leading whitespace
    while (i < n && std::isspace(s[i])) {
        ++i;
    }

    // Handle sign
    int sign = 1;
    if (i < n && (s[i] == '+' || s[i] == '-')) {
        sign = (s[i] == '-') ? -1 : 1;
        ++i;
    }

    // Convert digits
    long result = 0;  // Use long to detect overflow before assigning to int
    while (i < n && std::isdigit(s[i])) {
        int digit = s[i++] - '0';

        // Check for overflow
        if (result > (INT_MAX - digit) / 10) {
            return (sign == 1) ? INT_MAX : INT_MIN;
        }

        result = result * 10 + digit;
    }

    return static_cast<int>(sign * result);
}

```


***Testcases:***
```
Input: s = " -042"

Output: -42

Explanation:
Step 1: "   -042" (leading whitespace is read and ignored)
          ^
Step 2: "   -042" ('-' is read, so the result should be negative)
             ^
Step 3: "   -042" ("042" is read in, leading zeros ignored in the result)
```

```
Input: s = "words and 987"

Output: 0

Explanation:
Reading stops at the first non-digit character 'w'.
```

## Learning card

**Pattern:** recursion, string-parsing, overflow, state

**What to focus on:** Track the current index, sign, and accumulated value; identify where overflow must be checked.

**Active recall — answer before opening the implementation:**
- [ ] State the recursive function's purpose and the meaning of every parameter.
- [ ] Write the base case and explain why it is correct.
- [ ] List the choices/transitions and show how each call makes progress.
- [ ] Identify state that must be restored after a recursive call, if applicable.
- [ ] Derive time and auxiliary-space complexity; separate output storage from working space.
- [ ] Reimplement the solution from memory and dry-run at least one edge case.

## Revision tracker

- [ ] Day 0 — Understand the pattern and implement once.
- [ ] Day 1 — Reconstruct the approach without notes.
- [ ] Day 3 — Re-solve without hints and explain complexity.
- [ ] Day 7 — Solve a variation or explain a closely related problem.
- [ ] Day 14 — Timed re-solve from a blank editor.
- [ ] Day 30 — Mixed revision; compare with related patterns.

**Review status:** Not reviewed yet. Update the front matter after validating the explanation and implementation.
