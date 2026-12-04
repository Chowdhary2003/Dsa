# Repository Audit & Upgrade Notes

## What changed

- Reorganized the 58 source notes into seven topic folders with a consistent learning order.
- Added a root README, topic-level indexes, a master problem index, a pattern selector, a study roadmap, and a revision workflow.
- Standardized problem notes around problem/concept, core idea, complexity, C++ implementation, examples, pitfalls, active-recall questions, related notes, and revision checks.
- Normalized titles and file names for predictable Markdown links. The note originally named **“Shortest path in DAC”** is retitled to match its actual code: an undirected, unweighted BFS solution built from an edge list. The note named **“No.of distinct islands”** is also retitled: its code counts 8-directionally connected components and does not compare island shapes.
- Preserved the original examples and external image references where present.

## Corrections made

- Flood Fill: marks cells when pushed onto the stack, preventing duplicate pending entries.
- Number of Islands: corrected the worst-case iterative DFS stack bound to O(m × n).
- Find Eventual Safe States: added the missing <functional> include and std namespace qualification via using directive.
- Kahn’s algorithm: replaced non-standard variable-length array with std::vector for C++17 portability.
- Cheapest Flights Within K Stops: replaced the unclear priority-queue/min-stops pruning with bounded Bellman–Ford relaxations that explicitly enforce at most K + 1 edges.
- Number of Islands II: made repeated land-add queries idempotent.


## Known gaps and cautions

1. **BST placeholder:** the uploaded `Bst.md` contained only an empty C++ code fence. It is retained as an explicitly incomplete placeholder; no solution was invented.
2. **Judge-style snippets:** many files contain only a method/class, not a complete program. Some platforms supply types such as `Node`, headers, or a driver. Treat them as reference snippets, not all as standalone compilable `.cpp` files.
3. **Indexing conventions differ:** for example, the undirected BFS cycle-detection snippet uses 1-based labels, while other notes use 0-based labels. Check the input contract before reuse.
4. **C++ portability:** the Kahn’s algorithm VLA was fixed, but other snippets may still rely on platform headers or judge conventions. Compile each selected snippet in the target environment.
5. **External images:** some original examples reference GitHub-hosted attachments. They are not stored inside this archive and may disappear if the remote links change.
6. **Algorithm validation:** the repository is a study notebook, not a CI-tested library. The checker validates structure and internal links; it does not prove algorithm correctness or compile all online-judge snippets.

## Validation performed

- The repository checker passes across all Markdown files and relative links.
- C++17 syntax checks passed for the updated Flood Fill, Eventual Safe States, Kahn’s algorithm, Cheapest Flights, Number of Islands II, M-Coloring, and 8-directional island-counting snippets.
- Small behavior checks passed for the bounded-stop flight examples and repeated island-add queries.
- The remaining judge-style snippets were not all compiled or exhaustively tested; platform signatures and constraints still need to be checked when reused.

## Suggested next improvements

- Add a dedicated BST fundamentals note with the chosen node definition and operations.
- Add small, locally runnable tests for reusable templates (BFS, DFS, DSU, Dijkstra, Bellman–Ford, and topological sort).
- For each algorithm, record the exact problem platform/signature and constraints when known.
- When adding a new solution, include at least one adversarial edge case and state whether the input is mutated.
