# Source and editorial notes

This repository was reorganized from the supplied Stack-Queue archive. The 36 original problem entries were retained, renamed to kebab-case, and grouped by learning pattern. Their original problem material, examples, and solution variants were preserved except for targeted corrections documented below.

## Targeted corrections

- Fixed the `sstack<int>` compile typo and made headers, namespace qualification, and contribution arithmetic explicit in **Sum of Subarray Minimums**.
- Widened boundary-count multiplication to `long long` in **Sum of Subarray Ranges** to prevent intermediate `int` overflow.
- Guarded invalid window sizes in **Sliding Window Maximum**.
- Replaced the C++20 `unordered_map::contains` call in **Valid Parentheses** with a C++17-compatible lookup.
- Fixed standard-library qualification and a malformed complexity annotation in **LFU Cache**; added the required utility include.
- Fixed standard-library qualification in the array version of **Online Stock Span**.
- Avoided signed overflow when negating an asteroid value for size comparison and made **Asteroid Collision** a complete standalone implementation.
- Made both **Basic Calculator** implementations self-contained; replaced the fragile expression parser with recursive descent for precedence, parentheses, and unary signs.
- Added empty-queue checks to stack/queue adapters and the empty-grid check to **Rotting Oranges**.
- Made **Implement Stack using Linked List** self-contained with a private node type and disabled unsafe shallow copying; disabled unsafe copying in the array and linked-list queue implementations too.
- Added constructor and index validation to the multi-stack / multi-queue implementations, plus empty-input handling in **Celebrity Problem**.
- Fixed the missing class terminator in **Maximal Rectangle** and made **Balanced Parentheses** self-contained.
- Added the explicit `<climits>` dependency for **Maximum of Minimums for Every Window Size**, corrected the `O(n)` notation in **Next Greater Element II**, and fixed malformed complexity text in the single-queue stack implementation.
- Replaced non-standard `bits/stdc++.h` includes in affected snippets with standard headers where practical.

The repository includes a Markdown validator and a C++17 syntax-check script for every fenced C++ block. These checks do not execute every algorithm or validate every platform-specific wrapper; test runtime behaviour and confirm judge constraints before submission.
