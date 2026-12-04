# Study Roadmap

The sequence is designed to build prerequisites before introducing specialized graph algorithms. Do not try to memorize all 58 solutions independently; learn the reusable pattern and then recognize its variants.

## Phase 1 — Representation and traversal

Read [Adjacency List](../00-foundations/adjacency-list.md), [BFS Traversal](../00-foundations/bfs-traversal.md), and [DFS Traversal](../00-foundations/dfs-traversal.md). Then compare the two undirected cycle-detection notes. Be able to explain adjacency-list space, visited timing, disconnected components, and parent tracking.

**Milestone:** implement BFS and DFS from memory for both connected and disconnected graphs.

## Phase 2 — Grid and implicit graphs

Work through the grid traversal notes: [Number of Islands](../01-bfs-dfs-and-grids/number-of-islands.md), [Flood Fill](../01-bfs-dfs-and-grids/flood-fill.md), [Surrounded Regions](../01-bfs-dfs-and-grids/surrounded-regions.md), and [Number of Enclaves](../01-bfs-dfs-and-grids/number-of-enclaves.md). Then learn multi-source BFS using [01 Matrix](../01-bfs-dfs-and-grids/01-matrix.md) and [Rotting Oranges](../01-bfs-dfs-and-grids/rotting-oranges.md). Finish with state-space BFS: [Word Ladder](../01-bfs-dfs-and-grids/word-ladder.md), [Sliding Puzzle](../01-bfs-dfs-and-grids/sliding-puzzle.md), and [Snake and Ladder](../01-bfs-dfs-and-grids/snake-and-ladder.md).

**Milestone:** identify the state, transitions, source set, and meaning of one BFS level before coding.

## Phase 3 — Directed graphs and ordering

Study [Detect Cycle in a Directed Graph](../02-directed-graphs-and-topological-sort/detect-cycle-in-a-directed-graph.md), [Topological Sort](../02-directed-graphs-and-topological-sort/topological-sort.md), and [Kahn’s Algorithm](../02-directed-graphs-and-topological-sort/kahns-algorithm.md). Apply them to [Course Schedule](../02-directed-graphs-and-topological-sort/course-schedule.md), [Course Schedule II](../02-directed-graphs-and-topological-sort/course-schedule-ii.md), and [Alien Dictionary](../02-directed-graphs-and-topological-sort/alien-dictionary.md).

**Milestone:** translate a prerequisite statement into directed edges and detect whether a valid order exists.

## Phase 4 — Shortest paths

Choose by constraints, not by habit:

- Unit-weight / unweighted graph: BFS.
- Nonnegative weighted graph: Dijkstra.
- Negative edges or bounded number of edges: Bellman–Ford-style relaxation.
- All-pairs shortest paths: Floyd–Warshall for suitable graph sizes.
- Minimax path cost: Dijkstra-style relaxation with `max`, as in [Path With Minimum Effort](../03-shortest-paths/path-with-minimum-effort.md).

**Milestone:** before coding, state the weight assumptions and why the selected algorithm is valid.

## Phase 5 — DSU and spanning trees

Learn [Redundant Connection](../04-dsu-and-mst/redundant-connection.md) first, then [Kruskal’s Minimum Spanning Tree](../04-dsu-and-mst/kruskals-minimum-spanning-tree.md). Continue with [Accounts Merge](../04-dsu-and-mst/accounts-merge.md), [Number of Islands II](../04-dsu-and-mst/number-of-islands-ii.md), and the other DSU applications.

**Milestone:** implement `find` with path compression and `union` by size/rank; explain when a union changes the component count.

## Phase 6 — Connectivity and advanced patterns

Finish with [Strongly Connected Components](../05-connectivity-and-low-link/strongly-connected-components-kosaraju.md), [Articulation Points](../05-connectivity-and-low-link/articulation-points.md), and [Critical Connections](../05-connectivity-and-low-link/critical-connections-in-a-network-bridges.md). Learn the meanings of discovery time and low-link value instead of memorizing the conditions.

**Milestone:** explain why bridges use `low[child] > disc[parent]` while articulation points use `low[child] >= disc[parent]` for non-root vertices.

## Final pass

Use the [problem index](../PROBLEM_INDEX.md) to select a note at random. Without opening it, identify the pattern, write the invariant, code the core loop, state complexity, and name two edge cases. Then compare your answer with the note and mark its revision checkboxes.
