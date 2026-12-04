# Valid Parenthesis String

> **Pattern:** Greedy range of possible open-parenthesis counts

## Problem / source context

Given a string s containing only three types of characters: '(', ')' and '*', return true if s is valid.

The following rules define a valid string:
- Any left parenthesis '(' must have a corresponding right parenthesis ')'.
- Any right parenthesis ')' must have a corresponding left parenthesis '('.
- Left parenthesis '(' must go before the corresponding right parenthesis ')'.
- '*' could be treated as a single right parenthesis ')' or a single left parenthesis '(' or an empty string "".

## Core idea

Track the minimum and maximum possible number of unmatched opening parentheses. '(' increases both, ')' decreases both, and '*' can decrease the minimum or increase the maximum. Clamp the minimum at zero and reject when the maximum becomes negative.

## Greedy choice and correctness

After each prefix, every feasible unmatched-open count lies within [low, high]. If high becomes negative, even treating every '*' as '(' cannot prevent an unmatched close. At the end, low == 0 means some interpretation can close all opens.

## Complexity

Time O(n); auxiliary space O(1).

## Pitfalls and assumptions

The input alphabet is exactly (, ), *. The original signature used unqualified string despite no using declaration; the upgraded version uses std::string. Reject unsupported characters rather than treating them as '*'.

## C++17 implementation

```cpp
#include <string>

class Solution {
public:
    bool checkValidString(const std::string& s) {
        int low = 0;
        int high = 0;

        for (char c : s) {
            if (c == '(') {
                ++low;
                ++high;
            } else if (c == ')') {
                --low;
                --high;
            } else if (c == '*') {
                --low;  // '*' may act as ')'
                ++high; // '*' may act as '('
            } else {
                return false;
            }

            if (high < 0) return false;
            low = std::max(low, 0);
        }
        return low == 0;
    }
};
```

## Original examples

```
Input: s = "()"
Output: true
```

```
Input: s = "(*)"
Output: true
```

```
Input: s = "(*))"
Output: true
```

## Edge cases to rehearse

Empty string; '()'; '(*)'; '(*))'; '('*many; ')*'; unmatched '('; early unmatched ')'.

## Active recall

- What do low and high bound? Why is high < 0 an immediate failure? Why is low clamped to zero?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
