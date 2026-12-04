# DSA Graphs — Learning & Revision Repository

A structured C++ graph-algorithms notebook designed for **understanding, implementation practice, and spaced revision**. The Markdown note is the canonical home for each algorithm: problem, idea, code, complexity, pitfalls, and recall questions.

## Start here

1. [Study roadmap](docs/STUDY_ROADMAP.md) — follow the concepts in prerequisite order.
2. [Pattern selector](docs/PATTERN_SELECTOR.md) — choose the right graph technique from problem constraints.
3. [Revision system](docs/REVISION_SYSTEM.md) — turn notes into active recall and implementation practice.
4. [Problem index](PROBLEM_INDEX.md) — search all notes by pattern.
5. [Repository audit](docs/REPOSITORY_AUDIT.md) — known gaps and maintenance decisions.

## Topic map

- [Foundations & Graph Representation](./00-foundations/README.md) — 5 notes. Start here: graph vocabulary, adjacency lists, traversal basics, and cycle detection in undirected graphs.
- [BFS, DFS & Grid Traversal](./01-bfs-dfs-and-grids/README.md) — 16 notes. Reachability, connected regions, multi-source BFS, and shortest paths in unweighted or implicit state graphs.
- [Directed Graphs & Topological Ordering](./02-directed-graphs-and-topological-sort/README.md) — 8 notes. Directed-cycle detection, dependency ordering, safe states, and leaf-removal techniques.
- [Shortest-Path Algorithms](./03-shortest-paths/README.md) — 10 notes. Choose an algorithm by edge weights, graph structure, and whether one source or all pairs are needed.
- [Disjoint Set Union & Spanning Trees](./04-dsu-and-mst/README.md) — 11 notes. Connectivity under edge additions, component merging, cycle detection, and minimum spanning trees.
- [Connectivity & Low-Link Algorithms](./05-connectivity-and-low-link/README.md) — 5 notes. Strong connectivity, mother vertices, articulation points, and bridges.
- [Backtracking & Tree-Related Notes](./06-backtracking-and-tree-related/README.md) — 3 notes. Constraint search on graphs and the small set of BST reference notes.

## Recommended workflow

**Learn:** read the problem and core idea; trace the code by hand; explain why the algorithm is correct.  
**Store:** keep one canonical note per problem/pattern, with constraints, complexity, pitfalls, and code.  
**Recall:** close the note, reproduce the core idea and implementation, then compare against the saved version.  
**Revise:** use the checkboxes in each note and the [revision system](docs/REVISION_SYSTEM.md).

## Repository conventions

- Language: C++ snippets; several are online-judge methods and rely on platform-provided types or signatures. A complete standalone `main()` is not guaranteed.
- Language baseline: use **C++17** for examples that use structured bindings, generic lambdas, and other modern syntax.
- Indexing: always check whether a problem uses 0-based or 1-based node labels.
- Complexity: distinguish total space from auxiliary space, and state assumptions (connected graph, nonnegative weights, grid adjacency, etc.).
- Code changes: keep the algorithm explanation and tests in the same note; avoid maintaining duplicate code copies.
- Images: some original problem examples still refer to external GitHub attachment URLs.

## Maintenance

Run the repository checker from the root:

```bash
python3 tools/check_repo.py
```

Use [the problem template](templates/PROBLEM_TEMPLATE.md) when adding a new note.
