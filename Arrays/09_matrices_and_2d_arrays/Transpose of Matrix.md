---
title: "Transpose of Matrix"
topic: "09_matrices_and_2d_arrays"
language: cpp
review_status: unassessed
content_status: solution-only
---
# Transpose of Matrix

> Converted from the original standalone C++ source. The implementation is preserved verbatim.

## Complexity

The original source does not document complexity. Add an analysis after reviewing the algorithm.

## C++ solution

```cpp
void transpose(vector<vector<int>>& matrix, int n)
{ 
    for (int i = 0; i < n; i++) {
        for (int j = i; j < n; j++) {
            swap(matrix[i][j], matrix[j][i]);
        }
    }
}
```

## Review notes

- The original source text is preserved in the code block.
- Check judge-provided headers, types, and function signatures before standalone compilation.
- Add the problem statement, intuition, dry run, and test cases after confirming the original problem requirements.
