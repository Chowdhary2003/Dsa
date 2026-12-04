# Pattern map

Use this page to navigate by **the reasoning pattern**, not just by problem title. A single problem may teach more than one pattern; the groups below indicate its most useful first connection.

## Choose / exclude and subsequence trees

- [Check if there exists a subsequence with sum K](problems/02-subsequences-and-subsets/check-subsequence-sum-k.md)
- [Count all subsequences with sum K](problems/02-subsequences-and-subsets/count-subsequences-sum-k.md)
- [Print all subsequences or Power Set](problems/02-subsequences-and-subsets/print-all-subsequences-power-set.md)
- [Subsequences of String](problems/02-subsequences-and-subsets/subsequences-of-string.md)
- [Subset sum equals to target](problems/02-subsequences-and-subsets/subset-sum-target.md)
- [Return Subsets Sum to K](problems/02-subsequences-and-subsets/subsets-sum-k.md)
- [Sum of subsets](problems/02-subsequences-and-subsets/sum-of-subsets.md)
- [Subsets](problems/02-subsequences-and-subsets/subsets.md)
- [Subsets II](problems/02-subsequences-and-subsets/subsets-ii.md)

## Combination construction and duplicate control

- [Combination Sum](problems/03-combinations-and-permutations/combination-sum.md)
- [Combination Sum II](problems/03-combinations-and-permutations/combination-sum-ii.md)
- [Combination Sum III](problems/03-combinations-and-permutations/combination-sum-iii.md)
- [Unique combinations](problems/03-combinations-and-permutations/unique-combinations.md)
- [Unique combinations sum to target](problems/03-combinations-and-permutations/unique-combinations-sum-target.md)
- [Letter Combinations of a Phone Number](problems/03-combinations-and-permutations/letter-combinations-phone-number.md)

## Permutations and ordering

- [Permutations](problems/03-combinations-and-permutations/permutations.md)
- [Permutation Sequence](problems/03-combinations-and-permutations/permutation-sequence.md)

## Constraint-driven backtracking

- [Generate Parentheses](problems/04-string-generation-and-partitioning/generate-parentheses.md)
- [Generate binary strings of length 'N'](problems/04-string-generation-and-partitioning/generate-binary-strings.md)
- [Generate all binary strings without consecutive 1's](problems/04-string-generation-and-partitioning/binary-strings-without-consecutive-ones.md)
- [N-Queens](problems/05-constraint-backtracking/n-queens.md)
- [M Coloring Problem](problems/05-constraint-backtracking/m-coloring-problem.md)
- [Sudoku Solver](problems/05-constraint-backtracking/sudoku-solver.md)
- [Rat in a Maze](problems/05-constraint-backtracking/rat-in-a-maze.md)
- [Word Search](problems/05-constraint-backtracking/word-search.md)

## String partitioning and expression search

- [Palindrome Partitioning](problems/04-string-generation-and-partitioning/palindrome-partitioning.md)
- [Find all possible IP addresses](problems/04-string-generation-and-partitioning/restore-ip-addresses.md)
- [Expression Add Operators](problems/04-string-generation-and-partitioning/expression-add-operators.md)
- [Word Break](problems/04-string-generation-and-partitioning/word-break.md)

## Divide and conquer / recursive data structures

- [Pow(x, n)](problems/01-recursion-fundamentals/power-x-n.md)
- [Count Good Numbers](problems/01-recursion-fundamentals/count-good-numbers.md)
- [Merge sort](problems/06-divide-and-conquer-and-stacks/merge-sort.md)
- [Quick sort](problems/06-divide-and-conquer-and-stacks/quick-sort.md)
- [Reverse a stack (recursion)](problems/06-divide-and-conquer-and-stacks/reverse-stack-recursion.md)
- [Sort a stack (recursion)](problems/06-divide-and-conquer-and-stacks/sort-stack-recursion.md)
- [Tower of Hanoi](problems/01-recursion-fundamentals/tower-of-hanoi.md)
- [Find element in two merged arrays](problems/06-divide-and-conquer-and-stacks/kth-element-two-sorted-arrays.md)

## Recursive relations and parsing

- [Gender of Kth child](problems/01-recursion-fundamentals/gender-of-kth-child.md)
- [String to Integer (atoi)](problems/01-recursion-fundamentals/string-to-integer-atoi.md)

## Quick pattern cues

- **Include / exclude:** each input position creates a decision; useful for subsequences and subsets.
- **Start-index loop:** build combinations while controlling reuse with the next starting index.
- **Same-depth duplicate skip:** sort first, then skip equal choices at the same recursive level.
- **Choose / explore / undo:** mutate path state, recurse, and restore it before trying the next choice.
- **Constraint check + pruning:** reject a partial state as soon as it cannot lead to a valid answer.
- **Partition and recurse:** choose a valid next segment, then solve the remaining suffix.
- **Divide and conquer:** split the input, solve smaller instances, and combine their results.
- **Memoization opportunity:** when the same recursive state is reached repeatedly, consider caching its result.

When revising, explain why a problem belongs to its pattern family and identify the small change that would make it a different family.
