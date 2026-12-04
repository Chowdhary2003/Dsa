---
title: "Basic Calculator"
category: "02-stack-fundamentals"
pattern: "Expression parsing and stack state"
language: "C++17"
record_type: "problem-note"
---

# Basic Calculator

> **Pattern:** Expression parsing and stack state  
> **Study focus:** Trace the current number, sign/operator, and saved state when entering or leaving parentheses.

---

## Problem
```
Given a string s representing a valid expression, implement a basic calculator to evaluate it, and return the result of the evaluation.

Note: You are not allowed to use any built-in function which evaluates strings as mathematical expressions, such as eval().
```



## Complexity
```
       Time Complexity: O(n)
       Space Complexity: O(n)
```


Supports only + and - operators

### C++ implementation
```cpp
#include <iostream>
#include <stack>
#include <string>
#include <cctype> // for isdigit and isspace
#include <vector>

int calculate(const std::string& s) {
    std::stack<int> stk; // Stack to keep previous results
    int result = 0;       // Current evaluated result
    int num = 0;          // Current number being parsed
    int sign = 1;         // Current sign: 1 for '+', -1 for '-'

    for (size_t i = 0; i < s.length(); ++i) {
        char ch = s[i];

        if (std::isdigit(ch)) {
            num = num * 10 + (ch - '0'); // Build multi-digit numbers
        } 
        else if (ch == '+') {
            result += sign * num;
            num = 0;
            sign = 1;
        } 
        else if (ch == '-') {
            result += sign * num;
            num = 0;
            sign = -1;
        } 
        else if (ch == '(') {
            // Save current state
            stk.push(result);
            stk.push(sign);
            // Reset for new sub-expression
            result = 0;
            sign = 1;
        } 
        else if (ch == ')') {
            result += sign * num;
            num = 0;
            int prev_sign = stk.top(); stk.pop();
            int prev_result = stk.top(); stk.pop();
            result = prev_result + prev_sign * result;
        }
        // Ignore spaces
    }

    result += sign * num; // Last number, if any
    return result;
}
```


Supports + - * / operators

```cpp
#include <cctype>
#include <string>

class Solution {
public:
    int calculate(const std::string& expression) {
        std::size_t index = 0;
        return static_cast<int>(parseExpression(expression, index));
    }

private:
    static void skipSpaces(const std::string& expression, std::size_t& index) {
        while (index < expression.size() &&
               std::isspace(static_cast<unsigned char>(expression[index]))) {
            ++index;
        }
    }

    static long long parseExpression(const std::string& expression, std::size_t& index) {
        long long value = parseTerm(expression, index);

        while (true) {
            skipSpaces(expression, index);
            if (index == expression.size() || expression[index] == ')') break;

            const char op = expression[index++];
            const long long rhs = parseTerm(expression, index);
            value = (op == '+') ? value + rhs : value - rhs;
        }

        return value;
    }

    static long long parseTerm(const std::string& expression, std::size_t& index) {
        long long value = parseFactor(expression, index);

        while (true) {
            skipSpaces(expression, index);
            if (index == expression.size() ||
                expression[index] == ')' || expression[index] == '+' || expression[index] == '-') {
                break;
            }

            const char op = expression[index++];
            const long long rhs = parseFactor(expression, index);
            value = (op == '*') ? value * rhs : value / rhs;
        }

        return value;
    }

    static long long parseFactor(const std::string& expression, std::size_t& index) {
        skipSpaces(expression, index);

        int sign = 1;
        while (index < expression.size() &&
               (expression[index] == '+' || expression[index] == '-')) {
            if (expression[index] == '-') sign = -sign;
            ++index;
            skipSpaces(expression, index);
        }

        long long value = 0;
        if (index < expression.size() && expression[index] == '(') {
            ++index;
            value = parseExpression(expression, index);
            skipSpaces(expression, index);
            if (index < expression.size() && expression[index] == ')') ++index;
        } else {
            while (index < expression.size() &&
                   std::isdigit(static_cast<unsigned char>(expression[index]))) {
                value = value * 10 + (expression[index] - '0');
                ++index;
            }
        }

        return sign * value;
    }
};
```


## Test cases
```
Input: s = "1 + 1"
Output: 2
```

```
Input: s = " 2-1 + 2 "
Output: 3
```

```
Input: s = "(1+(4+5+2)-3)+(6+8)"
Output: 23
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Expression parsing and stack state** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
