# DSA Basics — C++17

A focused repository for **storing, understanding, practising, and revising beginner DSA patterns**. It contains 34 problem notes reorganized by concept, with consistent C++17 examples and explicit edge-case/overflow contracts.

## Start here

1. Read the [learning roadmap](ROADMAP.md) and follow its concept order rather than browsing alphabetically.
2. Open a problem from the [topic index](INDEX.md).
3. Before reading the solution, state the approach and complexity in your own words.
4. Implement it from memory, then compare your code with the note and test the listed edge cases.
5. Record the attempt and next review date in [progress tracker](PROGRESS.md).
6. Use the [revision system](REVISION.md) for spaced retrieval.

## Repository map

```text
.
├── 01-fundamentals/          # Conditions, comparisons, safe arithmetic
├── 02-mathematics/           # Digits, primes, factorials, GCD/LCM, formulas
├── 03-recursion/             # Base cases, call order, recursive output
├── 04-arrays-and-matrices/   # Traversal, counting, partitioning, matrices
├── 05-strings/               # Tokenization and character processing
├── templates/                # Reusable problem and revision-note templates
├── scripts/                  # Repository checks
├── INDEX.md                  # Full topic index
├── ROADMAP.md                # Suggested learning order
├── PROGRESS.md               # Manual completion/revision tracker
├── REVISION.md               # Spaced-repetition workflow
└── CONTRIBUTING.md           # Rules for adding or updating notes
```

## Conventions

- **Language:** ISO C++17. Each note is a focused function-level solution, not a full application with `main()`.
- **Complexity:** Time and auxiliary space are stated separately. Output storage and recursion stack are called out where relevant.
- **Correctness:** Input assumptions, edge cases, and overflow limits are written beside the solution.
- **Learning:** Every note includes recall questions. Try them before looking back at the code.
- **Source of truth:** The Markdown note is canonical. Do not keep a second, drifting copy of the same solution elsewhere.

## Validate code snippets

The repository includes a syntax-checker for every fenced `cpp` block. It requires Python 3 and a C++17 compiler such as `g++` or `clang++`.

```bash
python3 scripts/check_cpp_snippets.py
```

Or run:

```bash
make check
```

Representative runtime checks are also available:

```bash
python3 scripts/test_examples.py
# or
make test
```

The syntax check covers every snippet; runtime checks exercise representative normal, boundary, and error cases. Continue using each note's examples and edge cases when practising.

## Scope

This repository intentionally stays focused on the current 34 beginner problems. It does not add unrelated frameworks, external dependencies, or a heavy build system. New topics should be added only when they complete a learning sequence or solve a real gap.
