# Strings — Learning & Revision Repository

A structured C++17 repository for storing, understanding, practising, and revising string algorithms.

- **40 problem notes** with a maintained solution source for each problem
- **9 learning categories** organized by reusable patterns
- Pattern cues, invariants, complexity notes, edge cases, and recall prompts
- Original Markdown notes preserved under [`source-notes/`](./source-notes/)
- A compiler check and focused regression tests

## Start here

1. Follow the staged sequence in [`LEARNING_PATH.md`](./LEARNING_PATH.md).
2. Read a problem note before opening its solution source.
3. Explain the invariant and complexity aloud, then solve again without looking.
4. Track recall and review dates in [`PROGRESS.md`](./PROGRESS.md).
5. Use [`PATTERN_CHEATSHEET.md`](./PATTERN_CHEATSHEET.md) when selecting an approach.

## Problem library

| Category | Count | Index |
|---|---:|---|
| Greedy & String Basics | 2 | [Browse](./problems/greedy-and-basics/README.md) |
| Frequency Counting & Hashing | 7 | [Browse](./problems/frequency-and-hashing/README.md) |
| Two Pointers | 2 | [Browse](./problems/two-pointers/README.md) |
| Sliding Window & Substring Counting | 5 | [Browse](./problems/sliding-window/README.md) |
| Parentheses & Balance | 3 | [Browse](./problems/parentheses/README.md) |
| Palindrome Problems | 4 | [Browse](./problems/palindromes/README.md) |
| Pattern Matching | 7 | [Browse](./problems/pattern-matching/README.md) |
| Parsing & String Transformation | 9 | [Browse](./problems/parsing-and-transformation/README.md) |
| Design & Data Structures | 1 | [Browse](./problems/design-and-data-structures/README.md) |

## Code organization

```text
Strings/
├── README.md
├── LEARNING_PATH.md
├── PATTERN_CHEATSHEET.md
├── REVISION_WORKFLOW.md
├── PROGRESS.md
├── problems/                 # Learning notes and recall prompts
├── solutions/                # One C++17 source file per problem
├── source-notes/              # Original uploaded Markdown, preserved
├── templates/                 # Reusable problem and revision templates
├── tests/                     # Focused runtime regression tests
└── tools/                     # Compiler and repository checks
```

Each problem note links to its maintained `.cpp` file. The solution files are snippets (functions/classes), not complete applications with `main()`. Compile and study one solution at a time; several platform-style problems intentionally use the same class name (`Solution`).

## Validate the repository

Requirements: Python 3 and a C++17 compiler such as `g++`.

```bash
bash tools/check_cpp.sh
python3 tests/run_smoke_tests.py
python3 tools/check_links.py
```

The smoke suite targets important boundaries and regression-prone algorithms. It is not an exhaustive proof of correctness for every possible input.

See [`ASSUMPTIONS.md`](./ASSUMPTIONS.md) for alphabet, encoding, and input-contract details, and [`CODE_STANDARDS.md`](./CODE_STANDARDS.md) for implementation conventions. For a change-by-change review of corrected implementations, see [`SOLUTION_REVIEW.md`](./SOLUTION_REVIEW.md) and [`CHANGELOG.md`](./CHANGELOG.md).

## Important scope

The code treats `std::string` as a sequence of bytes. Some problems additionally assume lowercase English letters or valid formatted input; these assumptions are recorded in the relevant notes. The repository does not implement full Unicode grapheme-aware string processing.

## Revision loop

Use the spaced schedule in [`REVISION_WORKFLOW.md`](./REVISION_WORKFLOW.md): Day 0, 1, 3, 7, 14, and 30. A problem is not “revised” merely because the source was reread; attempt recall first.
