# Graph Problems — Master Index

**58 problems · 7 topics**

A single-page catalog of every problem, grouped by topic and tagged with its primary pattern. Select any problem name to open its note.

## Jump to a topic

- [Foundations & Graph Representation](#foundations-graph-representation) — 5
- [BFS, DFS & Grid Traversal](#bfs-dfs-grid-traversal) — 16
- [Directed Graphs & Topological Ordering](#directed-graphs-topological-ordering) — 8
- [Shortest-Path Algorithms](#shortest-path-algorithms) — 10
- [Disjoint Set Union & Spanning Trees](#disjoint-set-union-spanning-trees) — 11
- [Connectivity & Low-Link Algorithms](#connectivity-low-link-algorithms) — 5
- [Backtracking & Tree-Related Notes](#backtracking-tree-related-notes) — 3

---

## Foundations & Graph Representation

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [Adjacency List](./00-foundations/adjacency-list.md) | Representation · directed/undirected · weighted/unweighted |
| 2 | [BFS Traversal](./00-foundations/bfs-traversal.md) | Traversal · queue · level order |
| 3 | [Detect Cycle in an Undirected Graph (BFS)](./00-foundations/detect-cycle-in-an-undirected-graph-bfs.md) | Cycle detection · BFS · parent tracking |
| 4 | [Detect Cycle in an Undirected Graph (DFS)](./00-foundations/detect-cycle-in-an-undirected-graph-dfs.md) | Cycle detection · DFS · parent tracking |
| 5 | [DFS Traversal](./00-foundations/dfs-traversal.md) | Traversal · recursion/stack · connected components |

## BFS, DFS & Grid Traversal

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [01 Matrix](./01-bfs-dfs-and-grids/01-matrix.md) | Multi-source BFS · grid shortest distance |
| 2 | [Bus Routes](./01-bfs-dfs-and-grids/bus-routes.md) | BFS · implicit bipartite graph · minimum transfers |
| 3 | [Clone Graph](./01-bfs-dfs-and-grids/clone-graph.md) | Graph traversal · hash map · deep copy |
| 4 | [Counting Islands with 8-Directional Connectivity](./01-bfs-dfs-and-grids/counting-islands-with-8-directional-connectivity.md) | Grid BFS · connected components · 8 neighbors |
| 5 | [Distance to Nearest Cell Containing 1](./01-bfs-dfs-and-grids/distance-to-nearest-cell-containing-1.md) | Multi-source BFS · grid shortest distance |
| 6 | [Flood Fill](./01-bfs-dfs-and-grids/flood-fill.md) | DFS/BFS · connected component · grid |
| 7 | [Number of Enclaves](./01-bfs-dfs-and-grids/number-of-enclaves.md) | Boundary flood fill · connected components |
| 8 | [Number of Islands](./01-bfs-dfs-and-grids/number-of-islands.md) | Grid DFS/BFS · connected components |
| 9 | [Replace Surrounded O Regions](./01-bfs-dfs-and-grids/replace-surrounded-o-regions.md) | Boundary flood fill · capture regions |
| 10 | [Rotting Oranges](./01-bfs-dfs-and-grids/rotting-oranges.md) | Multi-source BFS · minute-by-minute spread |
| 11 | [Shortest Path in a Binary Maze](./01-bfs-dfs-and-grids/shortest-path-in-a-binary-maze.md) | BFS · 4-directional grid shortest path |
| 12 | [Shortest Path in Binary Matrix](./01-bfs-dfs-and-grids/shortest-path-in-binary-matrix.md) | BFS · 8-directional grid shortest path |
| 13 | [Sliding Puzzle](./01-bfs-dfs-and-grids/sliding-puzzle.md) | BFS · state-space search · encoding |
| 14 | [Snake and Ladder](./01-bfs-dfs-and-grids/snake-and-ladder.md) | BFS · board-state graph · shortest dice throws |
| 15 | [Surrounded Regions](./01-bfs-dfs-and-grids/surrounded-regions.md) | Boundary flood fill · grid component |
| 16 | [Word Ladder](./01-bfs-dfs-and-grids/word-ladder.md) | BFS · implicit word graph · shortest transformation |

## Directed Graphs & Topological Ordering

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [Alien Dictionary](./02-directed-graphs-and-topological-sort/alien-dictionary.md) | Topological sort · precedence constraints |
| 2 | [Course Schedule](./02-directed-graphs-and-topological-sort/course-schedule.md) | Directed cycle detection · DFS states |
| 3 | [Course Schedule II](./02-directed-graphs-and-topological-sort/course-schedule-ii.md) | Topological sort · dependency ordering |
| 4 | [Detect Cycle in a Directed Graph](./02-directed-graphs-and-topological-sort/detect-cycle-in-a-directed-graph.md) | Directed cycle detection · recursion stack |
| 5 | [Find Eventual Safe States](./02-directed-graphs-and-topological-sort/find-eventual-safe-states.md) | Directed graph · DFS coloring |
| 6 | [Kahn's Algorithm](./02-directed-graphs-and-topological-sort/kahns-algorithm.md) | Topological sort · indegree queue |
| 7 | [Minimum Height Trees](./02-directed-graphs-and-topological-sort/minimum-height-trees.md) | Tree centers · iterative leaf trimming |
| 8 | [Topological Sort](./02-directed-graphs-and-topological-sort/topological-sort.md) | DAG · dependency ordering · Kahn’s algorithm |

## Shortest-Path Algorithms

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [Bellman–Ford Algorithm](./03-shortest-paths/bellman-ford-algorithm.md) | Single-source shortest path · negative weights |
| 2 | [Cheapest Flights Within K Stops](./03-shortest-paths/cheapest-flights-within-k-stops.md) | Bounded-edge shortest path · Bellman–Ford variant |
| 3 | [Dijkstra’s Algorithm](./03-shortest-paths/dijkstras-algorithm.md) | Single-source shortest path · nonnegative weights |
| 4 | [Find the City With the Fewest Reachable Neighbors](./03-shortest-paths/find-the-city-with-the-fewest-reachable-neighbors.md) | All-pairs shortest paths · Floyd–Warshall · threshold |
| 5 | [Floyd–Warshall Algorithm](./03-shortest-paths/floyd-warshall-algorithm.md) | All-pairs shortest paths · dynamic programming |
| 6 | [Network Delay Time](./03-shortest-paths/network-delay-time.md) | Single-source shortest path · Dijkstra |
| 7 | [Path With Minimum Effort](./03-shortest-paths/path-with-minimum-effort.md) | Minimax path · Dijkstra-style relaxation |
| 8 | [Shortest Path in an Undirected Graph (Adjacency-List Input)](./03-shortest-paths/shortest-path-undirected-adjacency-list.md) | BFS · unweighted shortest path |
| 9 | [Shortest Path in an Undirected Unweighted Graph (Edge-List Input)](./03-shortest-paths/shortest-path-undirected-unweighted-edge-list.md) | BFS · edge-list conversion · unweighted shortest path |
| 10 | [Swim in Rising Water](./03-shortest-paths/swim-in-rising-water.md) | Minimax path · Dijkstra / threshold connectivity |

## Disjoint Set Union & Spanning Trees

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [Accounts Merge](./04-dsu-and-mst/accounts-merge.md) | DSU · shared identifiers · component grouping |
| 2 | [Kruskal’s Minimum Spanning Tree](./04-dsu-and-mst/kruskals-minimum-spanning-tree.md) | MST · edge sorting · DSU |
| 3 | [Making a Large Island](./04-dsu-and-mst/making-a-large-island.md) | Grid connectivity · DSU · component-size aggregation |
| 4 | [Minimum Swaps to Sort](./04-dsu-and-mst/minimum-swaps-to-sort.md) | Permutation cycles · graph decomposition |
| 5 | [Most Stones Removed with Same Row or Column](./04-dsu-and-mst/most-stones-removed-with-same-row-or-column.md) | DSU · bipartite row/column components |
| 6 | [Number of Islands II](./04-dsu-and-mst/number-of-islands-ii.md) | Dynamic connectivity · DSU · online additions |
| 7 | [Number of Operations to Make Network Connected](./04-dsu-and-mst/number-of-operations-to-make-network-connected.md) | DSU · components · spare edges |
| 8 | [Redundant Connection](./04-dsu-and-mst/redundant-connection.md) | DSU · undirected cycle detection |
| 9 | [Redundant Connection II](./04-dsu-and-mst/redundant-connection-ii.md) | Directed tree validation · DSU · two-parent case |
| 10 | [Regions Cut by Slashes](./04-dsu-and-mst/regions-cut-by-slashes.md) | DSU · cell subdivision · planar regions |
| 11 | [Remove Max Number of Edges to Keep Graph Fully Traversable](./04-dsu-and-mst/remove-max-number-of-edges-to-keep-graph-fully-traversable.md) | DSU · shared and user-specific edges |

## Connectivity & Low-Link Algorithms

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [Articulation Points](./05-connectivity-and-low-link/articulation-points.md) | Low-link DFS · vertex connectivity |
| 2 | [Critical Connections in a Network (Bridges)](./05-connectivity-and-low-link/critical-connections-in-a-network-bridges.md) | Low-link DFS · bridge detection |
| 3 | [Mother Vertex](./05-connectivity-and-low-link/mother-vertex.md) | Directed reachability · candidate verification |
| 4 | [Number of Provinces](./05-connectivity-and-low-link/number-of-provinces.md) | Connected components · adjacency matrix DFS |
| 5 | [Strongly Connected Components (Kosaraju)](./05-connectivity-and-low-link/strongly-connected-components-kosaraju.md) | Directed connectivity · two-pass DFS |

## Backtracking & Tree-Related Notes

| # | Problem | Main pattern |
|---:|---|---|
| 1 | [BST Notes (Placeholder)](./06-backtracking-and-tree-related/bst-fundamentals-placeholder.md) | Binary search tree · incomplete note |
| 2 | [M-Coloring a Graph](./06-backtracking-and-tree-related/m-coloring-a-graph.md) | Backtracking · constraint satisfaction |
| 3 | [Search in a Binary Search Tree](./06-backtracking-and-tree-related/search-in-a-binary-search-tree.md) | BST · ordered search |

---

**Total: 58 problems across 7 topics.**
