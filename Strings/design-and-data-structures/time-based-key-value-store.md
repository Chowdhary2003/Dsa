---
title: "Time Based Key-Value Store"
category: "design-and-data-structures"
difficulty: "Advanced"
pattern: "Hash map + binary search"
language: "C++17"
---

# Time Based Key-Value Store

Part of **Design & Data Structures**. Difficulty is a study estimate, not an external platform rating.

## Problem

Design a time-based key-value data structure that can store multiple values for the same key at different time stamps and retrieve the key's value at a certain timestamp.

Implement the TimeMap class:
- TimeMap() Initializes the object of the data structure.
- void set(String key, String value, int timestamp) Stores the key key with the value value at the given time timestamp.
- String get(String key, int timestamp) Returns a value such that set was called previously, with timestamp_prev <= timestamp. If there are multiple such values, it returns the value associated with the largest timestamp_prev. If there are no values, it returns "".

## Recognition cue

Store values by key and timestamp; retrieve the value with the greatest timestamp not exceeding a query.

## Core idea

Append timestamp-value pairs in increasing timestamp order and use upper_bound to find the last timestamp <= query.

## Invariant to remember

Each key's vector is sorted by timestamp, enabling binary search.

## Complexity

set O(1) amortized; get O(log k); O(total stored records) space, assuming increasing timestamps per key.

## Edge cases to rehearse

- Unknown key
- query before first timestamp
- exact timestamp
- query between timestamps
- timestamp ordering contract.

## Code

The maintained C++17 implementation is stored separately so it can be compiled and tested:

- [Open solution source](../../solutions/design-and-data-structures/time-based-key-value-store.cpp)

## Recall check

Before opening the code, answer these from memory:

1. What signal in the problem tells you this pattern applies?
2. What state must remain true after each iteration?
3. What is the main off-by-one or boundary case?
4. What is the time and auxiliary-space complexity, and why?

## Original examples

```
Input
["TimeMap", "set", "get", "get", "set", "get", "get"]
[[], ["foo", "bar", 1], ["foo", 1], ["foo", 3], ["foo", "bar2", 4], ["foo", 4], ["foo", 5]]
Output
[null, null, "bar", "bar", null, "bar2", "bar2"]

Explanation
TimeMap timeMap = new TimeMap();
timeMap.set("foo", "bar", 1);  // store the key "foo" and value "bar" along with timestamp = 1.
timeMap.get("foo", 1);         // return "bar"
timeMap.get("foo", 3);         // return "bar", since there is no value corresponding to foo at timestamp 3 and timestamp 2, then the only value is at timestamp 1 is "bar".
timeMap.set("foo", "bar2", 4); // store the key "foo" and value "bar2" along with timestamp = 4.
timeMap.get("foo", 4);         // return "bar2"
timeMap.get("foo", 5);         // return "bar2"
```

## Source provenance

The original Markdown note is preserved in [source-notes](../../source-notes/Time%20Based%20Key-Value%20Store.md). Review it when you need the original wording, alternative implementations, or platform-specific requirements.
