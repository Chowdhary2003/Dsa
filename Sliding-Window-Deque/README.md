# Sliding Window & Deque — Problem Dashboard

**15 problems · 5 topics · GitHub-only workflow**

Use this page as the single overview. Each problem name opens its note; the pattern column tells you what to recall before opening it.

**Fast navigation:** press `t` while viewing the repository to open GitHub’s **Go to file** finder, then type part of a problem title. Use `Ctrl+F` / `Cmd+F` to scan this dashboard by title or pattern.

## Topic overview

| Topic | Problems | Jump to section |
|---|---:|---|
| Fixed Window | 3 | [Open](#fixed-window) |
| Variable Window | 6 | [Open](#variable-window) |
| Counting Subarrays | 3 | [Open](#counting-subarrays) |
| Monotonic Deque | 2 | [Open](#monotonic-deque) |
| Deque Data Structure | 1 | [Open](#deque-data-structure) |

## All problems

> **Recall key:** ⬜ = first active-recall review is still pending. This reflects the status recorded in each note.

### Fixed Window

| Problem | Core pattern | Recall |
|---|---|:---:|
| [Count Distinct Element in Every K Size Window](./01-fixed-window/Count%20Distinct%20Element%20in%20Every%20K%20Size%20Window.md) | Fixed-size window + frequency map | ⬜ |
| [Maximum Points You Can Obtain from Cards](./01-fixed-window/Maximum%20Points%20You%20Can%20Obtain%20from%20Cards.md) | Fixed-size window on the complement | ⬜ |
| [Search for Anagram Substring](./01-fixed-window/Search%20for%20Anagram%20Substring.md) | Fixed-size window + character frequencies | ⬜ |

### Variable Window

| Problem | Core pattern | Recall |
|---|---|:---:|
| [Longest Repeating Character Replacement](./02-variable-window/Longest%20Repeating%20Character%20Replacement.md) | Variable-size window + frequency maximum | ⬜ |
| [Longest Substring Without Repeating Characters](./02-variable-window/Longest%20Substring%20Without%20Repeating%20Characters.md) | Variable-size window + last-seen index | ⬜ |
| [Max Consecutive Ones III](./02-variable-window/Max%20Consecutive%20Ones%20III.md) | Variable-size window + violation count | ⬜ |
| [Minimum Window Substring](./02-variable-window/Minimum%20Window%20Substring.md) | Variable-size window + frequency coverage | ⬜ |
| [Number of Substrings Containing All Three Characters](./02-variable-window/Number%20of%20Substrings%20Containing%20All%20Three%20Characters.md) | Variable-size window + count valid suffixes | ⬜ |
| [Smallest Subarray With K Distinct Elements](./02-variable-window/Smallest%20Subarray%20With%20K%20Distinct%20Elements.md) | Variable-size window + frequency map + exact distinct count | ⬜ |

### Counting Subarrays

| Problem | Core pattern | Recall |
|---|---|:---:|
| [Binary Subarrays With Sum](./03-counting-subarrays/Binary%20Subarrays%20With%20Sum.md) | Prefix sum + frequency map | ⬜ |
| [Count Number of Nice Subarrays](./03-counting-subarrays/Count%20Number%20of%20Nice%20Subarrays.md) | Transform to prefix count + frequency map | ⬜ |
| [Subarrays with K Different Integers](./03-counting-subarrays/Subarrays%20with%20K%20Different%20Integers.md) | At most K sliding window + subtraction | ⬜ |

### Monotonic Deque

| Problem | Core pattern | Recall |
|---|---|:---:|
| [Maximum in Subarrays of length K](./04-monotonic-deque/Maximum%20in%20Subarrays%20of%20length%20K.md) | Monotonic decreasing deque of indices | ⬜ |
| [Sliding Maximum](./04-monotonic-deque/Sliding%20Maximum.md) | Monotonic decreasing deque of indices | ⬜ |

### Deque Data Structure

| Problem | Core pattern | Recall |
|---|---|:---:|
| [Implement Deque](./05-deque-data-structure/Implement%20Deque.md) | Circular buffer / deque data structure | ⬜ |

## Repository layout

```text
01-fixed-window/            Problem notes
02-variable-window/         Problem notes
03-counting-subarrays/      Problem notes
04-monotonic-deque/         Problem notes
05-deque-data-structure/    Problem notes
archive/original-notes/     Preserved source notes
README.md                   This dashboard
```

## Add a problem (GitHub web only)

1. Open the matching topic folder and choose **Add file → Create new file**.
2. Add the problem note as a Markdown (`.md`) file.
3. Add one row for it in the matching topic section above, including its pattern and current review status.

Keep the topic folders as the source of truth. Do not add another loose copy of a problem at the repository root.

> **Scaling note:** GitHub Markdown does not automatically discover notes and rebuild this table. With no script, GitHub Action, or external tool, adding one dashboard row is the small manual step that keeps the overview accurate. The topic folders keep the actual notes organized as the list grows.
