---
title: "Gender of Kth child"
topic: "Recursion fundamentals"
tags: ["recursion", "recursive-relation", "binary-tree"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Gender of Kth child

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Determine whether the k-th child in the n-th generation is Male or Female. The implementation recursively maps the child to its parent and flips the parent's gender for a second child.

## C++ Implementation

```cpp
string kthChildNthGeneration(int n, long long int k)
{
	// Base Condition
	if(n == 1 or k == 1)
	{
		return "Male";
	}
	// Parent of the Kth child of Nth generation
	long long int par = (k + 1)/2;

	// Recursively find the gender of the parent
	string parGender = kthChildNthGeneration(n - 1, par);

	// If Kth child of Nth generation is the first child of its parent
	if(k == 2 * par - 1)
	{
		return parGender;
	}
	// If Kth child of Nth generation is the second child of its parent
	else
	{
		if(parGender == "Male")
		{
			return "Female";
		}
		else
		{
			return "Male";
		}
	}
}
```

## Learning card

**Pattern:** recursion, recursive-relation, binary-tree

**What to focus on:** Write the parent-to-child recurrence and follow one small path by hand to validate the base case.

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
