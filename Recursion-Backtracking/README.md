# Recursion & Backtracking — Problem Notebook

A structured C++ notebook for **storing solutions, learning reusable patterns, and revising them through active recall**.

- **39 problem notes** across 6 topic groups.
- Existing problem statements, code snippets, examples, and embedded references have been retained in the individual notes.
- Every note now has searchable metadata, a learning card, active-recall prompts, and a spaced-revision tracker.
- Code snippets are reference material; they have **not** been compiled or algorithmically re-audited in this reorganization.

## Start here

1. [Pattern map](PATTERN_MAP.md) — choose a problem by the technique it teaches.
2. [Revision workflow](REVISION_WORKFLOW.md) — use a repeatable learning and recall cycle.
3. [Problem template](templates/PROBLEM_TEMPLATE.md) — keep future notes consistent.
4. [Contribution guide](CONTRIBUTING.md) — naming, metadata, code, and note-quality rules.

## Problem index

### Recursion fundamentals (5)

- [Count Good Numbers](problems/01-recursion-fundamentals/count-good-numbers.md)
- [Gender of Kth child](problems/01-recursion-fundamentals/gender-of-kth-child.md)
- [Pow(x, n)](problems/01-recursion-fundamentals/power-x-n.md)
- [String to Integer (atoi)](problems/01-recursion-fundamentals/string-to-integer-atoi.md)
- [Tower of Hanoi](problems/01-recursion-fundamentals/tower-of-hanoi.md)

### Subsequences & subsets (9)

- [Check if there exists a subsequence with sum K](problems/02-subsequences-and-subsets/check-subsequence-sum-k.md)
- [Count all subsequences with sum K](problems/02-subsequences-and-subsets/count-subsequences-sum-k.md)
- [Print all subsequences or Power Set](problems/02-subsequences-and-subsets/print-all-subsequences-power-set.md)
- [Return Subsets Sum to K](problems/02-subsequences-and-subsets/subsets-sum-k.md)
- [Subsequences of String](problems/02-subsequences-and-subsets/subsequences-of-string.md)
- [Subset sum equals to target](problems/02-subsequences-and-subsets/subset-sum-target.md)
- [Subsets](problems/02-subsequences-and-subsets/subsets.md)
- [Subsets II](problems/02-subsequences-and-subsets/subsets-ii.md)
- [Sum of subsets](problems/02-subsequences-and-subsets/sum-of-subsets.md)

### Combinations & permutations (8)

- [Combination Sum](problems/03-combinations-and-permutations/combination-sum.md)
- [Combination Sum II](problems/03-combinations-and-permutations/combination-sum-ii.md)
- [Combination Sum III](problems/03-combinations-and-permutations/combination-sum-iii.md)
- [Letter Combinations of a Phone Number](problems/03-combinations-and-permutations/letter-combinations-phone-number.md)
- [Permutation Sequence](problems/03-combinations-and-permutations/permutation-sequence.md)
- [Permutations](problems/03-combinations-and-permutations/permutations.md)
- [Unique combinations](problems/03-combinations-and-permutations/unique-combinations.md)
- [Unique combinations sum to target](problems/03-combinations-and-permutations/unique-combinations-sum-target.md)

### String generation & partitioning (7)

- [Expression Add Operators](problems/04-string-generation-and-partitioning/expression-add-operators.md)
- [Find all possible IP addresses](problems/04-string-generation-and-partitioning/restore-ip-addresses.md)
- [Generate all binary strings without consecutive 1's](problems/04-string-generation-and-partitioning/binary-strings-without-consecutive-ones.md)
- [Generate binary strings of length 'N'](problems/04-string-generation-and-partitioning/generate-binary-strings.md)
- [Generate Parentheses](problems/04-string-generation-and-partitioning/generate-parentheses.md)
- [Palindrome Partitioning](problems/04-string-generation-and-partitioning/palindrome-partitioning.md)
- [Word Break](problems/04-string-generation-and-partitioning/word-break.md)

### Constraint-based backtracking (5)

- [M Coloring Problem](problems/05-constraint-backtracking/m-coloring-problem.md)
- [N-Queens](problems/05-constraint-backtracking/n-queens.md)
- [Rat in a Maze](problems/05-constraint-backtracking/rat-in-a-maze.md)
- [Sudoku Solver](problems/05-constraint-backtracking/sudoku-solver.md)
- [Word Search](problems/05-constraint-backtracking/word-search.md)

### Divide & conquer, sorting & stacks (5)

- [Find element in two merged arrays](problems/06-divide-and-conquer-and-stacks/kth-element-two-sorted-arrays.md)
- [Merge sort](problems/06-divide-and-conquer-and-stacks/merge-sort.md)
- [Quick sort](problems/06-divide-and-conquer-and-stacks/quick-sort.md)
- [Reverse a stack (recursion)](problems/06-divide-and-conquer-and-stacks/reverse-stack-recursion.md)
- [Sort a stack (recursion)](problems/06-divide-and-conquer-and-stacks/sort-stack-recursion.md)

## Repository layout

```text
.
├── problems/                 # One Markdown note per problem, grouped by topic
├── templates/                # Reusable note template
├── scripts/                  # Repository quality checks
├── PATTERN_MAP.md             # Pattern-first navigation
├── REVISION_WORKFLOW.md       # Study and spaced-repetition workflow
├── CONTRIBUTING.md            # Rules for adding/updating notes
└── README.md                  # Main index
```

## Quality checks

Run the repository checker from the repository root:

```bash
python3 scripts/check_repo.py
```

The checker validates note metadata, Markdown code-fence balance, and local links. It does not compile C++ snippets or prove algorithmic correctness.
