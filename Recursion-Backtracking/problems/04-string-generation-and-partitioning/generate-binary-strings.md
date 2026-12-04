---
title: "Generate binary strings of length 'N'"
topic: "String generation & partitioning"
tags: ["backtracking", "binary-string-generation", "fixed-length-choice"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Generate binary strings of length 'N'

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Generate all binary strings of length N that do not contain two consecutive 1s. The implementation sorts the generated strings before returning them.

## C++ Implementation

```cpp
void generateStringHelper(int N, string &str, int ind, vector<string> &ans) {
    
    if (ind == N) {
        // Terminate binary string and push it to the answer vector.
        ans.push_back(str);

        return;
    }

    // If the previous character is '1', then we put only '0' at the end of the string.
    // For example, if str = "01", then the new string would be "010".
    if (str[ind - 1] == '1') {
        str[ind] = '0';
        generateStringHelper(N, str, ind + 1, ans);
    }

    // If the previous character is '0', then we put both '1' and '0' at the end of the string.
    // For example, if str = "00", then the new string would be "001" and "000".
    if (str[ind - 1] == '0') {
        str[ind] = '0';
        generateStringHelper(N, str, ind + 1, ans);
        str[ind] = '1';
        generateStringHelper(N, str, ind + 1, ans);
    }
}

vector<string> generateString(int N) {
    vector<string> ans;
    if (N == 0) {
        return ans;
    }
    // Create a string with N elements.
    string str(N, '0');

    // First character is '0'.
    str[0] = '0';

    generateStringHelper(N, str, 1, ans);

    // First character is '1'.
    str[0] = '1';

    generateStringHelper(N, str, 1, ans);
    sort(ans.begin(), ans.end());

    return ans;
}
```

## Learning card

**Pattern:** backtracking, binary-string-generation, fixed-length-choice

**What to focus on:** Identify the two choices at each position and the exact condition for emitting a completed string.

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
