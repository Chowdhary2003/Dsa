---
title: "Roman to Integer & vice-versa"
category: "parsing-and-transformation"
difficulty: "Intermediate"
pattern: "Greedy symbol table"
language: "C++17"
---

# Roman to Integer & vice-versa

Part of **Parsing & String Transformation**. Difficulty is a study estimate, not an external platform rating.

## Problem

Roman numerals are represented by seven different symbols: I, V, X, L, C, D and M.

Symbol       Value
I             1
V             5
X             10
L             50
C             100
D             500
M             1000

For example, 2 is written as II in Roman numeral, just two ones added together. 12 is written as XII, which is simply X + II. The number 27 is written as XXVII, which is XX + V + II.

Roman numerals are usually written largest to smallest from left to right. However, the numeral for four is not IIII. Instead, the number four is written as IV. Because the one is before the five we subtract it making four. The same principle applies to the number nine, which is written as IX. There are six instances where subtraction is used:
- I can be placed before V (5) and X (10) to make 4 and 9. 
- X can be placed before L (50) and C (100) to make 40 and 90. 
- C can be placed before D (500) and M (1000) to make 400 and 900.

Given a roman numeral, convert it to an integer.

## Recognition cue

Convert canonical Roman numerals to integers and integers to canonical Roman numerals.

## Core idea

For parsing, subtract a symbol when it is smaller than the next; for formatting, greedily consume the largest value-symbol pair.

## Invariant to remember

The remaining numeric value decreases monotonically as each Roman token is emitted.

## Complexity

O(n) time for parsing; O(1) bounded table work for formatting (1..3999).

## Edge cases to rehearse

- Subtractive pairs
- empty input
- invalid symbols
- supported integer range.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/parsing-and-transformation/roman-numerals.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input: s = "III"
Output: 3
Explanation: III = 3.
```

```
Input: s = "LVIII"
Output: 58
Explanation: L = 50, V= 5, III = 3.
```

```
Input: s = "MCMXCIV"
Output: 1994
Explanation: M = 1000, CM = 900, XC = 90 and IV = 4.
```


---




/*

Time Complexity: O(1) 
Space Complexity: O(1)

*/


const int val[13] = {1000,900,500,400,100,90,50,40,10,9,5,4,1};
    const string rom[13] = {"M","CM","D","CD","C","XC","L","XL","X","IX","V","IV","I"};

    string intToRoman(int N) {
        string ans = "";
        for (int i = 0; N; i++)
            while (N >= val[i]) ans += rom[i], N -= val[i];
        return ans;
    }

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Roman%20to%20Integer%20%26%20vice-versa.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
