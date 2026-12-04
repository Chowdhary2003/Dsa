---
title: "Find all possible IP addresses"
topic: "String generation & partitioning"
tags: ["backtracking", "string-partitioning", "bounded-choice", "validation"]
language: "C++"
review_status: "not-reviewed"
code_status: "not-compiled"
---

# Find all possible IP addresses

## Original solution notes

> **Note:** The problem summary below is inferred from the supplied C++ implementation and filename; the original full problem statement was not present in the archive.

## Problem summary

Generate valid IPv4 addresses by splitting the input digit string into four segments. Each segment must be between 0 and 255 and must not contain a leading zero unless the segment is exactly 0.

## C++ Implementation

```cpp
/*
	Time Complexity  : O(1)
	Space Complexity : O(1)

*/

#include <algorithm>

// Function to check whether a part of substring
// Can form a valid IP address or not
bool check(string &s)
{
	int n = s.size();
	// If number has leading zero then return false
	if (s[0] == '0' and (n != 1))
	{
		return false;
	}

	// If number of digits greater than 3 then return false
	if (n > 3)
	{
		return false;
	}

	// Calculate value of number in decimal form
	int number = 0, base = 1;
	for (int index = n - 1; index >= 0; index--)
	{
		int digit = s[index] - '0';
		number += (digit * base);
		base *= 10;
	}

	// If number lies between 0 and 255 then return true else return false.
	return (number >= 0 and number <= 255);
}
// n denotes length of original string
int n;

// Backtracking function
void backtracking(string &s, vector<string> &answer, vector<string> &segments, int curIndex, int segmentIndex)
{

	// Base case 1 , We have found a valid IP address, add it to the answer
	if (curIndex == n && segmentIndex == 4)
	{
		string temp = segments[0] + "." + segments[1] + "." + segments[2] + "." + segments[3];
		answer.push_back(temp);
		return;
	}

	// If we have reached till the last index or segment then break the recursion as
	// This path will be invalid.
	if (segmentIndex == 4 or curIndex == n)
	{
		return;
	}

	// Declare a string to store string for current segment
	string currentString = "";

	// We have 3 choices here either go 1 or 2 or 3 steps forward and
	// Take 1 or 2 or 3 digits to current segment
	for (int steps = 0; (steps <= 2) && (steps + curIndex < n); steps++)
	{
		currentString.push_back(s[curIndex + steps]);

		// If current string is invalid then it means this path is invalid so we skip the current itertion.
		if (check(currentString) == false)
		{
			continue;
		}

		// We have found a correct a path so move to next segment
		segments[segmentIndex] = currentString;
		backtracking(s, answer, segments, curIndex + steps + 1, segmentIndex + 1);
	}
}
vector<string> generateIPAddress(string s)
{
	vector<string> answer, segments(4);
	n = s.size();
	backtracking(s, answer, segments, 0, 0);
	// Sort the answer
	sort(answer.begin(), answer.end());

	// Return the answer
	return answer;
}
```

## Learning card

**Pattern:** backtracking, string-partitioning, bounded-choice, validation

**What to focus on:** State the legal segment length/value constraints and the leading-zero rule before recursing.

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
