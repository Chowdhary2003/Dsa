---
title: "Valid Parentheses"
category: "02-stack-fundamentals"
pattern: "Delimiter matching"
language: "C++17"
record_type: "problem-note"
---

# Valid Parentheses

> **Pattern:** Delimiter matching  
> **Study focus:** Use a stack of opening brackets and reject unmatched or mismatched closing brackets.

---

## Problem
```
Given a string s containing just the characters '(', ')', '{', '}', '[' and ']', determine if the input string is valid.

An input string is valid if:
1. Open brackets must be closed by the same type of brackets.
2. Open brackets must be closed in the correct order.
3. Every close bracket has a corresponding open bracket of the same type.
```



## Complexity
```
       Time Complexity: O(n)
       Space Complexity: O(n) in worst case, O(1) average
```



### C++ implementation
```cpp
#include <stack>
#include <string>
#include <unordered_map>

bool isValid(const std::string& s) {
    std::stack<char> stk;

    // Map closing brackets to their corresponding opening brackets
    static const std::unordered_map<char, char> bracketPairs{
        {')', '('},
        {']', '['},
        {'}', '{'}
    };
    
    for (char ch : s) {
        const auto match = bracketPairs.find(ch);
        if (match == bracketPairs.end()) {
            // The input contract contains only bracket characters, so this is an opener.
            stk.push(ch);
        } else {
            // Closing bracket: check stack top.
            if (stk.empty() || stk.top() != match->second) {
                return false;
            }
            stk.pop();
        }
    }
    
    // If stack empty, all brackets matched properly
    return stk.empty();
}
```


## Test cases
```
Input: s = "()"
Output: true
```

```
Input: s = "()[]{}"
Output: true
```

```
Input: s = "(]"
Output: false
```

```
Input: s = "([])"
Output: true
```

```
Input: s = "([)]"

Output: false
```


## Test cases
```
Sample Input :
[()]{}{[()()]()}

Sample Output :
Balanced

Explanation Of the Sample Input :
There is always an opening brace before a closing brace i.e. '{' before '}', '(' before '), '[' before ']'.
So the 'S' is Balanced.
```

```
Sample Input :
[[}[
Sample Output :
Not Balanced
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Delimiter matching** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
