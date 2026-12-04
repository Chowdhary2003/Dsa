# Pattern Selector

Start with the graph’s structure and the exact quantity being optimized.

| Problem signal | First pattern to consider | Key condition |
|---|---|---|
| Visit all reachable vertices / count components | DFS or BFS | Connectivity / reachability |
| Shortest number of edges | BFS | Every edge has equal unit cost |
| Many starting cells spread at once | Multi-source BFS | All sources begin at distance 0 |
| Directed dependencies / valid order | Topological sort | The dependency graph must be a DAG |
| Detect a cycle in an undirected graph | DFS/BFS + parent | Ignore the edge used to enter the current vertex |
| Detect a cycle in a directed graph | 3-state DFS or Kahn | A back edge / incomplete topological order |
| Nonnegative weighted shortest path | Dijkstra | No negative edge weights |
| Negative weights / negative-cycle detection | Bellman–Ford | Relax edges V−1 times, then check once more |
| Shortest paths between every pair | Floyd–Warshall | O(V³) time and O(V²) space are acceptable |
| Fewest transfers / bounded number of edges | BFS or bounded Bellman–Ford | Define the state and what one level/round means |
| Dynamic connectivity / merging components | DSU | Edges are added; components only merge |
| Minimum spanning tree | Kruskal or Prim | Undirected weighted graph |
| Bridge / articulation point | Low-link DFS | Discovery time and low-link reachability |
| Strongly connected components | Kosaraju or Tarjan | Directed graph |
| Assign colors under adjacency constraints | Backtracking | Try, validate, recurse, undo |

## Shortest-path decision checklist

1. **Are all edges unit cost?** Use BFS.
2. **Are edge weights nonnegative?** Dijkstra is appropriate.
3. **Can edges be negative?** Consider Bellman–Ford.
4. **Need all-pairs answers?** Consider Floyd–Warshall when the graph size permits.
5. **Is the cost a maximum edge/value along the path rather than a sum?** Adapt relaxation to the bottleneck objective (for example, `max(current, nextEdge)`).
6. **Is the number of edges/stops constrained?** Include edges used in the state or use bounded relaxation; a single best distance per vertex may lose necessary information.

## Graph-modeling checklist

Before selecting an algorithm, answer these questions:

- Is the graph directed or undirected?
- Is it weighted or unweighted?
- Are labels 0-based or 1-based?
- Can it be disconnected?
- Are there duplicate edges or self-loops?
- Is the graph static, or are edges/cells added over time?
- What does a node represent: a city, grid cell, word, bus route, board state, or something else?
- What is one edge/transition, and what does one BFS level mean?

A reliable solution starts by modeling the state and transitions correctly; the algorithm follows from that model.
