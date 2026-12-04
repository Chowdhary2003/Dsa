---
title: "The Celebrity Problem"
category: "02-stack-fundamentals"
pattern: "Candidate elimination"
language: "C++17"
record_type: "problem-note"
---

# The Celebrity Problem

> **Pattern:** Candidate elimination  
> **Study focus:** Eliminate one candidate per comparison, then verify the surviving candidate against everyone.

---

## Problem

Given n people and a `knows(a, b)` relationship function, find a person who is known by everyone else and who knows no one else. Return the person's index, or -1 when no such person exists.

> **Note:** This problem description was inferred from the supplied C++ implementation; the original problem statement was not included in the archive.

## Complexity

- **Time:** O(n) relationship checks.
- **Space:** O(1) auxiliary space.

## C++ Solution

**Platform dependency:** `knows(a, b)` is supplied by the judge/platform; this snippet does not define it.

```cpp
bool knows(int a, int b); // Implemented by the judge/platform.

int findCelebrity(int n) {
    if (n <= 0) return -1;

    int celebrity = 0;
    for (int i = 1; i < n; ++i) {
        if (knows(celebrity, i)) celebrity = i;
    }

    for (int i = 0; i < n; ++i) {
        if (i != celebrity && (knows(celebrity, i) || !knows(i, celebrity))) {
            return -1;
        }
    }

    return celebrity;
}
```


---

## Active-recall checkpoints

- [ ] Can I explain the **Candidate elimination** invariant without looking at the implementation?
- [ ] Can I reproduce the core algorithm from a blank editor and justify every push/pop or pointer update?
- [ ] Can I state the time and space complexity, including amortized versus worst-case costs where relevant?
- [ ] Can I test an empty input, a one-element input, duplicates/ties, and the boundary case specific to this problem?
