---
title: "Subsequences of String"
topic: "Subsequences & subsets"
tags: ["recursion", "include-exclude", "string", "subsequence"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Subsequences of String

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Generate all non-empty subsequences of the input string while preserving character order. The recursive helper explores excluding and including each character.

## C++ Implementation

```cpp
/*

    Time complexity: O(2^N)
    Space complexity: O(N^2)

    where 'N' is the number of letters in the string 'STR'.


*/

void subsequencesHelper(string s, int index, string temp, vector<string> &ans) {

    // Push the subsequence in ans
    if (index == s.length()) {

        // If the current subsequence is not empty
        if (temp.length() != 0) {
            ans.push_back(temp);
        }

        return;
    }
    // Not including the current letter in subsequence
    subsequencesHelper(s, index + 1, temp, ans);

    temp.push_back(s[index]);
    // Including the current letter in subsequence
    subsequencesHelper(s, index + 1, temp, ans);

}

vector<string> subsequences(string str) {

    // Stores length of input string
    int n = str.length();

    // To store all the subsequences of s
    vector<string> ans;

    string temp = "";

    // Finds all possible non empty subsequences of s
    subsequencesHelper(str, 0 , temp, ans);

    return ans;
}
```

## Learning card

**Pattern:** recursion, include-exclude, string, subsequence

**What to focus on:** Explain how the index advances regardless of whether the current character is included.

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
