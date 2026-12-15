---
title: "Balanced Parentheses"
category: "02-stack-fundamentals"
pattern: "Delimiter matching"
language: "C++17"
record_type: "problem-note"
---

# Balanced Parentheses

> **Pattern:** Delimiter matching  
> **Study focus:** Push opening delimiters and match each closing delimiter against the most recent unmatched opener.

---

## Problem

The implementation checks whether the delimiters in an expression are balanced. Opening parentheses, square brackets, and curly braces must be closed by the matching type in the correct order.

> **Note:** This problem description was inferred from the supplied C++ implementation; the original problem statement was not included in the archive.

## Complexity

- **Time:** O(n), one pass over the expression.
- **Space:** O(n) worst case for unmatched opening delimiters.

## C++ Solution

```cpp
#include <stack>
#include <string>

bool isValidParenthesis(const std::string& expression) {
    std::stack<char> st;

    for (char ch : expression) {
        if (ch == '(' || ch == '[' || ch == '{') {
            st.push(ch);
        } else {
            if (st.empty()) return false;
            const char top = st.top();
            st.pop();

            if ((ch == ')' && top != '(') ||
                (ch == ']' && top != '[') ||
                (ch == '}' && top != '{')) {
                return false;
            }
        }
    }

    return st.empty();
}
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Delimiter matching** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
