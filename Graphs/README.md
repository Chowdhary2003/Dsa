# Graph Problems

> A single-file library of graph problem notes, patterns, implementations, and revision prompts.

## Dashboard

**58 notes · 7 topics · 1 README · no nested folders required**

| Topic | Problems | Jump to section |
|---|---:|---|
| Foundations & Graph Representation | 5 | [Open](#topic-00-foundations) |
| BFS, DFS & Grid Traversal | 16 | [Open](#topic-01-bfs-dfs-and-grids) |
| Directed Graphs & Topological Ordering | 8 | [Open](#topic-02-directed-graphs-and-topological-sort) |
| Shortest-Path Algorithms | 10 | [Open](#topic-03-shortest-paths) |
| Disjoint Set Union & Spanning Trees | 11 | [Open](#topic-04-dsu-and-mst) |
| Connectivity & Low-Link Algorithms | 5 | [Open](#topic-05-connectivity-and-low-link) |
| Backtracking & Tree-Related Notes | 3 | [Open](#topic-06-backtracking-and-tree-related) |

## All Problems at a Glance

Browse every problem and its main pattern here. Select a problem to jump to its full note below.

### Foundations & Graph Representation

| Problem | Main pattern |
|---|---|
| [Adjacency List](#note-adjacency-list) | Representation · directed/undirected · weighted/unweighted |
| [BFS Traversal](#note-bfs-traversal) | Traversal · queue · level order |
| [Detect Cycle in an Undirected Graph (BFS)](#note-detect-cycle-in-an-undirected-graph-bfs) | Cycle detection · BFS · parent tracking |
| [Detect Cycle in an Undirected Graph (DFS)](#note-detect-cycle-in-an-undirected-graph-dfs) | Cycle detection · DFS · parent tracking |
| [DFS Traversal](#note-dfs-traversal) | Traversal · recursion/stack · connected components |

### BFS, DFS & Grid Traversal

| Problem | Main pattern |
|---|---|
| [01 Matrix](#note-01-matrix) | Multi-source BFS · grid shortest distance |
| [Bus Routes](#note-bus-routes) | BFS · implicit bipartite graph · minimum transfers |
| [Clone Graph](#note-clone-graph) | Graph traversal · hash map · deep copy |
| [Counting Islands with 8-Directional Connectivity](#note-counting-islands-with-8-directional-connectivity) | Grid BFS · connected components · 8 neighbors |
| [Distance to Nearest Cell Containing 1](#note-distance-to-nearest-cell-containing-1) | Multi-source BFS · grid shortest distance |
| [Flood Fill](#note-flood-fill) | DFS/BFS · connected component · grid |
| [Number of Enclaves](#note-number-of-enclaves) | Boundary flood fill · connected components |
| [Number of Islands](#note-number-of-islands) | Grid DFS/BFS · connected components |
| [Replace Surrounded O Regions](#note-replace-surrounded-o-regions) | Boundary flood fill · capture regions |
| [Rotting Oranges](#note-rotting-oranges) | Multi-source BFS · minute-by-minute spread |
| [Shortest Path in a Binary Maze](#note-shortest-path-in-a-binary-maze) | BFS · 4-directional grid shortest path |
| [Shortest Path in Binary Matrix](#note-shortest-path-in-binary-matrix) | BFS · 8-directional grid shortest path |
| [Sliding Puzzle](#note-sliding-puzzle) | BFS · state-space search · encoding |
| [Snake and Ladder](#note-snake-and-ladder) | BFS · board-state graph · shortest dice throws |
| [Surrounded Regions](#note-surrounded-regions) | Boundary flood fill · grid component |
| [Word Ladder](#note-word-ladder) | BFS · implicit word graph · shortest transformation |

### Directed Graphs & Topological Ordering

| Problem | Main pattern |
|---|---|
| [Alien Dictionary](#note-alien-dictionary) | Topological sort · precedence constraints |
| [Course Schedule](#note-course-schedule) | Directed cycle detection · DFS states |
| [Course Schedule II](#note-course-schedule-ii) | Topological sort · dependency ordering |
| [Detect Cycle in a Directed Graph](#note-detect-cycle-in-a-directed-graph) | Directed cycle detection · recursion stack |
| [Find Eventual Safe States](#note-find-eventual-safe-states) | Directed graph · DFS coloring |
| [Kahn's Algorithm](#note-kahns-algorithm) | Topological sort · indegree queue |
| [Minimum Height Trees](#note-minimum-height-trees) | Tree centers · iterative leaf trimming |
| [Topological Sort](#note-topological-sort) | DAG · dependency ordering · Kahn’s algorithm |

### Shortest-Path Algorithms

| Problem | Main pattern |
|---|---|
| [Bellman–Ford Algorithm](#note-bellman-ford-algorithm) | Single-source shortest path · negative weights |
| [Cheapest Flights Within K Stops](#note-cheapest-flights-within-k-stops) | Bounded-edge shortest path · Bellman–Ford variant |
| [Dijkstra’s Algorithm](#note-dijkstras-algorithm) | Single-source shortest path · nonnegative weights |
| [Find the City With the Fewest Reachable Neighbors](#note-find-the-city-with-the-fewest-reachable-neighbors) | All-pairs shortest paths · Floyd–Warshall · threshold |
| [Floyd–Warshall Algorithm](#note-floyd-warshall-algorithm) | All-pairs shortest paths · dynamic programming |
| [Network Delay Time](#note-network-delay-time) | Single-source shortest path · Dijkstra |
| [Path With Minimum Effort](#note-path-with-minimum-effort) | Minimax path · Dijkstra-style relaxation |
| [Shortest Path in an Undirected Graph (Adjacency-List Input)](#note-shortest-path-undirected-adjacency-list) | BFS · unweighted shortest path |
| [Shortest Path in an Undirected Unweighted Graph (Edge-List Input)](#note-shortest-path-undirected-unweighted-edge-list) | BFS · edge-list conversion · unweighted shortest path |
| [Swim in Rising Water](#note-swim-in-rising-water) | Minimax path · Dijkstra / threshold connectivity |

### Disjoint Set Union & Spanning Trees

| Problem | Main pattern |
|---|---|
| [Accounts Merge](#note-accounts-merge) | DSU · shared identifiers · component grouping |
| [Kruskal’s Minimum Spanning Tree](#note-kruskals-minimum-spanning-tree) | MST · edge sorting · DSU |
| [Making a Large Island](#note-making-a-large-island) | Grid connectivity · DSU · component-size aggregation |
| [Minimum Swaps to Sort](#note-minimum-swaps-to-sort) | Permutation cycles · graph decomposition |
| [Most Stones Removed with Same Row or Column](#note-most-stones-removed-with-same-row-or-column) | DSU · bipartite row/column components |
| [Number of Islands II](#note-number-of-islands-ii) | Dynamic connectivity · DSU · online additions |
| [Number of Operations to Make Network Connected](#note-number-of-operations-to-make-network-connected) | DSU · components · spare edges |
| [Redundant Connection](#note-redundant-connection) | DSU · undirected cycle detection |
| [Redundant Connection II](#note-redundant-connection-ii) | Directed tree validation · DSU · two-parent case |
| [Regions Cut by Slashes](#note-regions-cut-by-slashes) | DSU · cell subdivision · planar regions |
| [Remove Max Number of Edges to Keep Graph Fully Traversable](#note-remove-max-number-of-edges-to-keep-graph-fully-traversable) | DSU · shared and user-specific edges |

### Connectivity & Low-Link Algorithms

| Problem | Main pattern |
|---|---|
| [Articulation Points](#note-articulation-points) | Low-link DFS · vertex connectivity |
| [Critical Connections in a Network (Bridges)](#note-critical-connections-in-a-network-bridges) | Low-link DFS · bridge detection |
| [Mother Vertex](#note-mother-vertex) | Directed reachability · candidate verification |
| [Number of Provinces](#note-number-of-provinces) | Connected components · adjacency matrix DFS |
| [Strongly Connected Components (Kosaraju)](#note-strongly-connected-components-kosaraju) | Directed connectivity · two-pass DFS |

### Backtracking & Tree-Related Notes

| Problem | Main pattern |
|---|---|
| [BST Notes (Placeholder)](#note-bst-fundamentals-placeholder) | Binary search tree · incomplete note |
| [M-Coloring a Graph](#note-m-coloring-a-graph) | Backtracking · constraint satisfaction |
| [Search in a Binary Search Tree](#note-search-in-a-binary-search-tree) | BST · ordered search |

---

# Full Notes

Each note is kept in this README. Expand a problem to view its complete original content.

<a id="topic-00-foundations"></a>
## Foundations & Graph Representation

Start here: graph vocabulary, adjacency lists, traversal basics, and cycle detection in undirected graphs.

<a id="note-adjacency-list"></a>
<details>
<summary><strong>Adjacency List</strong> <span>— Representation · directed/undirected · weighted/unweighted</span></summary>

> **Pattern:** Representation · directed/undirected · weighted/unweighted  
> **Section:** [Foundations & Graph Representation](#topic-00-foundations)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Store the neighbors of vertex `u` in `adj[u]`. Add `u → v` once for a directed edge and add both directions for an undirected edge. Weighted graphs commonly store `(neighbor, weight)` pairs.

## Complexity

```text
Time: O(V + E) to print all adjacency entries.
Auxiliary space: O(1), excluding the input graph.
```

## C++ implementation

```cpp
void printAdjacencyList(const vector<vector<int>>& graph) {
    int n = graph.size();

    // Iterate over each vertex in the graph
    for (int i = 0; i < n; i++) {
        cout << "Node " << i << ": ";

        // Iterate over the neighbors of the current vertex
        for (const int& neighbor : graph[i]) {
            cout << neighbor << ' ';
        }

        // Move to the next line for the next vertex
        cout << '\n';
    }
}
```

## Pitfalls and edge cases

- State clearly whether the graph is directed, weighted, and 0- or 1-indexed. An adjacency list uses O(V + E) space; a matrix uses O(V²).

## Active-recall questions

- [ ] When do you add one adjacency entry versus two?
- [ ] What is the memory cost for a sparse graph?
- [ ] How would you represent a weighted edge?

## Related notes

- [BFS Traversal](#note-bfs-traversal)
- [DFS Traversal](#note-dfs-traversal)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-bfs-traversal"></a>
<details>
<summary><strong>BFS Traversal</strong> <span>— Traversal · queue · level order</span></summary>

> **Pattern:** Traversal · queue · level order  
> **Section:** [Foundations & Graph Representation](#topic-00-foundations)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Use a FIFO queue. Mark a vertex visited when it is enqueued, not when it is dequeued, so it enters the queue once. In an unweighted graph, BFS explores vertices in nondecreasing distance from the source.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for the visited structure and queue.
```

## C++ implementation

```cpp
#include <vector>

#include <queue>

using namespace std;

vector<int> bfsOfGraph(int V, vector<int> adj[]) {

    vector<int> res; // Result vector to store the BFS traversal

    vector<bool> vis(V, false); // Boolean array to mark visited vertices

    queue<int> q; // Queue for BFS traversal

    vis[0] = true; // Mark the starting vertex as visited

    q.push(0); // Enqueue the starting vertex

    while (!q.empty()) {

        int curr = q.front();

        q.pop();

        res.push_back(curr); // Add the current vertex to the result

        // Traverse all adjacent vertices of the current vertex

        for (int v : adj[curr]) {

            if (!vis[v]) {

                vis[v] = true; // Mark the adjacent vertex as visited

                q.push(v); // Enqueue the adjacent vertex

            }

        }

    }

    return res;

}
```

## Pitfalls and edge cases

- For disconnected graphs, start BFS from every unvisited vertex. A single-source BFS does not visit unreachable components.

## Active-recall questions

- [ ] Why is a queue required?
- [ ] When should `visited[v]` be set?
- [ ] Why does BFS give shortest paths when every edge has equal cost?

## Related notes

- [DFS Traversal](#note-dfs-traversal)
- [Shortest Path in an Undirected Graph (Adjacency-List Input)](#note-shortest-path-undirected-adjacency-list)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-detect-cycle-in-an-undirected-graph-bfs"></a>
<details>
<summary><strong>Detect Cycle in an Undirected Graph (BFS)</strong> <span>— Cycle detection · BFS · parent tracking</span></summary>

> **Pattern:** Cycle detection · BFS · parent tracking  
> **Section:** [Foundations & Graph Representation](#topic-00-foundations)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

During BFS, remember the parent of each vertex. An already-visited neighbor that is not the current vertex’s parent reveals an undirected cycle.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for visited state, parent array, and queue.
```

## C++ implementation

```cpp
bool isCycle(int V, vector<vector<int>>& adj) {
    vector<int> parent(V + 1, -1); // Array to store the parent of each visited node
    vector<bool> visited(V + 1, false); // Array to track visited nodes

    for (int i = 1; i <= V; i++) {
        if (!visited[i]) {
            queue<int> q;
            q.push(i);
            visited[i] = true;

            while (!q.empty()) {
                int node = q.front();
                q.pop();

                for (int neighbor : adj[node]) {
                    if (!visited[neighbor]) {
                        visited[neighbor] = true;
                        parent[neighbor] = node;
                        q.push(neighbor);
                    }
                    else if (neighbor != parent[node]) {
                        return true; // Cycle found
                    }
                }
            }
        }
    }

    return false; // No cycle found
}
```

## Pitfalls and edge cases

- This source implementation iterates labels `1..V` and allocates `V + 1` entries: it assumes 1-based labels. For 0-based labels, change the bounds and storage. Parallel edges may require edge IDs rather than only a parent vertex.

## Active-recall questions

- [ ] Why is the parent edge not itself a cycle?
- [ ] What changes for 0-based indexing?
- [ ] How would parallel edges affect parent-based detection?

## Related notes

- [Detect Cycle in an Undirected Graph (DFS)](#note-detect-cycle-in-an-undirected-graph-dfs)
- [Detect Cycle in a Directed Graph](#note-detect-cycle-in-a-directed-graph)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-detect-cycle-in-an-undirected-graph-dfs"></a>
<details>
<summary><strong>Detect Cycle in an Undirected Graph (DFS)</strong> <span>— Cycle detection · DFS · parent tracking</span></summary>

> **Pattern:** Cycle detection · DFS · parent tracking  
> **Section:** [Foundations & Graph Representation](#topic-00-foundations)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

DFS each component. If a neighbor is already visited and is not the current node’s parent, the undirected graph contains a cycle.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for visited state and recursion stack.
```

## C++ implementation

```cpp
// Depth-first search to check for a cycle

bool dfs(vector<vector<int>>& graph, vector<bool>& visited, int vertex, int parent) {

    visited[vertex] = true;

    // Traverse neighbors of the current vertex

    for (int neighbor : graph[vertex]) {

        if (!visited[neighbor]) {

            // Recursive call to visit unvisited neighbors

            if (dfs(graph, visited, neighbor, vertex))

                return true;

        }

        else if (neighbor != parent) {

            // If a neighbor is visited and not the parent, it indicates a cycle

            return true;

        }

    }

    return false;

}

// Function to check if a cycle exists in the graph

bool hasCycle(vector<vector<int>>& graph) {

    int n = graph.size();

    vector<bool> visited(n, false);

    // Iterate through each vertex and perform DFS if not visited

    for (int vertex = 0; vertex < n; ++vertex) {

        if (!visited[vertex]) {

            // Call DFS for each unvisited vertex

            if (dfs(graph, visited, vertex, -1))

                return true;

        }

    }

    return false;

}
```

## Pitfalls and edge cases

- This is for an undirected graph. Directed-cycle detection needs recursion-stack or three-state logic; a visited neighbor alone is not sufficient.

## Active-recall questions

- [ ] Why pass the parent to DFS?
- [ ] Why must every component be checked?
- [ ] How does the directed-graph version differ?

## Related notes

- [Detect Cycle in an Undirected Graph (BFS)](#note-detect-cycle-in-an-undirected-graph-bfs)
- [Detect Cycle in a Directed Graph](#note-detect-cycle-in-a-directed-graph)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-dfs-traversal"></a>
<details>
<summary><strong>DFS Traversal</strong> <span>— Traversal · recursion/stack · connected components</span></summary>

> **Pattern:** Traversal · recursion/stack · connected components  
> **Section:** [Foundations & Graph Representation](#topic-00-foundations)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Explore one neighbor as deeply as possible before backtracking. Recursive DFS uses the call stack; iterative DFS uses an explicit stack. Restart from each unvisited vertex to cover a disconnected graph.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for visited state and the recursion stack in the worst case.
```

## C++ implementation

```cpp
vector<int> dfsOfGraph(int V, vector<int> adj[]) {
    // Result vector to store the DFS traversal
    vector<int> res;

    // Boolean array to mark visited vertices
    vector<bool> vis(V, false);

    // DFS function definition
    function<void(int)> dfs = [&](int v) {
        vis[v] = true; // Mark the current vertex as visited
        res.push_back(v); // Add the current vertex to the result

        // Traverse all adjacent vertices of the current vertex
        for (int u : adj[v]) {
            if (!vis[u]) {
                dfs(u); // Recursive DFS call for unvisited adjacent vertex
            }
        }
    };

    // Perform DFS traversal for each unvisited vertex
    for (int v = 0; v < V; ++v) {
        if (!vis[v]) {
            dfs(v);
        }
    }

    return res;
}
```

## Pitfalls and edge cases

- Recursive DFS can overflow the call stack on a deep graph. Mark before recursing, and account for every connected component.

## Active-recall questions

- [ ] How does DFS differ from BFS?
- [ ] What does the outer loop add for a disconnected graph?
- [ ] What is the worst-case recursion depth?

## Related notes

- [BFS Traversal](#note-bfs-traversal)
- [Detect Cycle in an Undirected Graph (DFS)](#note-detect-cycle-in-an-undirected-graph-dfs)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="topic-01-bfs-dfs-and-grids"></a>
## BFS, DFS & Grid Traversal

Reachability, connected regions, multi-source BFS, and shortest paths in unweighted or implicit state graphs.

<a id="note-01-matrix"></a>
<details>
<summary><strong>01 Matrix</strong> <span>— Multi-source BFS · grid shortest distance</span></summary>

> **Pattern:** Multi-source BFS · grid shortest distance  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an m x n binary matrix mat, return the distance of the nearest 0 for each cell.

The distance between two cells sharing a common edge is 1.

## Core idea

Initialize the queue with every zero cell at distance 0. Run one BFS wave to assign the nearest-zero distance to every cell. This is faster than launching a separate BFS from each cell.

## Complexity

```text
Time Complexity: O(m * n)
       Space Complexity: O(m * n)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <utility> // for std::pair
#include <limits>  // for std::numeric_limits

using namespace std;

class Solution {
public:
    vector<vector<int>> updateMatrix(const vector<vector<int>>& mat) {
    if (mat.empty() || mat[0].empty()) return {};

        const int m = mat.size(), n = mat[0].size();
        vector<vector<int>> dist(m, vector<int>(n, numeric_limits<int>::max()));

        queue<pair<int, int>> q;

        // Initialize queue with all zero cells and set distance 0 for them
        for (size_t i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (mat[i][j] == 0) {
                    dist[i][j] = 0;
                    q.emplace(i, j);
                }
            }
        }

        // Directions for neighbors: up, down, left, right
        const vector<pair<int, int>> directions = {{1,0}, {-1,0}, {0,1}, {0,-1}};

        // Standard BFS
        while (!q.empty()) {
            auto [r, c] = q.front();
            q.pop();

            for (const auto& [dr, dc] : directions) {
                int nr = r + dr, nc = c + dc;
                // Check boundaries and if we can improve distance
                if (nr >= 0 && nr < static_cast<int>(m) && nc >= 0 && nc < static_cast<int>(n)) {
                    // If this neighbor can be relaxed (shorter distance found)
                    if (dist[nr][nc] > dist[r][c] + 1) {
                        dist[nr][nc] = dist[r][c] + 1;
                        q.emplace(nr, nc);
                    }
                }
            }
        }

        return dist;
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/258df736-5169-4ffc-b1e7-eae5333ab924" width="500" />



<img src="https://github.com/user-attachments/assets/008a6655-4154-493c-b3b5-619186110350" width="500" />

## Pitfalls and edge cases

- Use all zeroes as initial sources. If the input contains no zero, no finite nearest-zero distance exists; follow the problem’s constraints or define an explicit sentinel.

## Active-recall questions

- [ ] Why is this multi-source BFS?
- [ ] What is the time complexity compared with BFS from every cell?
- [ ] What happens if the matrix has no zero?

## Related notes

- [Distance to Nearest Cell Containing 1](#note-distance-to-nearest-cell-containing-1)
- [Rotting Oranges](#note-rotting-oranges)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-bus-routes"></a>
<details>
<summary><strong>Bus Routes</strong> <span>— BFS · implicit bipartite graph · minimum transfers</span></summary>

> **Pattern:** BFS · implicit bipartite graph · minimum transfers  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an array routes representing bus routes where routes[i] is a bus route that the ith bus repeats forever.

- For example, if routes[0] = [1, 5, 7], this means that the 0th bus travels in the sequence 1 -> 5 -> 7 -> 1 -> 5 -> 7 -> 1 -> ... forever.

You will start at the bus stop source (You are not on any bus initially), and you want to go to the bus stop target. You can travel between bus stops by buses only.

Return the least number of buses you must take to travel from source to target. Return -1 if it is not possible.

## Core idea

Model stops and routes as a bipartite graph, or expand each stop to its serving routes. BFS by bus count finds the minimum number of buses needed.

## Complexity

```text
Time Complexity: O(N * K)
       Space Complexity: O(N * K)
```

## C++ implementation

```cpp
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
using namespace std;

class Solution {
public:
    int numBusesToDestination(const vector<vector<int>>& routes, int source, int target) {
        if (source == target) return 0;

        // Map from stop to all routes passing through it
        unordered_map<int, vector<int>> stop_to_routes;
        for (int i = 0; i < (int)routes.size(); ++i) {
            for (int stop : routes[i]) {
                stop_to_routes[stop].push_back(i);
            }
        }

        // If source or target not in any route, no solution
        if (stop_to_routes.find(source) == stop_to_routes.end() ||
            stop_to_routes.find(target) == stop_to_routes.end()) {
            return -1;
        }

        // BFS initialization
        queue<int> q;
        unordered_set<int> visited_routes;  // to avoid revisiting routes
        unordered_set<int> visited_stops;   // optional, but can avoid repeated enqueuing of same stops

        // Start BFS from all routes containing source
        for (int route : stop_to_routes[source]) {
            q.push(route);
            visited_routes.insert(route);
        }

        int buses_taken = 1;  // initial bus

        while (!q.empty()) {
            int size = (int)q.size();
            while (size--) {
                int curr_route = q.front(); q.pop();

                // Check if current route contains target stop
                for (int stop : routes[curr_route]) {
                    if (stop == target) return buses_taken;
                }

                // Enqueue neighboring routes reachable via any common stop
                for (int stop : routes[curr_route]) {
                    for (int next_route : stop_to_routes[stop]) {
                        if (visited_routes.find(next_route) == visited_routes.end()) {
                            visited_routes.insert(next_route);
                            q.push(next_route);
                        }
                    }
                }
            }
            buses_taken++;
        }

        return -1;  // no path found
    }
};
```

## Examples and test cases

```
Input: routes = [[1,2,7],[3,6,7]], source = 1, target = 6
Output: 2
Explanation: The best strategy is take the first bus to the bus stop 7, then take the second bus to the bus stop 6.
```

```
Input: routes = [[7,12],[4,5,15],[6],[15,19],[9,12,13]], source = 15, target = 12
Output: -1
```

## Pitfalls and edge cases

- Avoid repeatedly expanding the same route or stop. The distance unit is buses taken, not individual road segments. Handle `source == target` before searching.

## Active-recall questions

- [ ] What does one BFS level represent?
- [ ] Why can a route be visited only once?
- [ ] What should happen when source equals target?

## Related notes

- [Word Ladder](#note-word-ladder)
- [Sliding Puzzle](#note-sliding-puzzle)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-clone-graph"></a>
<details>
<summary><strong>Clone Graph</strong> <span>— Graph traversal · hash map · deep copy</span></summary>

> **Pattern:** Graph traversal · hash map · deep copy  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given a reference of a node in a connected undirected graph.

Return a deep copy (clone) of the graph.

Each node in the graph contains a value (int) and a list (List[Node]) of its neighbors.

class Node {
    public int val;
    public List<Node> neighbors;
}

## Core idea

Traverse the original graph and keep a map from each original node pointer to its cloned node. Create the clone before exploring neighbors so cycles and self-loops are handled.

## Complexity

```text
Time Complexity: O(N + E)
       Space Complexity: O(N)
```

## C++ implementation

```cpp
// Definition for a Node.
class Node {
public:
    int val;
    std::vector<Node*> neighbors;
    Node() : val(0), neighbors() {}
    Node(int _val) : val(_val), neighbors() {}
    Node(int _val, std::vector<Node*> _neighbors)
        : val(_val), neighbors(_neighbors) {}
};

class Solution {
public:
    // Hash map to keep track of cloned nodes
    std::unordered_map<Node*, Node*> visited;

    Node* cloneGraph(Node* node) {
        if (!node) return nullptr;
        return dfs(node);
    }

private:
    Node* dfs(Node* node) {
        // If the node was already cloned, return it
        if (visited.find(node) != visited.end()) {
            return visited[node];
        }

        // Create a clone node
        Node* clone = new Node(node->val);
        visited[node] = clone;  // Mark as visited

        // Clone neighbors recursively
        for (Node* neighbor : node->neighbors) {
            clone->neighbors.push_back(dfs(neighbor));
        }

        return clone;
    }
};
```

## Examples and test cases

<img width="1369" height="1387" alt="Screenshot 2025-07-11 083044" src="https://github.com/user-attachments/assets/0a9dd2c4-6f86-49fe-98bd-acb69d9b0acc" />

## Pitfalls and edge cases

- A shallow copy reuses original neighbor pointers. The map must be keyed by node identity, not just by a value that may be duplicated.

## Active-recall questions

- [ ] Why create and store the clone before recursing?
- [ ] How does the map prevent infinite recursion?
- [ ] What is the difference between shallow and deep copy?

## Related notes

- [DFS Traversal](#note-dfs-traversal)
- [BFS Traversal](#note-bfs-traversal)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-counting-islands-with-8-directional-connectivity"></a>
<details>
<summary><strong>Counting Islands with 8-Directional Connectivity</strong> <span>— Grid BFS · connected components · 8 neighbors</span></summary>

> **Pattern:** Grid BFS · connected components · 8 neighbors  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Source note:** Original file title: No.of distinct islands.md; implementation counts 8-direction connected components, not distinct shapes.  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

The implementation counts connected land components, treating horizontal, vertical, and diagonal neighbors as connected. It uses BFS with an eight-direction neighborhood.

## Complexity

```text
Time: O(m × n) to visit the grid.
Auxiliary space: O(m × n) in the worst case for traversal and stored shapes.
```

## C++ implementation

```cpp
class Solution {
private:
    void bfs(int row, int col, vector<vector<int>>& vis, vector<vector<char>>& grid) {
        // Mark the current cell as visited
        vis[row][col] = 1;
        queue<pair<int, int>> q;
        q.push({row, col}); // Push the current cell into the queue
        int n = grid.size();
        int m = grid[0].size();

        // While the queue is not empty, perform BFS
        while (!q.empty()) {
            int row = q.front().first;
            int col = q.front().second;
            q.pop();

            // Traverse in all four directions
            for (int delrow = -1; delrow <= 1; delrow++) {
                for (int delcol = -1; delcol <= 1; delcol++) {
                    int nrow = row + delrow;
                    int ncol = col + delcol;

                    // Check if the neighbor cell is valid and unvisited land
                    if (nrow >= 0 && nrow < n && ncol >= 0 && ncol < m && grid[nrow][ncol] == '1' && !vis[nrow][ncol]) {
                        vis[nrow][ncol] = 1;
                        q.push({nrow, ncol}); // Push the neighbor cell into the queue
                    }
                }
            }
        }
    }

public:
    // Function to find the number of islands.
    int numIslands(vector<vector<char>>& grid) {
        int n = grid.size();
        int m = grid[0].size();

        // Create a visited array and initialize it to 0
        vector<vector<int>> vis(n, vector<int>(m, 0));

        int cnt = 0; // Counter for the number of islands

        // Traverse the grid
        for (int row = 0; row < n; row++) {
            for (int col = 0; col < m; col++) {
                // If the cell is unvisited land, increment the counter and perform BFS
                if (!vis[row][col] && grid[row][col] == '1') {
                    cnt++;
                    bfs(row, col, vis, grid); // Perform BFS from the current land cell
                }
            }
        }

        return cnt; // Return the number of islands
    }
};
```

## Pitfalls and edge cases

- Despite the original filename, this code does not count distinct island shapes: it never records or normalizes a component’s shape. Diagonal contact also joins two land cells here, unlike four-direction island problems.

## Active-recall questions

- [ ] Which eight neighboring positions are considered?
- [ ] Would diagonal-only contact join two cells?
- [ ] What additional representation is needed to count distinct island shapes?

## Related notes

- [Number of Islands](#note-number-of-islands)
- [Number of Enclaves](#note-number-of-enclaves)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-distance-to-nearest-cell-containing-1"></a>
<details>
<summary><strong>Distance to Nearest Cell Containing 1</strong> <span>— Multi-source BFS · grid shortest distance</span></summary>

> **Pattern:** Multi-source BFS · grid shortest distance  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Seed the queue with every cell containing 1 at distance 0, then propagate distances through four-directional neighbors.

## Complexity

```text
Time: O(m × n).
Auxiliary space: O(m × n) for the distance matrix and queue.
```

## C++ implementation

```cpp
vector<vector<int>> nearest(vector<vector<int>>& grid) {

    // Retrieving the dimensions of the grid

    int n = grid.size();  // Number of rows

    int m = grid[0].size();  // Number of columns

    // Creating a 2D vector to store the distances

    vector<vector<int>> dp(n, vector<int>(m, INT_MAX));

    // dp[i][j] represents the distance of cell (i, j) from the nearest cell with a value of 1

    queue<pair<int, int>> q;  // Queue for BFS traversal

    // Marking the distance of cells with 1 as 0 and enqueueing them

    for (int i = 0; i < n; i++) {

        for (int j = 0; j < m; j++) {

            if (grid[i][j] == 1) {

                dp[i][j] = 0;  // Distance to the same cell is 0

                q.push({i, j});  // Enqueue the cell (i, j) with a value of 1

            }

        }

    }

    // Vectors for exploring adjacent cells in all directions

    vector<int> dx = {1, -1, 0, 0};  // Change in row coordinate

    vector<int> dy = {0, 0, 1, -1};  // Change in column coordinate

    // BFS traversal

    while (!q.empty()) {

        int x = q.front().first;

        int y = q.front().second;

        q.pop();

        // Checking all four adjacent cells

        for (int i = 0; i < 4; i++) {

            int n_x = x + dx[i];  // New row coordinate

            int n_y = y + dy[i];  // New column coordinate

            // Validating the neighboring cell and updating its distance

            if (n_x >= 0 && n_x < n && n_y >= 0 && n_y < m && dp[n_x][n_y] == INT_MAX) {

                dp[n_x][n_y] = dp[x][y] + 1;  // Update the distance of the neighboring cell

                q.push({n_x, n_y});  // Enqueue the neighboring cell

            }

        }

    }

    return dp;  // Return the 2D vector containing the distances

}
```

## Pitfalls and edge cases

- If there is no cell containing 1, the current code leaves distances at `INT_MAX`; confirm whether the input guarantees at least one source.

## Active-recall questions

- [ ] Why not run one BFS per zero cell?
- [ ] Which cells seed the queue?
- [ ] What sentinel is returned when there are no sources?

## Related notes

- [01 Matrix](#note-01-matrix)
- [Rotting Oranges](#note-rotting-oranges)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-flood-fill"></a>
<details>
<summary><strong>Flood Fill</strong> <span>— DFS/BFS · connected component · grid</span></summary>

> **Pattern:** DFS/BFS · connected component · grid  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an image represented by an m x n grid of integers image, where image[i][j] represents the pixel value of the image. You are also given three integers sr, sc, and color. Your task is to perform a flood fill on the image starting from the pixel image[sr][sc].

To perform a flood fill:
1. Begin with the starting pixel and change its color to color.
2. Perform the same process for each pixel that is directly adjacent (pixels that share a side with the original pixel, either horizontally or vertically) and shares the same color as the starting pixel.
3. Keep repeating this process by checking neighboring pixels of the updated pixels and modifying their color if it matches the original color of the starting pixel.
4. The process stops when there are no more adjacent pixels of the original color to update.

Return the modified image after performing the flood fill.

## Core idea

Starting from the seed pixel, visit only four-directionally connected cells whose value equals the original color, and recolor them.

## Complexity

```text
Time Complexity: O(m × n) in worst case
       Space Complexity: O(m × n) in worst case
```

## C++ implementation

```cpp
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    vector<vector<int>> floodFill(vector<vector<int>>& image, int sr, int sc, int color) {
        const int m = image.size();
        const int n = image[0].size();
        const int originalColor = image[sr][sc];

        // No-op case: color is already what we want
        if (originalColor == color) return image;

        // Directions: up, down, left, right
        const vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};
        stack<pair<int, int>> stk;
        stk.push({sr, sc});
        image[sr][sc] = color; // mark when pushed so a cell is enqueued once

        while (!stk.empty()) {
            auto [x, y] = stk.top();
            stk.pop();

            for (const auto& [dx, dy] : directions) {
                int nx = x + dx;
                int ny = y + dy;

                // Bounds check and color match
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && image[nx][ny] == originalColor) {
                    stk.push({nx, ny});
                }
            }
        }

        return image;
    }
};
```

## Examples and test cases

<img width="1164" height="1052" alt="Screenshot 2025-07-11 082031" src="https://github.com/user-attachments/assets/1de5bfba-9453-414f-a72e-e912d916665c" />


```
Input: image = [[0,0,0],[0,0,0]], sr = 0, sc = 0, color = 0

Output: [[0,0,0],[0,0,0]]

Explanation:

The starting pixel is already colored with 0, which is the same as the target color. Therefore, no changes are made to the image.
```

## Pitfalls and edge cases

- Return immediately when the original color already equals the target color. Mark a cell when it is pushed/enqueued to avoid duplicate work.

## Active-recall questions

- [ ] Why must the original color be saved?
- [ ] Why is the same-color early return important?
- [ ] What changes if diagonal adjacency is allowed?

## Related notes

- [Number of Islands](#note-number-of-islands)
- [Surrounded Regions](#note-surrounded-regions)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-number-of-enclaves"></a>
<details>
<summary><strong>Number of Enclaves</strong> <span>— Boundary flood fill · connected components</span></summary>

> **Pattern:** Boundary flood fill · connected components  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an m x n binary matrix grid, where 0 represents a sea cell and 1 represents a land cell.

A move consists of walking from one land cell to another adjacent (4-directionally) land cell or walking off the boundary of the grid.

Return the number of land cells in grid for which we cannot walk off the boundary of the grid in any number of moves.

## Core idea

Flood-fill all land connected to the boundary. Any land cell left afterward is an enclave that cannot reach the boundary.

## Complexity

```text
Time Complexity: O(m * n)
       Space Complexity: O(m * n)
```

## C++ implementation

```cpp
#include <vector>
#include <stack>

class Solution {
public:
    int numEnclaves(std::vector<std::vector<int>>& grid) {
        int m = grid.size(), n = grid[0].size();
        
        // DFS function to mark all connected land cells
        auto dfs = [&](int x, int y, auto&& dfs_ref) -> void {
            // If out of bounds or cell is not land, return
            if (x < 0 || x >= m || y < 0 || y >= n || grid[x][y] == 0) return;
            grid[x][y] = 0; // Mark the cell as visited by setting it to 0
            
            // Move in all 4 directions
            dfs_ref(x + 1, y, dfs_ref);
            dfs_ref(x - 1, y, dfs_ref);
            dfs_ref(x, y + 1, dfs_ref);
            dfs_ref(x, y - 1, dfs_ref);
        };
        
        // Start DFS from all boundary cells
        for (int i = 0; i < m; ++i) {
            if (grid[i][0] == 1) dfs(i, 0, dfs); // Left boundary
            if (grid[i][n - 1] == 1) dfs(i, n - 1, dfs); // Right boundary
        }
        for (int j = 0; j < n; ++j) {
            if (grid[0][j] == 1) dfs(0, j, dfs); // Top boundary
            if (grid[m - 1][j] == 1) dfs(m - 1, j, dfs); // Bottom boundary
        }
        
        // Count remaining land cells (those that can't escape)
        int result = 0;
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 1) result++;
            }
        }
        
        return result;
    }
};
```

## Examples and test cases

![Screenshot 2025-05-19 194957](https://github.com/user-attachments/assets/e99d4a2f-0b82-4282-ae94-9dfdf2538943)

## Pitfalls and edge cases

- Start from every boundary land cell, and avoid processing corner cells repeatedly if using a shared helper. Confirm whether the problem defines four-directional adjacency.

## Active-recall questions

- [ ] Why start from the boundary instead of each land cell?
- [ ] What does an unvisited land cell mean at the end?
- [ ] Which directions define connectivity?

## Related notes

- [Surrounded Regions](#note-surrounded-regions)
- [Number of Islands](#note-number-of-islands)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-number-of-islands"></a>
<details>
<summary><strong>Number of Islands</strong> <span>— Grid DFS/BFS · connected components</span></summary>

> **Pattern:** Grid DFS/BFS · connected components  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an m x n 2D binary grid grid which represents a map of '1's (land) and '0's (water), return the number of islands.

An island is surrounded by water and is formed by connecting adjacent lands horizontally or vertically. You may assume all four edges of the grid are all surrounded by water.

## Core idea

Scan every cell. Each unvisited land cell starts a new island; traverse its entire four-directionally connected component and mark it visited.

## Complexity

```text
Time: O(m × n)
Auxiliary space: O(m × n) worst case for the explicit DFS stack. The grid is modified in place.
```

## C++ implementation

```cpp
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    int numIslands(vector<vector<char>>& grid) {
        if (grid.empty() || grid[0].empty()) return 0;
        
        int m = int(grid.size());
        int n = int(grid[0].size());
        int islandCount = 0;
        
        // Directions: up, down, left, right
        const vector<pair<int,int>> directions{{-1,0}, {1,0}, {0,-1}, {0,1}};
        
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == '1') {
                    ++islandCount;
                    // Use DFS to mark all connected land as visited
                    markIsland(grid, i, j, m, n, directions);
                }
            }
        }
        return islandCount;
    }

private:
    void markIsland(vector<vector<char>>& grid, int x, int y, int m, int n,
                    const vector<pair<int,int>>& directions) {
        stack<pair<int,int>> stk;
        stk.emplace(x, y);
        grid[x][y] = '0'; // mark visited by sinking the island
        
        while (!stk.empty()) {
            auto [cx, cy] = stk.top();
            stk.pop();
            
            for (const auto& [dx, dy] : directions) {
                int nx = cx + dx;
                int ny = cy + dy;
                if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == '1') {
                    grid[nx][ny] = '0';  // mark visited
                    stk.emplace(nx, ny);
                }
            }
        }
    }
};
```

## Examples and test cases

```
Input: grid = [
  ["1","1","1","1","0"],
  ["1","1","0","1","0"],
  ["1","1","0","0","0"],
  ["0","0","0","0","0"]
]
Output: 1
```

```
Input: grid = [
  ["1","1","0","0","0"],
  ["1","1","0","0","0"],
  ["0","0","1","0","0"],
  ["0","0","0","1","1"]
]
Output: 3
```

## Pitfalls and edge cases

- The iterative stack can hold O(mn) cells in the worst case, so the source’s O(min(m,n)) auxiliary-space claim is not a safe general bound. This implementation mutates the grid.

## Active-recall questions

- [ ] Why does each island increment the answer once?
- [ ] What is the worst-case explicit-stack size?
- [ ] How would you avoid mutating the input?

## Related notes

- [Flood Fill](#note-flood-fill)
- [Number of Enclaves](#note-number-of-enclaves)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-replace-surrounded-o-regions"></a>
<details>
<summary><strong>Replace Surrounded O Regions</strong> <span>— Boundary flood fill · capture regions</span></summary>

> **Pattern:** Boundary flood fill · capture regions  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Preserve every `O` connected to a boundary `O`; convert the remaining `O` cells to `X`. The boundary-connected cells cannot be fully surrounded.

## Complexity

```text
Time: O(m × n).
Auxiliary space: O(m × n) worst case for recursive traversal.
```

## C++ implementation

```cpp
class Solution {

public:

    // Helper function for flood fill

    void floodFill(vector<vector<char>>& screen, int x, int y, char targetC, char newC) {

        // Base cases: Out of bounds or not the target color

        if (x < 0 || x >= screen.size() || y < 0 || y >= screen[0].size() || screen[x][y] != targetC)

            return;

        

        // Change the current cell to the new color

        screen[x][y] = newC;

        

        // Recursive calls for adjacent cells

        floodFill(screen, x + 1, y, targetC, newC);

        floodFill(screen, x - 1, y, targetC, newC);

        floodFill(screen, x, y + 1, targetC, newC);

        floodFill(screen, x, y - 1, targetC, newC);

    }

    

    vector<vector<char>> fill(int n, int m, vector<vector<char>>& mat) {

        // Perform flood fill for boundary cells

        for (int i = 0; i < n; ++i) {

            for (int j = 0; j < m; ++j) {

                // If a boundary cell is 'O', start flood fill

                if ((i == 0 || i == n - 1 || j == 0 || j == m - 1) && mat[i][j] == 'O') {

                    floodFill(mat, i, j, 'O', '-'); // Replace 'O' with '-' as temporary marker

                }

            }

        }

        

        // Finalize the filled regions

        for (int i = 0; i < n; ++i) {

            for (int j = 0; j < m; ++j) {

                if (mat[i][j] == 'O') {

                    mat[i][j] = 'X'; // Remaining 'O' cells are changed to 'X'

                } else if (mat[i][j] == '-') {

                    mat[i][j] = 'O'; // Revert temporary markers '-' back to 'O'

                }

            }

        }

        

        return mat;

    }

};
```

## Pitfalls and edge cases

- Use a temporary marker that cannot be confused with the input symbols. Check single-row and single-column boards.

## Active-recall questions

- [ ] Why are boundary-connected O cells safe?
- [ ] What does the temporary marker represent?
- [ ] Why is this approach simpler than testing every region?

## Related notes

- [Surrounded Regions](#note-surrounded-regions)
- [Number of Enclaves](#note-number-of-enclaves)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-rotting-oranges"></a>
<details>
<summary><strong>Rotting Oranges</strong> <span>— Multi-source BFS · minute-by-minute spread</span></summary>

> **Pattern:** Multi-source BFS · minute-by-minute spread  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an m x n grid where each cell can have one of three values:
- 0 representing an empty cell,
- 1 representing a fresh orange, or
- 2 representing a rotten orange.

Every minute, any fresh orange that is 4-directionally adjacent to a rotten orange becomes rotten.

Return the minimum number of minutes that must elapse until no cell has a fresh orange. If this is impossible, return -1.

## Core idea

Put every initially rotten orange into the queue. Process the queue level by level; each level represents one minute of spread to adjacent fresh oranges.

## Complexity

```text
Time Complexity: O(m*n)
       Space Complexity: O(m*n)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
using namespace std;

class Solution {
public:
    int orangesRotting(vector<vector<int>>& grid) {
        int m = grid.size();
        int n = grid[0].size();
        queue<pair<int,int>> q; // positions of rotten oranges
        int freshCount = 0;

        // Directions for 4-adjacency: up, down, left, right
        const vector<pair<int,int>> directions = {{-1,0},{1,0},{0,-1},{0,1}};

        // Initialize queue with all rotten oranges and count fresh ones
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 2) {
                    q.emplace(i, j);
                } else if (grid[i][j] == 1) {
                    ++freshCount;
                }
            }
        }

        if (freshCount == 0) return 0; // no fresh oranges to rot

        int minutes = 0;

        // BFS level by level
        while (!q.empty()) {
            int levelSize = q.size();
            bool infectedThisRound = false;

            for (int i = 0; i < levelSize; ++i) {
                auto [x, y] = q.front(); q.pop();

                for (auto& dir : directions) {
                    int nx = x + dir.first;
                    int ny = y + dir.second;

                    // Check boundaries and if neighbor is fresh
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n && grid[nx][ny] == 1) {
                        grid[nx][ny] = 2;       // rot this orange
                        --freshCount;
                        q.emplace(nx, ny);
                        infectedThisRound = true;
                    }
                }
            }

            if (infectedThisRound) {
                ++minutes;  // increment only if some oranges got infected this round
            }
        }

        return (freshCount == 0) ? minutes : -1;
    }
};
```

## Examples and test cases

<img width="1746" height="974" alt="Screenshot 2025-07-11 084638" src="https://github.com/user-attachments/assets/bdaf0f95-4c1a-446d-b499-84e854c08676" />

## Pitfalls and edge cases

- Count fresh oranges first and decrement when an orange is enqueued. If fresh oranges remain after BFS, return -1; if none were fresh, return 0.

## Active-recall questions

- [ ] Why is this multi-source BFS?
- [ ] What does one level represent?
- [ ] How do you distinguish an unreachable fresh orange?

## Related notes

- [01 Matrix](#note-01-matrix)
- [Distance to Nearest Cell Containing 1](#note-distance-to-nearest-cell-containing-1)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-shortest-path-in-a-binary-maze"></a>
<details>
<summary><strong>Shortest Path in a Binary Maze</strong> <span>— BFS · 4-directional grid shortest path</span></summary>

> **Pattern:** BFS · 4-directional grid shortest path  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Run BFS from the supplied source cell and expand through valid open cells. In an unweighted maze, the first distance assigned to a cell is optimal.

## Complexity

```text
Time: O(m × n).
Auxiliary space: O(m × n) for BFS distance/visited state and queue.
```

## C++ implementation

```cpp
#include <vector>

#include <queue>

#include <climits>

using namespace std;

class Solution {

public:

    int shortestPathBinaryMatrix(vector<vector<int>>& grid, int srcRow, int srcCol, int destRow, int destCol) {

        int n = grid.size();

        int m = grid[0].size();

        // Check if source or destination cell is blocked

        if (grid[srcRow][srcCol] == 0 || grid[destRow][destCol] == 0) {

            return -1;

        }

        // Array to store the shortest distance from source to each cell

        vector<vector<int>> dist(n, vector<int>(m, INT_MAX));

        // Queue for BFS traversal

        queue<pair<int, int>> q;

        // Starting from the source cell

        q.push({srcRow, srcCol});

        dist[srcRow][srcCol] = 0;

        // Possible movements in 8 directions (horizontal, vertical, diagonal)

        vector<int> dr = {-1, -1, -1, 0, 0, 1, 1, 1};

        vector<int> dc = {-1, 0, 1, -1, 1, -1, 0, 1};

        // Perform BFS traversal

        while (!q.empty()) {

            int currRow = q.front().first;

            int currCol = q.front().second;

            q.pop();

            // If the destination cell is reached, return the shortest distance

            if (currRow == destRow && currCol == destCol) {

                return dist[currRow][currCol];

            }

            // Explore the neighbors of the current cell

            for (int i = 0; i < 8; i++) {

                int newRow = currRow + dr[i];

                int newCol = currCol + dc[i];

                // Check if the neighbor is within the grid boundaries

                if (newRow >= 0 && newRow < n && newCol >= 0 && newCol < m && grid[newRow][newCol] == 1) {

                    // Update the distance if a shorter path is found

                    if (dist[currRow][currCol] + 1 < dist[newRow][newCol]) {

                        dist[newRow][newCol] = dist[currRow][currCol] + 1;

                        q.push({newRow, newCol});

                    }

                }

            }

        }

        // If the destination cell is not reachable

        return -1;

    }

};
```

## Pitfalls and edge cases

- The source snippet uses a method name similar to Binary Matrix but accepts arbitrary source and destination coordinates. Check row/column bounds and whether source/destination cells are traversable.

## Active-recall questions

- [ ] What is the difference from Binary Matrix?
- [ ] Why can visited be encoded by a distance value?
- [ ] How does the allowed direction set change the result?

## Related notes

- [Shortest Path in Binary Matrix](#note-shortest-path-in-binary-matrix)
- [BFS Traversal](#note-bfs-traversal)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-shortest-path-in-binary-matrix"></a>
<details>
<summary><strong>Shortest Path in Binary Matrix</strong> <span>— BFS · 8-directional grid shortest path</span></summary>

> **Pattern:** BFS · 8-directional grid shortest path  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an n x n binary matrix grid, return the length of the shortest clear path in the matrix. If there is no clear path, return -1.

A clear path in a binary matrix is a path from the top-left cell (i.e., (0, 0)) to the bottom-right cell (i.e., (n - 1, n - 1)) such that:
- All the visited cells of the path are 0.
- All the adjacent cells of the path are 8-directionally connected (i.e., they are different and they share an edge or a corner).

The length of a clear path is the number of visited cells of this path.

## Core idea

BFS from the top-left cell to the bottom-right cell. Each move has unit cost and may use any of the eight neighboring directions; the first reached target has minimum path length.

## Complexity

```text
Time Complexity: O(n^2)
       Space Complexity: O(n^2)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <utility>

using namespace std;

class Solution {
public:
    int shortestPathBinaryMatrix(vector<vector<int>>& grid) {
        int n = grid.size();
        if (grid[0][0] != 0 || grid[n-1][n-1] != 0)
            return -1;
        
        // Directions: 8 possible moves (up, down, left, right, and diagonals)
        vector<pair<int, int>> directions = {
            {0, 1}, {1, 0}, {1, 1},
            {-1, 0}, {0, -1}, {-1, -1},
            {1, -1}, {-1, 1}
        };

        queue<pair<int, int>> q;
        q.emplace(0, 0);
        grid[0][0] = 1; // use grid to track visited and path length

        while (!q.empty()) {
            auto [x, y] = q.front(); q.pop();
            int dist = grid[x][y];
            if (x == n - 1 && y == n - 1)
                return dist;

            for (const auto& [dx, dy] : directions) {
                int nx = x + dx, ny = y + dy;
                if (nx >= 0 && ny >= 0 && nx < n && ny < n && grid[nx][ny] == 0) {
                    q.emplace(nx, ny);
                    grid[nx][ny] = dist + 1; // mark as visited with distance
                }
            }
        }

        return -1;
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 145837](https://github.com/user-attachments/assets/8f2ba460-a132-46f2-b18d-ea652c9ca32a)

## Pitfalls and edge cases

- Check that both endpoints are open before searching. Path length counts visited cells in this problem, not just edges.

## Active-recall questions

- [ ] How many directions are allowed?
- [ ] Why does the first BFS arrival give the shortest path?
- [ ] Does the path length count cells or edges?

## Related notes

- [Shortest Path in a Binary Maze](#note-shortest-path-in-a-binary-maze)
- [Word Ladder](#note-word-ladder)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-sliding-puzzle"></a>
<details>
<summary><strong>Sliding Puzzle</strong> <span>— BFS · state-space search · encoding</span></summary>

> **Pattern:** BFS · state-space search · encoding  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

On an 2 x 3 board, there are five tiles labeled from 1 to 5, and an empty square represented by 0. A move consists of choosing 0 and a 4-directionally adjacent number and swapping it.

The state of the board is solved if and only if the board is [[1,2,3],[4,5,0]].

Given the puzzle board board, return the least number of moves required so that the state of the board is solved. If it is impossible for the state of the board to be solved, return -1.

## Core idea

Encode each board configuration as a string. BFS explores states in increasing number of moves; swap the blank with each legal neighbor to generate next states.

## Complexity

```text
Time Complexity: O(N!)
       Space Complexity: O(N!)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <string>
#include <queue>
#include <unordered_set>

using namespace std;

class Solution {
public:
    int slidingPuzzle(vector<vector<int>>& board) {
        // Encode the 2x3 board as a string, e.g. "123450"
        string start;
        for (auto& row : board)
            for (int num : row)
                start += to_string(num);

        const string target = "123450";

        // Neighbors list: for each position in the string, indices where 0 can move
        vector<vector<int>> neighbors = {
            {1, 3},    // pos 0 neighbors
            {0, 2, 4}, // pos 1 neighbors
            {1, 5},    // pos 2 neighbors
            {0, 4},    // pos 3 neighbors
            {1, 3, 5}, // pos 4 neighbors
            {2, 4}     // pos 5 neighbors
        };

        queue<pair<string, int>> q; // {state, moves}
        unordered_set<string> visited;

        q.push({start, 0});
        visited.insert(start);

        while (!q.empty()) {
            auto [state, moves] = q.front();
            q.pop();

            if (state == target)
                return moves;

            int zeroPos = state.find('0');

            // Explore all valid swaps of zero with neighbors
            for (int nextPos : neighbors[zeroPos]) {
                string newState = state;
                swap(newState[zeroPos], newState[nextPos]);

                if (!visited.count(newState)) {
                    visited.insert(newState);
                    q.push({newState, moves + 1});
                }
            }
        }

        return -1; // Unsolvable
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/08ea637a-8df9-4b82-8bea-2550fe0e8f6a" width="500" />


<img src="https://github.com/user-attachments/assets/3360a1dd-60c6-420e-8371-bf3713384d58" width="500" />

## Pitfalls and edge cases

- Mark a state visited when enqueuing it. The neighbor index map is specific to the 2×3 board; a different board shape needs a different map.

## Active-recall questions

- [ ] What is a search state?
- [ ] Why does BFS minimize moves?
- [ ] What does the neighbor table encode?

## Related notes

- [Word Ladder](#note-word-ladder)
- [Snake and Ladder](#note-snake-and-ladder)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-snake-and-ladder"></a>
<details>
<summary><strong>Snake and Ladder</strong> <span>— BFS · board-state graph · shortest dice throws</span></summary>

> **Pattern:** BFS · board-state graph · shortest dice throws  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Treat each board square as a vertex. From a square, generate all legal dice destinations, apply a snake or ladder transition, and BFS for the minimum throws.

## Complexity

```text
Time: O(N²) for an N × N board, since each square is processed with at most six dice transitions.
Auxiliary space: O(N²) for the visited state and BFS queue.
```

## C++ implementation

```cpp
/*  
    Time Complexity : O(N ^ 2)
    Space Complexity : O(N ^ 2)
    
    Where 'N' is the number of rows and number of columns in board.
*/

#include <queue>
#include <climits>

class Coordinates
{
public:
    int rowNumber, columnNumber;

    //  Constructor will take size of board and cellNumber
    Coordinates(int cellNumber, int n)
    {
        //  Formula for conversion of cellNumber to Coordinates
        rowNumber = (cellNumber - 1) / n;
        columnNumber = (cellNumber - 1) % n;
 
        if (rowNumber % 2 == 1)
        {
            columnNumber = (n - 1) - columnNumber;
        }
 
        rowNumber = (n - 1) - rowNumber;
    }
};

int minDiceThrowToLastCell(int **board, int n)
{
    int *minDiceThrow, i;
    minDiceThrow = new int[(n * n) + 1];

    //  Initializing the minDiceThrow for all the cells to INT_MAX;
    for (i = 1; i <= n * n; i++)
    {
        minDiceThrow[i] = INT_MAX;
    }

    /*
        We will store cellNumber in the queue where the front of the queue will 
        always contain a cell which can be reached by minimum dice throw from start (cellNumber = 1).

        We will BFS Technique to maintain the queue.
    */
    queue<int> Q;

    // As we are starting from cell 1
    minDiceThrow[1] = 0;
    Q.push(1);

    while (!Q.empty())
    {
        int curCellNumber = Q.front();
        Q.pop();

        for (i = 1; i <= 6 && curCellNumber + i <= n * n; i++)
        {
            int nextCellNumber = i + curCellNumber;
            Coordinates nextCell(nextCellNumber, n);

            //  Check for Snake or Ladder
            if (board[nextCell.rowNumber][nextCell.columnNumber] != -1)
            {
                nextCellNumber = board[nextCell.rowNumber][nextCell.columnNumber];
            }

            //  If we have a better minimum
            if (minDiceThrow[nextCellNumber] > minDiceThrow[curCellNumber] + 1)
            {
                minDiceThrow[nextCellNumber] = minDiceThrow[curCellNumber] + 1;
                Q.push(nextCellNumber);
            }
        }
    }

    int finalMinDiceThrowToLastCell = minDiceThrow[n * n];

    //  If it's impossible to reach the last cell
    if (finalMinDiceThrowToLastCell == INT_MAX)
    {
        finalMinDiceThrowToLastCell = -1;
    }

    //  Deleting Dynamic MinDiceThrow Array
    delete[] minDiceThrow;

    return finalMinDiceThrowToLastCell;
}
```

## Pitfalls and edge cases

- Convert between square labels and row/column coordinates carefully; board rows alternate direction. Follow the exact problem rule for chained jumps and dice maximum.

## Active-recall questions

- [ ] What is a vertex in this model?
- [ ] How are square labels mapped to coordinates?
- [ ] Why is BFS suitable?

## Related notes

- [Sliding Puzzle](#note-sliding-puzzle)
- [Word Ladder](#note-word-ladder)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-surrounded-regions"></a>
<details>
<summary><strong>Surrounded Regions</strong> <span>— Boundary flood fill · grid component</span></summary>

> **Pattern:** Boundary flood fill · grid component  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an m x n matrix board containing letters 'X' and 'O', capture regions that are surrounded:

- Connect: A cell is connected to adjacent cells horizontally or vertically.
- Region: To form a region connect every 'O' cell.
- Surround: The region is surrounded with 'X' cells if you can connect the region with 'X' cells and none of the region cells are on the edge of the board.

To capture a surrounded region, replace all 'O's with 'X's in-place within the original board. You do not need to return anything.

## Core idea

Mark all `O` cells reachable from the border as safe. Flip every other `O` to `X`, then restore the temporary safe marker to `O`.

## Complexity

```text
Time Complexity: O(m * n)
       Space Complexity: O(m * n)
```

## C++ implementation

```cpp
#include <vector>
#include <stack>

using namespace std;

class Solution {
public:
    void solve(vector<vector<char>>& board) {
        int m = board.size();
        int n = board[0].size();

        // Helper function for DFS
        auto dfs = [&](int i, int j) {
            // Stack for DFS, marking safe cells (connected to the boundary)
            stack<pair<int, int>> stk;
            stk.push({i, j});
            board[i][j] = 'S'; // Mark as safe (Temporary placeholder)
            
            while (!stk.empty()) {
                auto [x, y] = stk.top();
                stk.pop();
                
                // Check all 4 possible directions
                for (const auto& dir : vector<pair<int, int>>{{-1, 0}, {1, 0}, {0, -1}, {0, 1}}) {
                    int nx = x + dir.first;
                    int ny = y + dir.second;
                    if (nx >= 0 && nx < m && ny >= 0 && ny < n && board[nx][ny] == 'O') {
                        board[nx][ny] = 'S'; // Mark as safe
                        stk.push({nx, ny});
                    }
                }
            }
        };

        // Step 1: Mark all 'O's connected to the borders as safe ('S')
        // Check top and bottom borders
        for (int i = 0; i < m; ++i) {
            if (board[i][0] == 'O') dfs(i, 0);
            if (board[i][n-1] == 'O') dfs(i, n-1);
        }
        
        // Check left and right borders
        for (int j = 0; j < n; ++j) {
            if (board[0][j] == 'O') dfs(0, j);
            if (board[m-1][j] == 'O') dfs(m-1, j);
        }
        
        // Step 2: Capture all surrounded regions ('O' -> 'X')
        // and restore safe regions ('S' -> 'O')
        for (int i = 0; i < m; ++i) {
            for (int j = 0; j < n; ++j) {
                if (board[i][j] == 'O') {
                    board[i][j] = 'X';  // Surrounded 'O' becomes 'X'
                } else if (board[i][j] == 'S') {
                    board[i][j] = 'O';  // Safe 'O' returns to original 'O'
                }
            }
        }
    }
};
```

## Examples and test cases

![Screenshot 2025-05-19 194935](https://github.com/user-attachments/assets/7709ae92-f176-44e2-8178-78c444c69cc1)

## Pitfalls and edge cases

- Do not flip boundary-connected regions. Handle empty boards before accessing `board[0]`.

## Active-recall questions

- [ ] Why is a boundary search sufficient?
- [ ] What does the marker protect?
- [ ] What are the empty-board edge cases?

## Related notes

- [Replace Surrounded O Regions](#note-replace-surrounded-o-regions)
- [Number of Enclaves](#note-number-of-enclaves)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-word-ladder"></a>
<details>
<summary><strong>Word Ladder</strong> <span>— BFS · implicit word graph · shortest transformation</span></summary>

> **Pattern:** BFS · implicit word graph · shortest transformation  
> **Section:** [BFS, DFS & Grid Traversal](#topic-01-bfs-dfs-and-grids)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

A transformation sequence from word beginWord to word endWord using a dictionary wordList is a sequence of words beginWord → s₁ → s₂ → ... → sₖ such that:

- Every adjacent pair of words differs by a single letter.
- Every sᵢ for 1 ≤ i ≤ k is in wordList. Note that beginWord does not need to be in wordList.
- sₖ == endWord

Given two words, beginWord and endWord, and a dictionary wordList, return the number of words in the shortest 
transformation sequence from beginWord to endWord, or 0 if no such sequence exists.

## Core idea

Treat each dictionary word as a vertex; connect words that differ by one letter. BFS finds the shortest transformation sequence. Generate neighbors by changing one character rather than building every pairwise edge.

## Complexity

```text
Time Complexity: O(N * L)
       Space Complexity: O(N * L), O(N), O(N)
```

## C++ implementation

```cpp
#include <string>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>

using namespace std;

class Solution {
public:
    int ladderLength(const string& beginWord, const string& endWord, const vector<string>& wordList) {
        unordered_set<string> wordSet(wordList.begin(), wordList.end());
        if (wordSet.find(endWord) == wordSet.end()) return 0; // endWord not in dict
        
        // Preprocessing: Build a map from intermediate words to possible words
        unordered_map<string, vector<string>> allComboDict;
        int L = beginWord.size();
        
        for (const auto& word : wordSet) {
            for (int i = 0; i < L; ++i) {
                string intermediate = word;
                intermediate[i] = '*';
                allComboDict[intermediate].push_back(word);
            }
        }
        
        // BFS initialization
        queue<pair<string, int>> q;
        q.emplace(beginWord, 1);
        unordered_set<string> visited;
        visited.insert(beginWord);
        
        while (!q.empty()) {
            auto [currentWord, level] = q.front(); q.pop();
            
            for (int i = 0; i < L; ++i) {
                string intermediate = currentWord;
                intermediate[i] = '*';
                
                for (const string& nextWord : allComboDict[intermediate]) {
                    if (nextWord == endWord) return level + 1;
                    if (visited.find(nextWord) == visited.end()) {
                        visited.insert(nextWord);
                        q.emplace(nextWord, level + 1);
                    }
                }
                // Clear to prevent redundant processing (optimization)
                allComboDict[intermediate].clear();
            }
        }
        return 0;
    }
};
```

## Examples and test cases

```
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log","cog"]
Output: 5
Explanation: One shortest transformation sequence is "hit" -> "hot" -> "dot" -> "dog" -> cog", which is 5 words long.
```

```
Input: beginWord = "hit", endWord = "cog", wordList = ["hot","dot","dog","lot","log"]
Output: 0
Explanation: The endWord "cog" is not in wordList, therefore there is no valid transformation sequence.
```

## Pitfalls and edge cases

- The returned sequence length may count words, not transformations. Remove words from the unvisited set when enqueuing to avoid repeated work.

## Active-recall questions

- [ ] What is one edge in the word graph?
- [ ] Why remove a word when enqueuing?
- [ ] Why may the answer be number of words rather than number of changes?

## Related notes

- [Bus Routes](#note-bus-routes)
- [Sliding Puzzle](#note-sliding-puzzle)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="topic-02-directed-graphs-and-topological-sort"></a>
## Directed Graphs & Topological Ordering

Directed-cycle detection, dependency ordering, safe states, and leaf-removal techniques.

<a id="note-alien-dictionary"></a>
<details>
<summary><strong>Alien Dictionary</strong> <span>— Topological sort · precedence constraints</span></summary>

> **Pattern:** Topological sort · precedence constraints  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

A new alien language uses the English alphabet, but the order of letters is unknown. You are given a list of words[] from the alien language’s dictionary, where the words are claimed to be sorted lexicographically according to the language’s rules.

Your task is to determine the correct order of letters in this alien language based on the given words. If the order is valid, return a string containing the unique letters in lexicographically increasing order as per the new language's rules. If there are multiple valid orders, return any one of them.

However, if the given arrangement of words is inconsistent with any possible letter ordering, return an empty string ("").

  A string a is lexicographically smaller than a string b if, at the first position where they differ, the character in a   appears earlier in the alien language than the corresponding character in b. If all characters in the shorter word
  match the beginning of the longer word, the shorter word is considered smaller.

Note: Your implementation will be tested using a driver code. It will print true if your returned order correctly follows the alien language’s lexicographic rules; otherwise, it will print false.

## Core idea

Compare adjacent dictionary words. The first differing characters define a precedence edge; topologically sort all distinct characters.

## Complexity

```text
Time Complexity: O(N * L) for graph construction, O(V + E) for topological sort
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>
#include <unordered_set>
#include <queue>
#include <string>

using namespace std;

string alienOrder(const vector<string>& words) {
    unordered_map<char, unordered_set<char>> graph;  // adjacency list
    unordered_map<char, int> indegree;               // indegree count

    // Step 1: Initialize graph nodes
    for (const auto& word : words)
        for (char c : word)
            indegree[c] = 0;

    // Step 2: Build graph from adjacent word comparisons
    for (size_t i = 0; i + 1 < words.size(); ++i) {
        const string& w1 = words[i];
        const string& w2 = words[i + 1];
        size_t len = min(w1.size(), w2.size());
        bool found_diff = false;

        for (size_t j = 0; j < len; ++j) {
            char a = w1[j], b = w2[j];
            if (a != b) {
                if (!graph[a].count(b)) {
                    graph[a].insert(b);
                    indegree[b]++;
                }
                found_diff = true;
                break;
            }
        }

        // Edge case: ["abc", "ab"] is invalid
        if (!found_diff && w1.size() > w2.size())
            return "";
    }

    // Step 3: Topological Sort (Kahn's Algorithm)
    queue<char> q;
    for (auto& [ch, deg] : indegree)
        if (deg == 0)
            q.push(ch);

    string order;
    while (!q.empty()) {
        char curr = q.front(); q.pop();
        order += curr;

        for (char neighbor : graph[curr]) {
            if (--indegree[neighbor] == 0)
                q.push(neighbor);
        }
    }

    return (order.size() == indegree.size()) ? order : "";
}
```

## Examples and test cases

```
Input: words[] = ["baa", "abcd", "abca", "cab", "cad"]
Output: true
Explanation: A possible corrct order of letters in the alien dictionary is "bdac".
The pair "baa" and "abcd" suggests 'b' appears before 'a' in the alien dictionary.
The pair "abcd" and "abca" suggests 'd' appears before 'a' in the alien dictionary.
The pair "abca" and "cab" suggests 'a' appears before 'c' in the alien dictionary.
The pair "cab" and "cad" suggests 'b' appears before 'd' in the alien dictionary.
So, 'b' → 'd' → 'a' → 'c' is a valid ordering.
```

```
Input: words[] = ["caa", "aaa", "aab"]
Output: true
Explanation: A possible corrct order of letters in the alien dictionary is "cab".
The pair "caa" and "aaa" suggests 'c' appears before 'a'.
The pair "aaa" and "aab" suggests 'a' appear before 'b' in the alien dictionary. 
So, 'c' → 'a' → 'b' is a valid ordering.
```

```
Input: words[] = ["ab", "cd", "ef", "ad"]
Output: ""
Explanation: No valid ordering of letters is possible.
The pair "ab" and "ef" suggests "a" appears before "e".
The pair "ef" and "ad" suggests "e" appears before "a", which contradicts the ordering rules.
```

## Pitfalls and edge cases

- A longer word before its exact prefix is invalid. Deduplicate edges before increasing indegree. If the output omits any known character, the precedence graph contains a cycle.

## Active-recall questions

- [ ] Why compare only adjacent words?
- [ ] What edge comes from the first differing character?
- [ ] What makes a prefix ordering invalid?

## Related notes

- [Topological Sort](#note-topological-sort)
- [Course Schedule II](#note-course-schedule-ii)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-course-schedule"></a>
<details>
<summary><strong>Course Schedule</strong> <span>— Directed cycle detection · DFS states</span></summary>

> **Pattern:** Directed cycle detection · DFS states  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1. You are given an array prerequisites where prerequisites[i] = [ai, bi] indicates that you must take course bi first if you want to take course ai.

- For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.

Return true if you can finish all courses. Otherwise, return false.

## Core idea

Use three states: unvisited, currently in the recursion path, and fully processed. An edge to a currently visiting node is a directed cycle.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <vector>

class Solution {
public:
    bool canFinish(int numCourses, const std::vector<std::vector<int>>& prerequisites) {
        // Build adjacency list graph: course -> list of courses depending on it
        std::vector<std::vector<int>> graph(numCourses);
        for (const auto& pre : prerequisites) {
            graph[pre[1]].push_back(pre[0]);
        }

        // States: 0 = unvisited, -1 = visiting, 1 = visited
        std::vector<int> states(numCourses, 0);

        // DFS to detect cycle
        for (int course = 0; course < numCourses; ++course) {
            if (states[course] == 0 && hasCycle(course, graph, states)) {
                return false; // cycle detected
            }
        }
        return true; // no cycle found
    }

private:
    bool hasCycle(int node, const std::vector<std::vector<int>>& graph, std::vector<int>& states) {
        states[node] = -1; // mark as visiting
        for (int neighbor : graph[node]) {
            if (states[neighbor] == -1) {
                return true; // back edge found, cycle detected
            }
            if (states[neighbor] == 0 && hasCycle(neighbor, graph, states)) {
                return true; // cycle detected in deeper recursion
            }
        }
        states[node] = 1; // mark as visited, no cycle through this node
        return false;
    }
};
```

## Examples and test cases

```
Input: numCourses = 2, prerequisites = [[1,0]]
Output: true
Explanation: There are a total of 2 courses to take. 
To take course 1 you should have finished course 0. So it is possible.
```

```
Input: numCourses = 2, prerequisites = [[1,0],[0,1]]
Output: false
Explanation: There are a total of 2 courses to take. 
To take course 1 you should have finished course 0, and to take course 0 you should also have finished course 1. So it is impossible.
```

## Pitfalls and edge cases

- Do not treat every visited neighbor as a cycle: an edge to a fully processed node is safe. Cover disconnected components.

## Active-recall questions

- [ ] What do the three states mean?
- [ ] Which state transition detects a cycle?
- [ ] Why does a completed node not imply a cycle?

## Related notes

- [Detect Cycle in a Directed Graph](#note-detect-cycle-in-a-directed-graph)
- [Course Schedule II](#note-course-schedule-ii)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-course-schedule-ii"></a>
<details>
<summary><strong>Course Schedule II</strong> <span>— Topological sort · dependency ordering</span></summary>

> **Pattern:** Topological sort · dependency ordering  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are a total of numCourses courses you have to take, labeled from 0 to numCourses - 1. You are given an array prerequisites where prerequisites[i] = [ai, bi] indicates that you must take course bi first if you want to take course ai.

- For example, the pair [0, 1], indicates that to take course 0 you have to first take course 1.

Return the ordering of courses you should take to finish all courses. If there are many valid answers, return any of them. If it is impossible to finish all courses, return an empty array.

## Core idea

Build a directed edge from each prerequisite to the course that depends on it. Kahn’s algorithm produces a valid order if all vertices are processed.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <unordered_map>
#include <unordered_set>

using namespace std;

vector<int> findOrder(int numCourses, vector<vector<int>>& prerequisites) {
    // Step 1: Build the graph and compute in-degrees
    vector<int> inDegree(numCourses, 0);
    unordered_map<int, vector<int>> graph;
    
    for (const auto& prereq : prerequisites) {
        int course = prereq[0];
        int prerequisite = prereq[1];
        graph[prerequisite].push_back(course);  // Add directed edge prerequisite -> course
        inDegree[course]++;  // Increment in-degree for the course
    }

    // Step 2: Use a queue to process courses with zero in-degree
    queue<int> q;
    for (int i = 0; i < numCourses; i++) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    // Step 3: Process the queue and construct the topological order
    vector<int> order;
    while (!q.empty()) {
        int course = q.front();
        q.pop();
        order.push_back(course);

        // Reduce in-degree of neighboring courses
        for (int nextCourse : graph[course]) {
            inDegree[nextCourse]--;
            if (inDegree[nextCourse] == 0) {
                q.push(nextCourse);
            }
        }
    }

    // Step 4: If we processed all courses, return the order; otherwise, return empty
    return order.size() == numCourses ? order : vector<int>();
}
```

## Examples and test cases

```
Input: numCourses = 2, prerequisites = [[1,0]]
Output: [0,1]
Explanation: There are a total of 2 courses to take. To take course 1 you should have finished course 0. So the correct course order is [0,1].
```

```
Input: numCourses = 4, prerequisites = [[1,0],[2,0],[3,1],[3,2]]
Output: [0,2,1,3]
Explanation: There are a total of 4 courses to take. To take course 3 you should have finished both courses 1 and 2. Both courses 1 and 2 should be taken after you finished course 0.
So one correct course order is [0,1,2,3]. Another correct ordering is [0,2,1,3].
```

```
Input: numCourses = 1, prerequisites = []
Output: [0]
```

## Pitfalls and edge cases

- The edge direction matters. If fewer than `numCourses` vertices are emitted, a cycle prevents completion.

## Active-recall questions

- [ ] How should `[course, prerequisite]` become an edge?
- [ ] What does indegree zero mean?
- [ ] How do you detect a cycle with Kahn’s algorithm?

## Related notes

- [Course Schedule](#note-course-schedule)
- [Topological Sort](#note-topological-sort)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-detect-cycle-in-a-directed-graph"></a>
<details>
<summary><strong>Detect Cycle in a Directed Graph</strong> <span>— Directed cycle detection · recursion stack</span></summary>

> **Pattern:** Directed cycle detection · recursion stack  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

During DFS, a back edge to a node currently on the recursion stack indicates a directed cycle. Fully processed nodes are safe to revisit.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for DFS state and recursion stack.
```

## C++ implementation

```cpp
class Solution {

private:

    // Helper function to perform DFS and detect cycles

    bool isCyclicUtil(int v, vector<int>& visited, vector<int> adj[]) {

        visited[v] = 1;  // Mark current node as visited

        for (int u : adj[v]) {

            if (visited[u] == 1)

                return true;  // Detected a back edge, cycle found

            if (visited[u] == 0 && isCyclicUtil(u, visited, adj))

                return true;

        }

        visited[v] = 2;  // Mark current node as processed

        return false;

    }

public:

    bool isCyclic(int V, vector<int> adj[]) {

        vector<int> visited(V, 0);  // 0: unvisited, 1: visited, 2: processed

        for (int i = 0; i < V; ++i) {

            if (visited[i] == 0 && isCyclicUtil(i, visited, adj))

                return true;

        }

        return false;

    }

};
```

## Pitfalls and edge cases

- The `visited` array is really a three-state array. Use names such as `unvisited`, `visiting`, and `done` to avoid ambiguity.

## Active-recall questions

- [ ] What is a back edge?
- [ ] Why are two states insufficient for this implementation?
- [ ] How does the outer loop cover disconnected components?

## Related notes

- [Course Schedule](#note-course-schedule)
- [Find Eventual Safe States](#note-find-eventual-safe-states)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-find-eventual-safe-states"></a>
<details>
<summary><strong>Find Eventual Safe States</strong> <span>— Directed graph · DFS coloring</span></summary>

> **Pattern:** Directed graph · DFS coloring  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There is a directed graph of n nodes with each node labeled from 0 to n - 1. The graph is represented by a 0-indexed 2D integer array graph where graph[i] is an integer array of nodes adjacent to node i, meaning there is an edge from node i to each node in graph[i].

A node is a terminal node if there are no outgoing edges. A node is a safe node if every possible path starting from that node leads to a terminal node (or another safe node).

Return an array containing all the safe nodes of the graph. The answer should be sorted in ascending order.

## Core idea

A node is safe if every outgoing path eventually reaches a terminal node. DFS coloring distinguishes unvisited, visiting (cycle path), and safe nodes.

## Complexity

```text
Time: O(V + E)
Auxiliary space: O(V) for state and recursion stack.
```

## C++ implementation

```cpp
#include <vector>
#include <functional>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<int> eventualSafeNodes(vector<vector<int>>& graph) {
        int n = graph.size();
        vector<int> result;
        vector<int> state(n, 0);  // 0 = unvisited, 1 = visiting, 2 = safe
        
        // Helper function to perform DFS
        function<bool(int)> dfs = [&](int node) {
            if (state[node] > 0) {
                return state[node] == 2;  // If it's already visited, return whether it's safe
            }
            
            state[node] = 1;  // Mark as visiting
            
            for (int neighbor : graph[node]) {
                if (!dfs(neighbor)) {
                    return false;  // If any neighbor leads to an unsafe node, mark as unsafe
                }
            }
            
            state[node] = 2;  // Mark as safe
            return true;
        };
        
        // Run DFS for each node
        for (int i = 0; i < n; ++i) {
            if (dfs(i)) {
                result.push_back(i);
            }
        }
        
        // The result is naturally ordered by increasing node index, so we can return it directly.
        return result;
    }
};
```

## Examples and test cases

![Screenshot 2025-05-19 201207](https://github.com/user-attachments/assets/0fc41d7c-c661-43c4-b2f4-436bd680b8e5)

## Pitfalls and edge cases

- The provided source omitted `<functional>` and `using namespace std`/`std::` qualifications despite using `function` and standard types; these are fixed in the stored snippet. Unsafe nodes remain in the visiting state, which is sufficient for this DFS logic but can be clearer with an explicit unsafe state.

## Active-recall questions

- [ ] How does a path into a cycle become unsafe?
- [ ] Why is a terminal node safe?
- [ ] What does state 2 represent?

## Related notes

- [Detect Cycle in a Directed Graph](#note-detect-cycle-in-a-directed-graph)
- [Topological Sort](#note-topological-sort)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-kahns-algorithm"></a>
<details>
<summary><strong>Kahn's Algorithm</strong> <span>— Topological sort · indegree queue</span></summary>

> **Pattern:** Topological sort · indegree queue  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Compute indegrees, enqueue all zero-indegree vertices, and repeatedly remove one vertex while decrementing its neighbors’ indegrees.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for indegrees, queue, and output.
```

## C++ implementation

```cpp
class Solution {
public:
    //Function to return list containing vertices in Topological order.
    vector<int> topoSort(int V, vector<int> adj[])
    {
        //array to store indegree of vertices.
        vector<int> indegree(V, 0);
        //calculating indegree of each vertex.
        for (int i = 0; i < V; i++) {
            for (auto it : adj[i]) {
                indegree[it]++;
            }
        }

        queue<int> q;
        //adding vertices with indegree 0 to queue.
        for (int i = 0; i < V; i++) {
            if (indegree[i] == 0) {
                q.push(i);
            }
        }
        vector<int> topo;
        while (!q.empty()) {
            int node = q.front();
            q.pop();
            topo.push_back(node);
            //removing edges of current node and decreasing indegree
            //of adjacent nodes.
            for (auto it : adj[node]) {
                indegree[it]--;
                if (indegree[it] == 0) q.push(it);
            }
        }

        return topo;
    }
};
```

## Pitfalls and edge cases

- The original variable-length array was a compiler extension; it is replaced with `vector<int>` for standard C++17 portability. A partial order signals a cycle.

## Active-recall questions

- [ ] Why can a zero-indegree vertex be emitted next?
- [ ] When does a cycle exist?
- [ ] Why is `vector<int>` more portable than `int indegree[V]`?

## Related notes

- [Topological Sort](#note-topological-sort)
- [Course Schedule II](#note-course-schedule-ii)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-minimum-height-trees"></a>
<details>
<summary><strong>Minimum Height Trees</strong> <span>— Tree centers · iterative leaf trimming</span></summary>

> **Pattern:** Tree centers · iterative leaf trimming  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

A tree is an undirected graph in which any two vertices are connected by exactly one path. In other words, any connected graph without simple cycles is a tree.

Given a tree of n nodes labelled from 0 to n - 1, and an array of n - 1 edges where edges[i] = [ai, bi] indicates that there is an undirected edge between the two nodes ai and bi in the tree, you can choose any node of the tree as the root. When you select a node x as the root, the result tree has height h. Among all possible rooted trees, those with minimum height (i.e. min(h))  are called minimum height trees (MHTs).

Return a list of all MHTs' root labels. You can return the answer in any order.

The height of a rooted tree is the number of edges on the longest downward path between the root and a leaf.

## Core idea

Repeatedly remove all current leaves from the tree. The final one or two remaining vertices are the centers and therefore the roots of minimum-height trees.

## Complexity

```text
Time Complexity: O(n)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <unordered_set>
using namespace std;

vector<int> findMinHeightTrees(int n, vector<vector<int>>& edges) {
    if (n == 1) return {0}; // Single node
    if (n == 2) return {0, 1}; // Two nodes, both are roots

    vector<unordered_set<int>> adj(n);
    for (auto& edge : edges) {
        int u = edge[0], v = edge[1];
        adj[u].insert(v);
        adj[v].insert(u);
    }

    // Start with all leaf nodes (degree == 1)
    vector<int> leaves;
    for (int i = 0; i < n; ++i)
        if (adj[i].size() == 1)
            leaves.push_back(i);

    int remaining = n;
    while (remaining > 2) {
        remaining -= leaves.size();
        vector<int> newLeaves;

        for (int leaf : leaves) {
            int neighbor = *adj[leaf].begin(); // Only one neighbor
            adj[neighbor].erase(leaf);         // Remove leaf
            if (adj[neighbor].size() == 1)     // Became a leaf?
                newLeaves.push_back(neighbor);
        }

        leaves = move(newLeaves);
    }

    return leaves;
}
```

## Examples and test cases

<img width="1073" height="1203" alt="Screenshot 2025-07-12 090750" src="https://github.com/user-attachments/assets/d33d0094-8777-4936-a6fb-3144fd09b4a3" />

## Pitfalls and edge cases

- This relies on the input being a tree. Handle n=1 and n=2 separately; do not apply leaf trimming to a general graph.

## Active-recall questions

- [ ] Why are tree centers minimum-height roots?
- [ ] Why can one or two centers remain?
- [ ] What breaks if the graph contains a cycle?

## Related notes

- [Kahn's Algorithm](#note-kahns-algorithm)
- [Topological Sort](#note-topological-sort)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-topological-sort"></a>
<details>
<summary><strong>Topological Sort</strong> <span>— DAG · dependency ordering · Kahn’s algorithm</span></summary>

> **Pattern:** DAG · dependency ordering · Kahn’s algorithm  
> **Section:** [Directed Graphs & Topological Ordering](#topic-02-directed-graphs-and-topological-sort)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given a Directed Acyclic Graph (DAG) of V (0 to V-1) vertices and E edges represented as a 2D list of edges[][], where each entry edges[i] = [u, v] denotes a directed edge u -> v. Return the topological sort for the given graph.

       Topological sorting for Directed Acyclic Graph (DAG) is a linear ordering of vertices such that for every directed        edge u -> v, vertex u comes before v in the ordering.

Note: As there are multiple Topological orders possible, you may return any of them. If your returned Topological sort is correct then the output will be true else false.

## Core idea

A topological order places every vertex before all of its outgoing neighbors. Kahn’s algorithm repeatedly emits zero-indegree vertices.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <unordered_map>

using namespace std;

vector<int> topologicalSort(int V, const vector<vector<int>>& edges) {
    vector<vector<int>> adj(V);
    vector<int> inDegree(V, 0);

    // Build the adjacency list and compute in-degrees
    for (const auto& edge : edges) {
        int u = edge[0], v = edge[1];
        adj[u].push_back(v);
        ++inDegree[v];
    }

    queue<int> q;
    vector<int> topo;

    // Start with nodes having in-degree 0
    for (int i = 0; i < V; ++i) {
        if (inDegree[i] == 0) {
            q.push(i);
        }
    }

    while (!q.empty()) {
        int node = q.front();
        q.pop();
        topo.push_back(node);

        for (int neighbor : adj[node]) {
            --inDegree[neighbor];
            if (inDegree[neighbor] == 0) {
                q.push(neighbor);
            }
        }
    }

    // If not all nodes are in topo, there's a cycle (should not happen for DAG)
    if (topo.size() != V) {
        return {}; // Invalid case for DAG, included for completeness
    }

    return topo;
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/71b3cbf5-6bc1-49cd-8b8f-7de9d7a93800" width="500" />



<img src="https://github.com/user-attachments/assets/5ef6ca61-1434-4eb0-894c-e604ec8ed7cb" width="500" />

## Pitfalls and edge cases

- A topological order exists only for a DAG. The note’s routine assumes valid DAG input; add a processed-count check when cycle detection is required.

## Active-recall questions

- [ ] What property must every directed edge satisfy?
- [ ] Why can a DAG always supply a zero-indegree vertex?
- [ ] How would you detect that no topological order exists?

## Related notes

- [Kahn's Algorithm](#note-kahns-algorithm)
- [Alien Dictionary](#note-alien-dictionary)
- [Course Schedule II](#note-course-schedule-ii)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="topic-03-shortest-paths"></a>
## Shortest-Path Algorithms

Choose an algorithm by edge weights, graph structure, and whether one source or all pairs are needed.

<a id="note-bellman-ford-algorithm"></a>
<details>
<summary><strong>Bellman–Ford Algorithm</strong> <span>— Single-source shortest path · negative weights</span></summary>

> **Pattern:** Single-source shortest path · negative weights  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an weighted graph with V vertices numbered from 0 to V-1 and E edges, represented by a 2d array edges[][], where edges[i] = [u, v, w] represents a direct edge from node u to v having w edge weight. You are also given a source vertex src.

Your task is to compute the shortest distances from the source to all other vertices. If a vertex is unreachable from the source, its distance should be marked as 108. Additionally, if the graph contains a negative weight cycle, return [-1] to indicate that shortest paths cannot be reliably computed.

## Core idea

Relax every edge up to V−1 times. A further improving relaxation from a reachable vertex proves a reachable negative-weight cycle.

## Complexity

```text
Time Complexity: O(V * E)
       Space Complexity: O(V)
```

## C++ implementation

```cpp
#include <vector>
#include <limits>

using namespace std;

vector<int> shortestPaths(int V, vector<vector<int>>& edges, int src) {
    const int INF = 100000000;  // Use 100 million as unreachable distance
    vector<int> dist(V, INF);
    dist[src] = 0;

    // Relax edges V-1 times
    for (int i = 1; i <= V - 1; ++i) {
        bool updated = false;
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];
            if (dist[u] != INF && dist[u] + w < dist[v]) {
                dist[v] = dist[u] + w;
                updated = true;
            }
        }
        // Early stop if no update in this iteration
        if (!updated) break;
    }

    // Check for negative weight cycles
    for (auto& edge : edges) {
        int u = edge[0], v = edge[1], w = edge[2];
        if (dist[u] != INF && dist[u] + w < dist[v]) {
            return {-1}; // Negative cycle detected
        }
    }

    return dist;
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/8c396787-29fe-4f9c-a2dd-3e924eb3d098" width="500" />

---

<img src="https://github.com/user-attachments/assets/2c2f21f6-90bb-464c-bc9b-bad6bc78dfe9" width="500" />

## Pitfalls and edge cases

- Only relax from finite-distance vertices. The source code uses a fixed `INF = 100000000`; ensure constraints cannot collide with that sentinel or overflow `int`.

## Active-recall questions

- [ ] Why are V−1 passes enough without negative cycles?
- [ ] Why is a final pass needed?
- [ ] Why must unreachable vertices be skipped?

## Related notes

- [Floyd–Warshall Algorithm](#note-floyd-warshall-algorithm)
- [Cheapest Flights Within K Stops](#note-cheapest-flights-within-k-stops)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-cheapest-flights-within-k-stops"></a>
<details>
<summary><strong>Cheapest Flights Within K Stops</strong> <span>— Bounded-edge shortest path · Bellman–Ford variant</span></summary>

> **Pattern:** Bounded-edge shortest path · Bellman–Ford variant  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are n cities connected by some number of flights. You are given an array flights where flights[i] = [fromi, toi, pricei] indicates that there is a flight from city fromi to city toi with cost pricei.

You are also given three integers src, dst, and k, return the cheapest price from src to dst with at most k stops. If there is no such route, return -1.

## Core idea

At most K stops means at most K+1 flights. Use a copy of the previous distance array per round so round r only uses paths with at most r edges.

## Complexity

```text
Time: O((K + 1) × (V + E)) because each round copies V distances and scans E flights.
Auxiliary space: O(V). Here K is the maximum number of intermediate stops, so at most K + 1 edges may be used.
```

## C++ implementation

```cpp
#include <algorithm>
#include <climits>
#include <vector>

using namespace std;

class Solution {
public:
    int findCheapestPrice(int n, vector<vector<int>>& flights,
                          int src, int dst, int k) {
        const long long INF = LLONG_MAX / 4;
        vector<long long> dist(n, INF);
        dist[src] = 0;

        // At most k stops means at most k + 1 flights (edges).
        for (int edgesUsed = 1; edgesUsed <= k + 1; ++edgesUsed) {
            vector<long long> nextDist = dist; // use only previous-round paths

            for (const auto& flight : flights) {
                const int from = flight[0];
                const int to = flight[1];
                const int price = flight[2];

                if (dist[from] == INF) continue;
                nextDist[to] = min(nextDist[to], dist[from] + price);
            }

            dist.swap(nextDist);
        }

        return dist[dst] == INF ? -1 : static_cast<int>(dist[dst]);
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 150347](https://github.com/user-attachments/assets/38424b75-6473-4910-a17c-42cb11191151)



![Screenshot 2025-05-20 150356](https://github.com/user-attachments/assets/584097fe-ce65-45ea-a740-ff5a4677d19a)

## Pitfalls and edge cases

- A city’s cheapest cost alone is not enough state when the number of edges is limited. The original priority-queue snippet and its O(E log V) claim were replaced with a bounded-relaxation implementation whose bound is explicit.

## Active-recall questions

- [ ] Why does K stops mean K+1 edges?
- [ ] Why must each round read from the previous distance array?
- [ ] Why can a more expensive path with fewer edges still matter?

## Related notes

- [Bellman–Ford Algorithm](#note-bellman-ford-algorithm)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-dijkstras-algorithm"></a>
<details>
<summary><strong>Dijkstra’s Algorithm</strong> <span>— Single-source shortest path · nonnegative weights</span></summary>

> **Pattern:** Single-source shortest path · nonnegative weights  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an undirected, weighted graph with V vertices numbered from 0 to V-1 and E edges, represented by 2d array edges[][], where edges[i]=[u, v, w] represents the edge between the nodes u and v having w edge weight.
You have to find the shortest distance of all the vertices from the source vertex src, and return an array of integers where the ith element denotes the shortest distance between ith node and source vertex src.

Note: The Graph is connected and doesn't contain any negative weight edge.

## Core idea

Use a min-priority queue of `(distance, vertex)`. Relax outgoing edges and skip stale queue entries whose distance no longer matches the best known distance.

## Complexity

```text
Time Complexity: O(E log V)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <limits>

using namespace std;

vector<int> shortestPath(int V, const vector<vector<int>>& edges, int src) {
    // Build adjacency list: node -> vector of {neighbor, weight}
    vector<vector<pair<int,int>>> adj(V);
    for (const auto& edge : edges) {
        int u = edge[0], v = edge[1], w = edge[2];
        adj[u].emplace_back(v, w);
        adj[v].emplace_back(u, w); // Undirected graph
    }

    // Distance vector initialized to max int (infinity)
    vector<int> dist(V, numeric_limits<int>::max());
    dist[src] = 0;

    // Min-heap priority queue: stores pairs {distance, node}
    priority_queue<pair<int,int>, vector<pair<int,int>>, greater<>> pq;
    pq.emplace(0, src);

    while (!pq.empty()) {
        auto [currDist, u] = pq.top(); pq.pop();

        // If this distance is not up-to-date, skip it
        if (currDist > dist[u]) continue;

        // Relax edges
        for (auto& [v, w] : adj[u]) {
            int newDist = currDist + w;
            if (newDist < dist[v]) {
                dist[v] = newDist;
                pq.emplace(newDist, v);
            }
        }
    }

    return dist;
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/82b0248b-c71a-4799-985a-d8b1f153eb82" width="500" />


<img src="https://github.com/user-attachments/assets/511eee5b-bcda-4358-98a7-0db107eb5282" width="500" />

## Pitfalls and edge cases

- Dijkstra requires nonnegative edge weights. The stored judge-style implementation uses `int`; use `long long` when constraints allow path sums to exceed the integer range.

## Active-recall questions

- [ ] Why does a negative edge invalidate Dijkstra’s guarantee?
- [ ] What is a stale priority-queue entry?
- [ ] What changes for an unreachable vertex?

## Related notes

- [Network Delay Time](#note-network-delay-time)
- [Bellman–Ford Algorithm](#note-bellman-ford-algorithm)
- [Path With Minimum Effort](#note-path-with-minimum-effort)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-find-the-city-with-the-fewest-reachable-neighbors"></a>
<details>
<summary><strong>Find the City With the Fewest Reachable Neighbors</strong> <span>— All-pairs shortest paths · Floyd–Warshall · threshold</span></summary>

> **Pattern:** All-pairs shortest paths · Floyd–Warshall · threshold  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are n cities numbered from 0 to n-1. Given the array edges where edges[i] = [fromi, toi, weighti] represents a bidirectional and weighted edge between cities fromi and toi, and given the integer distanceThreshold.

Return the city with the smallest number of cities that are reachable through some path and whose distance is at most distanceThreshold, If there are multiple such cities, return the city with the greatest number.

Notice that the distance of a path connecting cities i and j is equal to the sum of the edges' weights along that path.

## Core idea

Compute all-pairs shortest distances, count how many other cities are within the distance threshold, and apply the problem’s tie-breaking rule.

## Complexity

```text
Time Complexity: O(n⋅(V+E) log V)=O(n⋅(n+m) log n)
       Space Complexity: O(n + m)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <iostream>
#include <climits>

using namespace std;

class Solution {
public:
    int findTheCity(int n, vector<vector<int>>& edges, int distanceThreshold) {
        // Step 1: Create the adjacency list for the graph
        vector<vector<pair<int, int>>> adj(n);  // adj[i] = list of (neighbor, weight)
        
        for (const auto& edge : edges) {
            int u = edge[0], v = edge[1], w = edge[2];
            adj[u].emplace_back(v, w);
            adj[v].emplace_back(u, w);
        }

        // Step 2: Function to run Dijkstra's Algorithm
        auto dijkstra = [&](int start) {
            vector<int> dist(n, INT_MAX);
            dist[start] = 0;
            priority_queue<pair<int, int>, vector<pair<int, int>>, greater<pair<int, int>>> pq;
            pq.push({0, start});  // (distance, node)
            
            while (!pq.empty()) {
                int currDist = pq.top().first;
                int node = pq.top().second;
                pq.pop();
                
                if (currDist > dist[node]) continue;
                
                for (const auto& neighbor : adj[node]) {
                    int nextNode = neighbor.first;
                    int edgeWeight = neighbor.second;
                    
                    if (dist[node] + edgeWeight < dist[nextNode]) {
                        dist[nextNode] = dist[node] + edgeWeight;
                        pq.push({dist[nextNode], nextNode});
                    }
                }
            }

            // Count how many nodes are reachable within the distanceThreshold
            int reachableCities = 0;
            for (int d : dist) {
                if (d <= distanceThreshold) reachableCities++;
            }
            return reachableCities;
        };

        // Step 3: Track the city with the fewest reachable cities
        int cityWithMinReachable = -1;
        int minReachable = n; // Maximum possible number of reachable cities
        for (int i = 0; i < n; i++) {
            int reachable = dijkstra(i);
            if (reachable <= minReachable) {
                minReachable = reachable;
                cityWithMinReachable = i;
            }
        }

        return cityWithMinReachable;
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 153350](https://github.com/user-attachments/assets/7c9beea0-d274-42ee-a764-6d0a37c6c196)

## Pitfalls and edge cases

- Do not count the city itself. Preserve the specified tie-break (often the greatest city index); initialize diagonal distances to zero.

## Active-recall questions

- [ ] Why use all-pairs distances here?
- [ ] How is the threshold applied?
- [ ] What is the tie-breaking rule?

## Related notes

- [Floyd–Warshall Algorithm](#note-floyd-warshall-algorithm)
- [Network Delay Time](#note-network-delay-time)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-floyd-warshall-algorithm"></a>
<details>
<summary><strong>Floyd–Warshall Algorithm</strong> <span>— All-pairs shortest paths · dynamic programming</span></summary>

> **Pattern:** All-pairs shortest paths · dynamic programming  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an weighted directed graph, represented by an adjacency matrix, dist[][] of size n x n, where dist[i][j] represents the weight of the edge from node i to node j. If there is no direct edge, dist[i][j] is set to a large value (i.e., 10^8) to represent infinity.
The graph may contain negative edge weights, but it does not contain any negative weight cycles.

Your task is to find the shortest distance between every pair of nodes i and j in the graph.

Note: Modify the distances for every pair in place.

## Core idea

For each intermediate vertex k, allow paths to use vertices up to k as internal points: `dist[i][j] = min(dist[i][j], dist[i][k] + dist[k][j])`.

## Complexity

```text
Time Complexity: O(n³)
       Space Complexity: O(n²)
```

## C++ implementation

```cpp
#include <vector>
#include <algorithm>
#include <limits>

using namespace std;

// Floyd-Warshall in-place shortest path update for adjacency matrix
// dist[i][j] = weight from i to j, large value (~1e8) means no edge
void floydWarshall(vector<vector<int>>& dist) {
    int n = (int)dist.size();
    
    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            // Optimization: skip if dist[i][k] is infinity
            if (dist[i][k] == 1e8) continue;
            
            for (int j = 0; j < n; ++j) {
                if (dist[k][j] == 1e8) continue;
                
                // Relax edge if a shorter path found through k
                int newDist = dist[i][k] + dist[k][j];
                if (newDist < dist[i][j]) {
                    dist[i][j] = newDist;
                }
            }
        }
    }
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/67eda64a-5b60-48da-ab98-859a1c618f32" width="500" />


<img src="https://github.com/user-attachments/assets/824222c0-a190-4b92-a707-0ab56369d149" width="500" />

## Pitfalls and edge cases

- Keep k as the outer loop. Guard additions involving infinity to avoid overflow. Negative cycles can be detected by a negative diagonal after the algorithm.

## Active-recall questions

- [ ] What does the k-th phase permit?
- [ ] Why must k be the outer loop?
- [ ] How can a negative cycle be detected?

## Related notes

- [Bellman–Ford Algorithm](#note-bellman-ford-algorithm)
- [Find the City With the Fewest Reachable Neighbors](#note-find-the-city-with-the-fewest-reachable-neighbors)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-network-delay-time"></a>
<details>
<summary><strong>Network Delay Time</strong> <span>— Single-source shortest path · Dijkstra</span></summary>

> **Pattern:** Single-source shortest path · Dijkstra  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given a network of n nodes, labeled from 1 to n. You are also given times, a list of travel times as directed edges times[i] = (ui, vi, wi), where ui is the source node, vi is the target node, and wi is the time it takes for a signal to travel from source to target.

We will send a signal from a given node k. Return the minimum time it takes for all the n nodes to receive the signal. If it is impossible for all the n nodes to receive the signal, return -1.

## Core idea

Run Dijkstra from the source. The answer is the maximum shortest distance if all nodes are reached; otherwise return -1.

## Complexity

```text
Time Complexity: O((V + E) log V)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <queue>
#include <unordered_map>
#include <limits>

using namespace std;

int networkDelayTime(vector<vector<int>>& times, int n, int k) {
    // Build the graph as an adjacency list
    vector<vector<pair<int, int>>> graph(n + 1); // 1-based indexing
    for (const auto& edge : times) {
        int u = edge[0], v = edge[1], w = edge[2];
        graph[u].emplace_back(v, w);
    }

    // Min-heap priority queue: (time, node)
    priority_queue<pair<int, int>, vector<pair<int, int>>, greater<>> minHeap;
    minHeap.emplace(0, k);

    vector<int> dist(n + 1, numeric_limits<int>::max());
    dist[k] = 0;

    while (!minHeap.empty()) {
        auto [time, u] = minHeap.top();
        minHeap.pop();

        if (time > dist[u]) continue; // Skip if a better path is already found

        for (const auto& [v, w] : graph[u]) {
            if (dist[v] > time + w) {
                dist[v] = time + w;
                minHeap.emplace(dist[v], v);
            }
        }
    }

    int maxTime = 0;
    for (int i = 1; i <= n; ++i) {
        if (dist[i] == numeric_limits<int>::max()) return -1;
        maxTime = max(maxTime, dist[i]);
    }

    return maxTime;
}
```

## Examples and test cases

![Screenshot 2025-05-20 150811](https://github.com/user-attachments/assets/3dbef81c-3a8a-4e56-bc65-1df6732cdc41)

## Pitfalls and edge cases

- The problem labels nodes from 1 to N, unlike many graph templates that use 0-based indexing. Check whether every node was reached before taking the maximum.

## Active-recall questions

- [ ] Why is the maximum distance returned?
- [ ] When should the answer be -1?
- [ ] What indexing convention does the input use?

## Related notes

- [Dijkstra’s Algorithm](#note-dijkstras-algorithm)
- [Find the City With the Fewest Reachable Neighbors](#note-find-the-city-with-the-fewest-reachable-neighbors)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-path-with-minimum-effort"></a>
<details>
<summary><strong>Path With Minimum Effort</strong> <span>— Minimax path · Dijkstra-style relaxation</span></summary>

> **Pattern:** Minimax path · Dijkstra-style relaxation  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are a hiker preparing for an upcoming hike. You are given heights, a 2D array of size rows x columns, where heights[row][col] represents the height of cell (row, col). You are situated in the top-left cell, (0, 0), and you hope to travel to the bottom-right cell, (rows-1, columns-1) (i.e., 0-indexed). You can move up, down, left, or right, and you wish to find a route that requires the minimum effort.

A route's effort is the maximum absolute difference in heights between two consecutive cells of the route.

Return the minimum effort required to travel from the top-left cell to the bottom-right cell.

## Core idea

The cost of a path is its maximum absolute height difference along any edge. Dijkstra’s relaxation is `candidate = max(currentEffort, edgeEffort)`, and the goal is to minimize this bottleneck value.

## Complexity

```text
Time Complexity: O(M * N * log(M*N))
       Space Complexity: O(M * N)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <cmath>
#include <limits>

using namespace std;

class Solution {
public:
    int minimumEffortPath(vector<vector<int>>& heights) {
        int rows = heights.size();
        int cols = heights[0].size();

        // Directions: up, down, left, right
        vector<pair<int, int>> directions = {{0,1}, {1,0}, {0,-1}, {-1,0}};
        vector<vector<int>> effort(rows, vector<int>(cols, numeric_limits<int>::max()));
        priority_queue<tuple<int, int, int>, vector<tuple<int, int, int>>, greater<>> minHeap;

        effort[0][0] = 0;
        minHeap.emplace(0, 0, 0); // {effort, row, col}

        while (!minHeap.empty()) {
            auto [curEffort, row, col] = minHeap.top();
            minHeap.pop();

            if (row == rows - 1 && col == cols - 1)
                return curEffort;

            for (auto [dr, dc] : directions) {
                int nr = row + dr;
                int nc = col + dc;

                if (nr >= 0 && nr < rows && nc >= 0 && nc < cols) {
                    int nextEffort = max(curEffort, abs(heights[nr][nc] - heights[row][col]));
                    if (nextEffort < effort[nr][nc]) {
                        effort[nr][nc] = nextEffort;
                        minHeap.emplace(nextEffort, nr, nc);
                    }
                }
            }
        }

        return 0; // Should never reach here
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 150105](https://github.com/user-attachments/assets/16951774-75a3-4d4f-910e-c3527f98a826)


![Screenshot 2025-05-20 150115](https://github.com/user-attachments/assets/37c92052-28c6-40ee-8871-73409197544f)

## Pitfalls and edge cases

- This is not the sum of edge weights. Use the maximum operation when extending a path; guard empty input if the platform does not guarantee a non-empty grid.

## Active-recall questions

- [ ] What is the path cost definition?
- [ ] Why does relaxation use `max`?
- [ ] How is this different from ordinary shortest path?

## Related notes

- [Swim in Rising Water](#note-swim-in-rising-water)
- [Dijkstra’s Algorithm](#note-dijkstras-algorithm)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-shortest-path-undirected-adjacency-list"></a>
<details>
<summary><strong>Shortest Path in an Undirected Graph (Adjacency-List Input)</strong> <span>— BFS · unweighted shortest path</span></summary>

> **Pattern:** BFS · unweighted shortest path  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Run BFS from the source on the supplied adjacency list. The first assigned distance to each vertex is the minimum number of edges from the source.

## Complexity

```text
Time: O(V + E).
Auxiliary space: O(V) for distance state and queue, excluding the input adjacency list.
```

## C++ implementation

```cpp
class Solution {

public:

    vector<int> shortestPath(vector<vector<int>>& graph, int src) {

        int n = graph.size();

        vector<int> dist(n, -1);  // Initialize distances as -1 (unreachable)

        dist[src] = 0;  // Distance from source to itself is 0

        queue<int> q;

        q.push(src);

        while (!q.empty()) {

            int node = q.front();

            q.pop();

            for (int neighbor : graph[node]) {

                if (dist[neighbor] == -1) {  // Check if neighbor is unreachable

                    dist[neighbor] = dist[node] + 1;  // Update the distance to neighbor

                    q.push(neighbor);  // Add neighbor to the queue for further traversal

                }

            }

        }

        return dist;  // Return the array of shortest distances

    }

};
```

## Pitfalls and edge cases

- The method returns `-1` for unreachable vertices. This assumes all edges have equal unit cost; use Dijkstra for nonnegative weighted graphs.

## Active-recall questions

- [ ] Why is BFS optimal for unit-weight edges?
- [ ] How are unreachable vertices represented?
- [ ] When would Dijkstra be required?

## Related notes

- [Shortest Path in an Undirected Unweighted Graph (Edge-List Input)](#note-shortest-path-undirected-unweighted-edge-list)
- [BFS Traversal](#note-bfs-traversal)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-shortest-path-undirected-unweighted-edge-list"></a>
<details>
<summary><strong>Shortest Path in an Undirected Unweighted Graph (Edge-List Input)</strong> <span>— BFS · edge-list conversion · unweighted shortest path</span></summary>

> **Pattern:** BFS · edge-list conversion · unweighted shortest path  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Source note:** Original file: Shortest path in DAC.md  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

The source code constructs an undirected adjacency list from an edge list and runs BFS. It is not a shortest-path algorithm for a directed acyclic graph (DAG); the original “DAC” filename was misleading.

## Complexity

```text
Time: O(V + E) to build the adjacency list and run BFS.
Auxiliary space: O(V + E) including the adjacency list; BFS state is O(V).
```

## C++ implementation

```cpp
#include <vector>

#include <queue>

using namespace std;

class Solution {

public:

    vector<int> shortestPath(int N, vector<vector<int>>& edges, int src) {

        // Create an adjacency list to represent the undirected graph

        vector<vector<int>> adj(N);

        // Populate the adjacency list based on the given edges

        for (auto& edge : edges) {

            int u = edge[0];

            int v = edge[1];

            adj[u].push_back(v);

            adj[v].push_back(u);

        }

        // Initialize the distances vector with -1, except for the source node which is set to 0

        vector<int> dist(N, -1);

        dist[src] = 0;

        // Perform breadth-first search (BFS) starting from the source node

        queue<int> q;

        q.push(src);

        while (!q.empty()) {

            int node = q.front();

            q.pop();

            // Traverse all neighbors of the current node

            for (int neighbor : adj[node]) {

                // If the neighbor has not been visited before, update its distance and enqueue it

                if (dist[neighbor] == -1) {

                    dist[neighbor] = dist[node] + 1;

                    q.push(neighbor);

                }

            }

        }

        // Return the distances vector containing the shortest distances from the source node to all other nodes

        return dist;

    }

};
```

## Pitfalls and edge cases

- Use this implementation only for unweighted undirected edges. A weighted DAG needs topological ordering plus edge relaxation; do not use this BFS for that problem.

## Active-recall questions

- [ ] What graph does the code actually build?
- [ ] Why is BFS correct for unweighted edges?
- [ ] How would a weighted DAG shortest-path solution differ?

## Related notes

- [Shortest Path in an Undirected Graph (Adjacency-List Input)](#note-shortest-path-undirected-adjacency-list)
- [Topological Sort](#note-topological-sort)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-swim-in-rising-water"></a>
<details>
<summary><strong>Swim in Rising Water</strong> <span>— Minimax path · Dijkstra / threshold connectivity</span></summary>

> **Pattern:** Minimax path · Dijkstra / threshold connectivity  
> **Section:** [Shortest-Path Algorithms](#topic-03-shortest-paths)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an n x n integer matrix grid where each value grid[i][j] represents the elevation at that point (i, j).

The rain starts to fall. At time t, the depth of the water everywhere is t. You can swim from a square to another 4-directionally adjacent square if and only if the elevation of both squares individually are at most t. You can swim infinite distances in zero time. Of course, you must stay within the boundaries of the grid during your swim.

Return the least time until you can reach the bottom right square (n - 1, n - 1) if you start at the top left square (0, 0).

## Core idea

Find a path whose maximum visited elevation is as small as possible. A Dijkstra-like search tracks the minimum possible maximum elevation needed to reach each cell.

## Complexity

```text
Time Complexity: O(n² log n)
       Space Complexity: O(n²)
```

## C++ implementation

```cpp
#include <vector>
#include <queue>
#include <algorithm>

using namespace std;

class Solution {
public:
    int swimInWater(vector<vector<int>>& grid) {
        int n = grid.size();
        // Directions for 4 neighbors (up, down, left, right)
        const vector<pair<int,int>> directions {{-1,0}, {1,0}, {0,-1}, {0,1}};
        
        // Priority queue for BFS (min-heap)
        priority_queue<pair<int, pair<int, int>>, vector<pair<int, pair<int, int>>>, greater<>> pq;
        vector<vector<bool>> visited(n, vector<bool>(n, false));
        
        // Start with the top-left corner (0, 0) with elevation grid[0][0]
        pq.push({grid[0][0], {0, 0}});
        visited[0][0] = true;
        
        while (!pq.empty()) {
            // Get the cell with the smallest water level
            int time = pq.top().first;
            int x = pq.top().second.first;
            int y = pq.top().second.second;
            pq.pop();
            
            // If we reach the bottom-right corner, return the time
            if (x == n - 1 && y == n - 1) {
                return time;
            }
            
            // Explore the 4 possible neighbors
            for (const auto& d : directions) {
                int nx = x + d.first;
                int ny = y + d.second;
                
                // Check if the neighbor is within bounds and not visited
                if (nx >= 0 && nx < n && ny >= 0 && ny < n && !visited[nx][ny]) {
                    visited[nx][ny] = true;
                    // Push the neighbor with the maximum of current time and the neighbor's elevation
                    pq.push({max(time, grid[nx][ny]), {nx, ny}});
                }
            }
        }
        
        return -1; // This should never happen
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 155602](https://github.com/user-attachments/assets/d764dab2-f82c-4f73-84a8-9f779d45c746)

## Pitfalls and edge cases

- The path cost is the maximum elevation encountered, not the sum. Some solutions also use binary search on the time threshold plus flood fill.

## Active-recall questions

- [ ] What does the path cost represent?
- [ ] How does the heap priority update?
- [ ] What alternative binary-search formulation exists?

## Related notes

- [Path With Minimum Effort](#note-path-with-minimum-effort)
- [Dijkstra’s Algorithm](#note-dijkstras-algorithm)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="topic-04-dsu-and-mst"></a>
## Disjoint Set Union & Spanning Trees

Connectivity under edge additions, component merging, cycle detection, and minimum spanning trees.

<a id="note-accounts-merge"></a>
<details>
<summary><strong>Accounts Merge</strong> <span>— DSU · shared identifiers · component grouping</span></summary>

> **Pattern:** DSU · shared identifiers · component grouping  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given a list of accounts where each element accounts[i] is a list of strings, where the first element accounts[i][0] is a name, and the rest of the elements are emails representing emails of the account.

Now, we would like to merge these accounts. Two accounts definitely belong to the same person if there is some common email to both accounts. Note that even if two accounts have the same name, they may belong to different people as people could have the same name. A person can have any number of accounts initially, but all of their accounts definitely have the same name.

After merging the accounts, return the accounts in the following format: the first element of each account is the name, and the rest of the elements are emails in sorted order. The accounts themselves can be returned in any order.

## Core idea

Treat each account as a vertex and union accounts that share an email. After all unions, group emails by representative and sort each merged email list.

## Complexity

```text
Time Complexity: O(N * M α(N*M) + S log S)
       Space Complexity: O(N * M)
```

## C++ implementation

```cpp
#include <vector>
#include <string>
#include <unordered_map>
#include <unordered_set>
#include <algorithm>

using namespace std;

class UnionFind {
    vector<int> parent;
public:
    UnionFind(int n) : parent(n) {
        for(int i = 0; i < n; ++i) parent[i] = i;
    }
    int find(int x) {
        if(parent[x] != x)
            parent[x] = find(parent[x]); // path compression
        return parent[x];
    }
    void unite(int a, int b) {
        int pa = find(a);
        int pb = find(b);
        if(pa != pb)
            parent[pa] = pb;
    }
};

class Solution {
public:
    vector<vector<string>> accountsMerge(vector<vector<string>>& accounts) {
        unordered_map<string, int> emailToID;  // email -> unique ID
        unordered_map<string, string> emailToName;  // email -> name

        int id = 0;
        // Assign unique ID to every email
        for (const auto& account : accounts) {
            const string& name = account[0];
            for (int i = 1; i < (int)account.size(); ++i) {
                const string& email = account[i];
                if (!emailToID.count(email)) {
                    emailToID[email] = id++;
                    emailToName[email] = name;
                }
            }
        }

        UnionFind uf(id);

        // Union emails in the same account
        for (const auto& account : accounts) {
            int firstEmailID = emailToID[account[1]];
            for (int i = 2; i < (int)account.size(); ++i) {
                uf.unite(firstEmailID, emailToID[account[i]]);
            }
        }

        // Group emails by root parent ID
        unordered_map<int, vector<string>> groups;
        for (const auto& [email, idx] : emailToID) {
            int parent = uf.find(idx);
            groups[parent].push_back(email);
        }

        // Prepare output
        vector<vector<string>> mergedAccounts;
        for (auto& [parent, emails] : groups) {
            sort(emails.begin(), emails.end());
            vector<string> account;
            account.push_back(emailToName[emails[0]]); // name
            account.insert(account.end(), emails.begin(), emails.end());
            mergedAccounts.push_back(move(account));
        }

        return mergedAccounts;
    }
};
```

## Examples and test cases

```
Input: accounts = [["John","johnsmith@mail.com","john_newyork@mail.com"],["John","johnsmith@mail.com","john00@mail.com"],["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
Output: [["John","john00@mail.com","john_newyork@mail.com","johnsmith@mail.com"],["Mary","mary@mail.com"],["John","johnnybravo@mail.com"]]
Explanation:
The first and second John's are the same person as they have the common email "johnsmith@mail.com".
The third John and Mary are different people as none of their email addresses are used by other accounts.
We could return these lists in any order, for example the answer [['Mary', 'mary@mail.com'], ['John', 'johnnybravo@mail.com'], 
['John', 'john00@mail.com', 'john_newyork@mail.com', 'johnsmith@mail.com']] would still be accepted.
```

```
Input: accounts = [["Gabe","Gabe0@m.co","Gabe3@m.co","Gabe1@m.co"],["Kevin","Kevin3@m.co","Kevin5@m.co","Kevin0@m.co"],["Ethan","Ethan5@m.co","Ethan4@m.co","Ethan0@m.co"],["Hanzo","Hanzo3@m.co","Hanzo1@m.co","Hanzo0@m.co"],["Fern","Fern5@m.co","Fern1@m.co","Fern0@m.co"]]
Output: [["Ethan","Ethan0@m.co","Ethan4@m.co","Ethan5@m.co"],["Gabe","Gabe0@m.co","Gabe1@m.co","Gabe3@m.co"],["Hanzo","Hanzo0@m.co","Hanzo1@m.co","Hanzo3@m.co"],["Kevin","Kevin0@m.co","Kevin3@m.co","Kevin5@m.co"],["Fern","Fern0@m.co","Fern1@m.co","Fern5@m.co"]]
```

## Pitfalls and edge cases

- Names are attached to the resulting component, but the merge key is the email identity. Deduplicate repeated emails and sort output as required.

## Active-recall questions

- [ ] What is the union key?
- [ ] Why does one shared email merge two accounts?
- [ ] Why sort emails after grouping?

## Related notes

- [Redundant Connection](#note-redundant-connection)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-kruskals-minimum-spanning-tree"></a>
<details>
<summary><strong>Kruskal’s Minimum Spanning Tree</strong> <span>— MST · edge sorting · DSU</span></summary>

> **Pattern:** MST · edge sorting · DSU  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Sort edges by weight and add an edge only when its endpoints are in different DSU components. Stop after V−1 accepted edges for a connected graph.

## Complexity

```text
Time: O(E log E) for sorting edges, plus near-linear DSU operations.
Auxiliary space: O(V) for DSU, excluding the input edge list.
```

## C++ implementation

```cpp
/*
    Time Complexity: O(m * log(m) + n)
    Space Complexity: O(n + m)

    Where 'n' and 'm' denotes the number of nodes and edges in the graph, respectively.
*/

struct DSU
{
    vector<int> e;
    DSU(int n)
    {
        e = vector<int>(n, -1);
    }

    int parent(int x)
    {
        return e[x] < 0 ? x : e[x] = parent(e[x]);
    }

    int size(int x)
    {
        return -e[parent(x)];
    }

    bool union_sets(int x, int y)
    {  // union by size
        x = parent(x);
        y = parent(y);
        if (x == y) 
            return false;
        if (e[x] > e[y])
            swap(x, y);
        e[x] += e[y];
        e[y] = x;
        return true;
    }
};

// Custom comparator to sort the edges.
bool compare(vector <int> const &a, vector <int> const &b)
{
    return a[2] < b[2];
}

int kruskalMST(int n, vector<vector<int>> &edges)
{
    DSU d(n + 1);

    // To store the weight of MST.
    int cost = 0;

    // Sort the edges in ascending order by its weight.
    sort(edges.begin(), edges.end(), compare);

    // Start traversign through the edges.
    for (auto& edge: edges)
    {
        // Check if both vertices of current edge belong to different sets(subtrees).
        if (d.parent(edge[0]) != d.parent(edge[1]))
        {
            // Add the weight of the current edge.
            cost += edge[2];

            // Merge the two sets(subtrees).
            d.union_sets(edge[0], edge[1]);
        }
    }
    return cost;
}
```

## Pitfalls and edge cases

- A minimum spanning tree is defined for a connected undirected weighted graph. If disconnected, Kruskal produces a minimum spanning forest. Use path compression and union by rank/size.

## Active-recall questions

- [ ] Why sort edges by weight?
- [ ] How does DSU prevent cycles?
- [ ] How many edges does a tree with V vertices contain?

## Related notes

- [Redundant Connection](#note-redundant-connection)
- [Number of Operations to Make Network Connected](#note-number-of-operations-to-make-network-connected)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-making-a-large-island"></a>
<details>
<summary><strong>Making a Large Island</strong> <span>— Grid connectivity · DSU · component-size aggregation</span></summary>

> **Pattern:** Grid connectivity · DSU · component-size aggregation  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

You are given an n x n binary matrix grid. You are allowed to change at most one 0 to be 1.

Return the size of the largest island in grid after applying this operation.

An island is a 4-directionally connected group of 1s.

## Core idea

Union adjacent land cells and store component sizes. For each water cell, sum the sizes of the distinct neighboring components plus one for flipping that cell.

## Complexity

```text
Time Complexity: O(n^2)
       Space Complexity: O(n^2)
```

## C++ implementation

```cpp
#include <vector>
#include <unordered_map>
#include <algorithm>

using namespace std;

class Solution {
public:
    int largestIsland(vector<vector<int>>& grid) {
        int n = grid.size();
        vector<vector<int>> island(n, vector<int>(n, 0));
        unordered_map<int, int> islandSize;
        int islandId = 1;

        // Directions for 4-directional movement
        vector<pair<int, int>> directions = {{-1, 0}, {1, 0}, {0, -1}, {0, 1}};

        // Helper function for DFS
        function<int(int, int, int)> dfs = [&](int x, int y, int id) {
            island[x][y] = id;
            int size = 1;
            for (auto& dir : directions) {
                int nx = x + dir.first, ny = y + dir.second;
                if (nx >= 0 && nx < n && ny >= 0 && ny < n && grid[nx][ny] == 1 && island[nx][ny] == 0) {
                    size += dfs(nx, ny, id);
                }
            }
            return size;
        };

        // Step 1: Assign island ids and calculate island sizes
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 1 && island[i][j] == 0) {
                    int size = dfs(i, j, islandId);
                    islandSize[islandId] = size;
                    islandId++;
                }
            }
        }

        // Step 2: Find the largest island without flipping
        int maxIsland = 0;
        for (auto& [id, size] : islandSize) {
            maxIsland = max(maxIsland, size);
        }

        // Step 3: Consider flipping a 0 to 1
        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                if (grid[i][j] == 0) {
                    unordered_set<int> adjacentIslands;
                    int newSize = 1; // Start with the flipped cell itself

                    // Check the four neighbors
                    for (auto& dir : directions) {
                        int nx = i + dir.first, ny = j + dir.second;
                        if (nx >= 0 && nx < n && ny >= 0 && ny < n && island[nx][ny] > 0) {
                            adjacentIslands.insert(island[nx][ny]);
                        }
                    }

                    // Add the sizes of the adjacent islands
                    for (int adjId : adjacentIslands) {
                        newSize += islandSize[adjId];
                    }

                    maxIsland = max(maxIsland, newSize);
                }
            }
        }

        return maxIsland;
    }
};
```

## Examples and test cases

```
Input: grid = [[1,0],[0,1]]
Output: 3
Explanation: Change one 0 to 1 and connect two 1s, then we get an island with area = 3.
```

```
Input: grid = [[1,1],[1,0]]
Output: 4
Explanation: Change the 0 to 1 and make the island bigger, only one island with area = 4.
```


```
Input: grid = [[1,1],[1,1]]
Output: 4
Explanation: Can't change any 0 to 1, only one island with area = 4.
```

## Pitfalls and edge cases

- Use a set of neighboring DSU roots so one component is not counted multiple times. If there is no water, the entire grid is already the answer.

## Active-recall questions

- [ ] Why must neighboring roots be deduplicated?
- [ ] What does DSU component size store?
- [ ] What if every cell is already land?

## Related notes

- [Number of Islands](#note-number-of-islands)
- [Number of Islands II](#note-number-of-islands-ii)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-minimum-swaps-to-sort"></a>
<details>
<summary><strong>Minimum Swaps to Sort</strong> <span>— Permutation cycles · graph decomposition</span></summary>

> **Pattern:** Permutation cycles · graph decomposition  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an array arr[] of distinct elements. Find the minimum number of swaps required to sort the array in strictly increasing order.

## Core idea

Map each element to its target sorted index. The position mapping forms a permutation; a cycle of length L requires L−1 swaps.

## Complexity

```text
Time Complexity: O(N log N)
       Space Complexity: O(N)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <algorithm>
#include <numeric>  // for iota
#include <unordered_map>

int minSwapsToSort(const std::vector<int>& arr) {
    int n = (int)arr.size();
    if (n <= 1) return 0;

    // Pair each element with its index
    std::vector<std::pair<int, int>> sortedArr(n);
    for (int i = 0; i < n; ++i)
        sortedArr[i] = {arr[i], i};

    // Sort by element value
    std::sort(sortedArr.begin(), sortedArr.end(), 
              [](auto& a, auto& b) { return a.first < b.first; });

    // Visited array to track cycles
    std::vector<bool> visited(n, false);
    int swaps = 0;

    for (int i = 0; i < n; ++i) {
        // Already visited or already in correct place
        if (visited[i] || sortedArr[i].second == i)
            continue;

        // Detect cycle size
        int cycleSize = 0;
        int j = i;
        while (!visited[j]) {
            visited[j] = true;
            j = sortedArr[j].second;  // Move to next index in cycle
            ++cycleSize;
        }

        // Add (cycleSize - 1) swaps for this cycle
        if (cycleSize > 1)
            swaps += (cycleSize - 1);
    }

    return swaps;
}
```

## Examples and test cases

```
Input: arr[] = [2, 8, 5, 4]
Output: 1
Explanation: Swap 8 with 4 to get the sorted array.
```

```
Input: arr[] = [10, 19, 6, 3, 5]
Output: 2
Explanation: Swap 10 with 3 and 19 with 5 to get the sorted array.
```

```
Input: arr[] = [1, 3, 4, 5, 6]
Output: 0
Explanation: Input array is already sorted.
```

## Pitfalls and edge cases

- The source problem assumes distinct values. Duplicate values require careful target-index assignment and can change the optimization.

## Active-recall questions

- [ ] Why does a cycle of length L need L−1 swaps?
- [ ] How is the permutation constructed?
- [ ] Why do duplicates complicate the method?

## Related notes

- [Redundant Connection](#note-redundant-connection)
- [Kruskal’s Minimum Spanning Tree](#note-kruskals-minimum-spanning-tree)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-most-stones-removed-with-same-row-or-column"></a>
<details>
<summary><strong>Most Stones Removed with Same Row or Column</strong> <span>— DSU · bipartite row/column components</span></summary>

> **Pattern:** DSU · bipartite row/column components  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

On a 2D plane, we place n stones at some integer coordinate points. Each coordinate point may have at most one stone.

A stone can be removed if it shares either the same row or the same column as another stone that has not been removed.

Given an array stones of length n where stones[i] = [xi, yi] represents the location of the ith stone, return the largest possible number of stones that can be removed.

## Core idea

Connect stones that share a row or column. Within each connected component, all but one stone can be removed, so the answer is stones minus component count.

## Complexity

```text
Time Complexity: O(n)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <unordered_map>

using namespace std;

// Disjoint Set Union (Union-Find) class
class DSU {
public:
    DSU(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        for (int i = 0; i < n; ++i) {
            parent[i] = i;
        }
    }
    
    // Find the root of the set containing x
    int find(int x) {
        if (parent[x] != x) {
            parent[x] = find(parent[x]);  // Path compression
        }
        return parent[x];
    }
    
    // Union the sets containing x and y
    void unionSets(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] > rank[rootY]) {
                parent[rootY] = rootX;
            } else if (rank[rootX] < rank[rootY]) {
                parent[rootX] = rootY;
            } else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
    
private:
    vector<int> parent;
    vector<int> rank;
};

int removeStones(vector<vector<int>>& stones) {
    int n = stones.size();
    
    // DSU initialization: we will map (x, y) to a unique index.
    DSU dsu(n);
    unordered_map<int, int> rowMap, colMap;
    
    // Map each stone to the DSU index
    for (int i = 0; i < n; ++i) {
        int x = stones[i][0];
        int y = stones[i][1];
        
        if (rowMap.count(x)) {
            dsu.unionSets(i, rowMap[x]);  // Union with the stone in the same row
        }
        if (colMap.count(y)) {
            dsu.unionSets(i, colMap[y]);  // Union with the stone in the same column
        }
        
        rowMap[x] = i;  // Store the index of the last stone in row x
        colMap[y] = i;  // Store the index of the last stone in column y
    }
    
    // Count the number of connected components
    int components = 0;
    for (int i = 0; i < n; ++i) {
        if (dsu.find(i) == i) {
            components++;
        }
    }
    
    // The number of stones that can be removed is total stones - number of components
    return n - components;
}
```

## Examples and test cases

```
Input: stones = [[0,0],[0,1],[1,0],[1,2],[2,1],[2,2]]
Output: 5
Explanation: One way to remove 5 stones is as follows:
1. Remove stone [2,2] because it shares the same row as [2,1].
2. Remove stone [2,1] because it shares the same column as [0,1].
3. Remove stone [1,2] because it shares the same row as [1,0].
4. Remove stone [1,0] because it shares the same column as [0,0].
5. Remove stone [0,1] because it shares the same row as [0,0].
Stone [0,0] cannot be removed since it does not share a row/column with another stone still on the plane.
```

```
Input: stones = [[0,0],[0,2],[1,1],[2,0],[2,2]]
Output: 3
Explanation: One way to make 3 moves is as follows:
1. Remove stone [2,2] because it shares the same row as [2,0].
2. Remove stone [2,0] because it shares the same column as [0,0].
3. Remove stone [0,2] because it shares the same row as [0,0].
Stones [0,0] and [1,1] cannot be removed since they do not share a row/column with another stone still on the plane.
```

```
Input: stones = [[0,0]]
Output: 0
Explanation: [0,0] is the only stone on the plane, so you cannot remove it.
```

## Pitfalls and edge cases

- Rows and columns are different vertex namespaces; offset column IDs or use separate maps to prevent collisions. The DSU can be built on row/column nodes or stone indices.

## Active-recall questions

- [ ] Why is one stone per component unavoidable?
- [ ] How do you keep row IDs distinct from column IDs?
- [ ] What does the component count represent?

## Related notes

- [Accounts Merge](#note-accounts-merge)
- [Number of Operations to Make Network Connected](#note-number-of-operations-to-make-network-connected)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-number-of-islands-ii"></a>
<details>
<summary><strong>Number of Islands II</strong> <span>— Dynamic connectivity · DSU · online additions</span></summary>

> **Pattern:** Dynamic connectivity · DSU · online additions  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

When a land cell is added, create a DSU set and union it with each adjacent existing land cell. Decrease the island count for every successful union.

## Complexity

```text
Time: O(m × n + K × α(mn)) when DSU storage is initialized for all cells and K additions are processed.
Auxiliary space: O(m × n) for DSU.
```

## C++ implementation

```cpp
/*
    Time complexity: O(n * m + q)
    Space complexity: O(n * m + q)

    Where 'n' and 'm' are the dimensions of the grid, and 'q' is the number of queries.
*/

struct DSU
{
    vector<int> e;
    DSU(int N)
    {
        e = vector<int>(N, -1);
    }

    int get(int x)
    {
        return e[x] < 0 ? x : e[x] = get(e[x]);
    }

    bool same_set(int a, int b)
    {
        return get(a) == get(b);
    }

    int size(int x)
    {
        return -e[get(x)];
    }

    bool merge(int x, int y)
    {
        x = get(x);
        y = get(y);
        if (x == y)
            return false;
        if (e[x] > e[y])
            swap(x, y);
        e[x] += e[y];
        e[y] = x;
        return true;
    }
};

vector<int> numberOfIslandII(int n, int m, vector<vector<int>>& queries, int q)
{
    DSU d(n * m);

    int dx[] = {-1, 0, 1, 0};
    int dy[] = {0, -1, 0, 1};

    vector<vector<int>> grid(n, vector<int>(m, 0));
    vector<int> ans;
    int count = 0;

    for(vector<int>& query : queries)
    {
        int x = query[0], y = query[1];

        // A repeated add operation does not create a new island.
        if (grid[x][y] == 1) {
            ans.push_back(count);
            continue;
        }

        grid[x][y] = 1;
        count++;

        for(int i = 0; i < 4; i++)
        {
            int a = x + dx[i];
            int b = y + dy[i];

            if(a >= 0 && a < n && b >= 0 && b < m && grid[a][b] == 1)
            {
                if(!d.same_set(x * m + y, a * m + b))
                {
                    count--;
                    d.merge(x * m + y, a * m + b);
                }
            }
        }

        ans.push_back(count);
    }

    return ans;
}
```

## Pitfalls and edge cases

- Ignore duplicate additions; they must not create a new component. Flatten 2D coordinates consistently and check boundaries before union.

## Active-recall questions

- [ ] When does the island count increase?
- [ ] When does it decrease?
- [ ] How should duplicate land additions be handled?

## Related notes

- [Number of Islands](#note-number-of-islands)
- [Making a Large Island](#note-making-a-large-island)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-number-of-operations-to-make-network-connected"></a>
<details>
<summary><strong>Number of Operations to Make Network Connected</strong> <span>— DSU · components · spare edges</span></summary>

> **Pattern:** DSU · components · spare edges  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are n computers numbered from 0 to n - 1 connected by ethernet cables connections forming a network where connections[i] = [ai, bi] represents a connection between computers ai and bi. Any computer can reach any other computer directly or indirectly through the network.

You are given an initial computer network connections. You can extract certain cables between two directly connected computers, and place them between any pair of disconnected computers to make them directly connected.

Return the minimum number of times you need to do this in order to make all the computers connected. If it is not possible, return -1.

## Core idea

A connected network on N nodes needs at least N−1 edges. If enough edges exist, the minimum rewiring operations equal the number of connected components minus one.

## Complexity

```text
Time Complexity: O(m + n)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <vector>
#include <iostream>
#include <numeric>  // For iota
using namespace std;

class UnionFind {
public:
    vector<int> parent, rank;
    
    UnionFind(int n) {
        parent.resize(n);
        rank.resize(n, 0);
        iota(parent.begin(), parent.end(), 0);  // Initialize parent[i] = i
    }

    int find(int x) {
        if (parent[x] != x)
            parent[x] = find(parent[x]);  // Path compression
        return parent[x];
    }

    void unite(int x, int y) {
        int rootX = find(x);
        int rootY = find(y);
        
        if (rootX != rootY) {
            // Union by rank
            if (rank[rootX] > rank[rootY])
                parent[rootY] = rootX;
            else if (rank[rootX] < rank[rootY])
                parent[rootX] = rootY;
            else {
                parent[rootY] = rootX;
                rank[rootX]++;
            }
        }
    }
};

int makeConnected(int n, vector<vector<int>>& connections) {
    // If there are not enough connections to connect all computers
    if (connections.size() < n - 1)
        return -1;

    UnionFind uf(n);
    
    // Union all the connected computers
    for (auto& connection : connections) {
        uf.unite(connection[0], connection[1]);
    }

    // Count how many unique components there are
    int components = 0;
    for (int i = 0; i < n; ++i) {
        if (uf.find(i) == i) {
            components++;
        }
    }

    // We need at least (components - 1) operations to connect all components
    return components - 1;
}
```

## Examples and test cases

![Screenshot 2025-05-20 153703](https://github.com/user-attachments/assets/78520518-5518-434d-82b1-76c1e94d29a7)

## Pitfalls and edge cases

- If total edges are fewer than N−1, return -1 immediately. An edge that joins vertices already connected is redundant and can be repurposed.

## Active-recall questions

- [ ] Why is N−1 a lower bound?
- [ ] How many operations connect C components?
- [ ] What does a redundant edge mean?

## Related notes

- [Redundant Connection](#note-redundant-connection)
- [Kruskal’s Minimum Spanning Tree](#note-kruskals-minimum-spanning-tree)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-redundant-connection"></a>
<details>
<summary><strong>Redundant Connection</strong> <span>— DSU · undirected cycle detection</span></summary>

> **Pattern:** DSU · undirected cycle detection  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

In this problem, a tree is an undirected graph that is connected and has no cycles.

You are given a graph that started as a tree with n nodes labeled from 1 to n, with one additional edge added. The added edge has two different vertices chosen from 1 to n, and was not an edge that already existed. The graph is represented as an array edges of length n where edges[i] = [ai, bi] indicates that there is an edge between nodes ai and bi in the graph.

Return an edge that can be removed so that the resulting graph is a tree of n nodes. If there are multiple answers, return the answer that occurs last in the input.

## Core idea

Process edges in input order. If an edge connects vertices already in the same DSU set, it is the redundant edge that closes a cycle.

## Complexity

```text
Time Complexity: O(n)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <vector>
#include <numeric> // for iota

class Solution {
public:
    std::vector<int> findRedundantConnection(const std::vector<std::vector<int>>& edges) {
        int n = edges.size();
        std::vector<int> parent(n + 1);
        std::iota(parent.begin(), parent.end(), 0); // parent[i] = i

        auto find = [&](int x) {
            while (x != parent[x]) {
                parent[x] = parent[parent[x]]; // Path compression
                x = parent[x];
            }
            return x;
        };

        auto unite = [&](int u, int v) {
            int pu = find(u);
            int pv = find(v);
            if (pu == pv) return false; // Already connected, forms a cycle
            parent[pu] = pv;
            return true;
        };

        std::vector<int> redundant;
        for (const auto& edge : edges) {
            if (!unite(edge[0], edge[1])) {
                redundant = edge; // Track the latest cycle-forming edge
            }
        }

        return redundant;
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/e491ce36-4986-4ade-9104-f772f5c4ae0f" width="500" />


<img src="https://github.com/user-attachments/assets/ddb441e5-73f1-4fe5-8011-189668d8c5b3" width="500" />

## Pitfalls and edge cases

- The node labels in the common problem are 1-based. `find` must return the representative, and `union` should use rank or size for efficiency.

## Active-recall questions

- [ ] What does a failed union tell you?
- [ ] Why does DSU detect a cycle here?
- [ ] How do path compression and union by rank help?

## Related notes

- [Redundant Connection II](#note-redundant-connection-ii)
- [Kruskal’s Minimum Spanning Tree](#note-kruskals-minimum-spanning-tree)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-redundant-connection-ii"></a>
<details>
<summary><strong>Redundant Connection II</strong> <span>— Directed tree validation · DSU · two-parent case</span></summary>

> **Pattern:** Directed tree validation · DSU · two-parent case  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

In this problem, a rooted tree is a directed graph such that, there is exactly one node (the root) for which all other nodes are descendants of this node, plus every node has exactly one parent, except for the root node which has no parents.

The given input is a directed graph that started as a rooted tree with n nodes (with distinct values from 1 to n), with one additional directed edge added. The added edge has two different vertices chosen from 1 to n, and was not an edge that already existed.

The resulting graph is given as a 2D-array of edges. Each element of edges is a pair [ui, vi] that represents a directed edge connecting nodes ui and vi, where ui is a parent of child vi.

Return an edge that can be removed so that the resulting graph is a rooted tree of n nodes. If there are multiple answers, return the answer that occurs last in the given 2D-array.

## Core idea

In a rooted directed tree with one extra edge, first detect whether a node has two parents. Then use DSU to detect a cycle, selecting the correct candidate edge to remove.

## Complexity

```text
Time Complexity: O(n)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <vector>
#include <numeric>
using namespace std;

class Solution {
public:
    vector<int> findRedundantDirectedConnection(vector<vector<int>>& edges) {
        int n = edges.size();
        vector<int> parent(n + 1);
        iota(parent.begin(), parent.end(), 0); // Union-Find init

        vector<int> cand1, cand2; // candidate edges for duplicate parent
        vector<int> actual_parent(n + 1, 0); // to detect duplicate parent

        // Step 1: Detect a node with two parents
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1];
            if (actual_parent[v] == 0) {
                actual_parent[v] = u;
            } else {
                // Found a node with two parents
                cand1 = {actual_parent[v], v}; // first edge to that node
                cand2 = {u, v}; // second (conflicting) edge
                edge[1] = 0; // Temporarily invalidate second edge
            }
        }

        // Step 2: Union-Find to detect cycles
        iota(parent.begin(), parent.end(), 0); // Reset for union-find
        for (auto& edge : edges) {
            int u = edge[0], v = edge[1];
            if (v == 0) continue; // skip invalid edge

            int pu = find(parent, u);
            if (pu == v) {
                // Cycle detected
                return cand1.empty() ? edge : cand1;
            }
            parent[v] = pu;
        }

        // No cycle found
        return cand2;
    }

private:
    int find(vector<int>& parent, int u) {
        if (parent[u] != u) {
            parent[u] = find(parent, parent[u]); // path compression
        }
        return parent[u];
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/96844efc-4035-4b9f-81fa-3a29960b3fa2" width="500" />



<img src="https://github.com/user-attachments/assets/ee5a9634-70e0-463d-8581-f6e062201db2" width="500" />

## Pitfalls and edge cases

- This is not the undirected redundant-edge problem. The two-parent and cycle cases require separate handling and careful input-order rules.

## Active-recall questions

- [ ] What are the two structural failure cases?
- [ ] How does the two-parent check change DSU handling?
- [ ] Why is the answer tied to input order?

## Related notes

- [Redundant Connection](#note-redundant-connection)
- [Detect Cycle in a Directed Graph](#note-detect-cycle-in-a-directed-graph)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-regions-cut-by-slashes"></a>
<details>
<summary><strong>Regions Cut by Slashes</strong> <span>— DSU · cell subdivision · planar regions</span></summary>

> **Pattern:** DSU · cell subdivision · planar regions  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

An n x n grid is composed of 1 x 1 squares where each 1 x 1 square consists of a '/', '\', or blank space ' '. These characters divide the square into contiguous regions.

Given the grid grid represented as a string array, return the number of regions.

Note that backslash characters are escaped, so a '\' is represented as '\\'.

## Core idea

Split each grid cell into four triangular parts. Union the parts that are connected inside a cell and union neighboring cell parts across shared borders; the remaining DSU components are regions.

## Complexity

```text
Time Complexity: O(N² * α(N²))
       Space Complexity: O(N²)
```

## C++ implementation

```cpp
#include <vector>
#include <string>
using namespace std;

class Solution {
public:
    int regionsBySlashes(const vector<string>& grid) {
        int n = grid.size();
        int size = n * n * 4;  // 4 parts per cell
        vector<int> parent(size);

        // Initialize Union-Find structure
        for (int i = 0; i < size; ++i) {
            parent[i] = i;
        }

        // Helper to find root of a component
        auto find = [&](int x) {
            while (x != parent[x]) {
                parent[x] = parent[parent[x]]; // path compression
                x = parent[x];
            }
            return x;
        };

        // Helper to union two components
        auto unite = [&](int x, int y) {
            int px = find(x);
            int py = find(y);
            if (px != py) parent[px] = py;
        };

        for (int i = 0; i < n; ++i) {
            for (int j = 0; j < n; ++j) {
                int base = (i * n + j) * 4;
                char c = grid[i][j];

                // Internal connections
                if (c == ' ') {
                    // All parts connected
                    unite(base + 0, base + 1);
                    unite(base + 1, base + 2);
                    unite(base + 2, base + 3);
                } else if (c == '/') {
                    unite(base + 0, base + 3);
                    unite(base + 1, base + 2);
                } else if (c == '\\') {
                    unite(base + 0, base + 1);
                    unite(base + 2, base + 3);
                }

                // External connections with neighbors
                // Connect bottom of current to top of cell below
                if (i + 1 < n) {
                    int bottom = base + 2;
                    int top = ((i + 1) * n + j) * 4 + 0;
                    unite(bottom, top);
                }
                // Connect right of current to left of right cell
                if (j + 1 < n) {
                    int right = base + 1;
                    int left = (i * n + (j + 1)) * 4 + 3;
                    unite(right, left);
                }
            }
        }

        // Count number of distinct roots
        int regions = 0;
        for (int i = 0; i < size; ++i) {
            if (find(i) == i) ++regions;
        }
        return regions;
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/21e74e5c-5996-4065-a1cd-a83f9f6b096d" width="500" />


<img src="https://github.com/user-attachments/assets/d6e53e28-49c4-4e05-8430-41c01466b8b1" width="500" />

## Pitfalls and edge cases

- Be consistent about triangle numbering and cell offsets. Blank cells connect all four parts; slash and backslash connect different pairs.

## Active-recall questions

- [ ] Why subdivide each cell into four parts?
- [ ] Which triangle pairs connect for `/` and `\`?
- [ ] Why does the DSU component count equal the region count?

## Related notes

- [Redundant Connection](#note-redundant-connection)
- [Number of Islands](#note-number-of-islands)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-remove-max-number-of-edges-to-keep-graph-fully-traversable"></a>
<details>
<summary><strong>Remove Max Number of Edges to Keep Graph Fully Traversable</strong> <span>— DSU · shared and user-specific edges</span></summary>

> **Pattern:** DSU · shared and user-specific edges  
> **Section:** [Disjoint Set Union & Spanning Trees](#topic-04-dsu-and-mst)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Alice and Bob have an undirected graph of n nodes and three types of edges:

- Type 1: Can be traversed by Alice only.
- Type 2: Can be traversed by Bob only.
- Type 3: Can be traversed by both Alice and Bob.

Given an array edges where edges[i] = [typei, ui, vi] represents a bidirectional edge of type typei between nodes ui and vi, find the maximum number of edges you can remove so that after removing the edges, the graph can still be fully traversed by both Alice and Bob. The graph is fully traversed by Alice and Bob if starting from any node, they can reach all other nodes.

Return the maximum number of edges you can remove, or return -1 if Alice and Bob cannot fully traverse the graph.

## Core idea

Process shared edges first, then Alice-only and Bob-only edges using separate DSUs. An edge is removable when it does not join new components for the relevant users.

## Complexity

```text
Time Complexity: O(E α(N))
       Space Complexity: O(N)
```

## C++ implementation

```cpp
#include <vector>
#include <numeric> // for iota
using namespace std;

class DSU {
    vector<int> parent, rank;
public:
    DSU(int n) : parent(n), rank(n, 0) {
        iota(parent.begin(), parent.end(), 0);
    }
    
    int find(int x) {
        while (x != parent[x]) {
            parent[x] = parent[parent[x]]; // path compression
            x = parent[x];
        }
        return x;
    }
    
    bool unite(int x, int y) {
        int px = find(x), py = find(y);
        if (px == py) return false;
        if (rank[px] < rank[py]) {
            parent[px] = py;
        } else if (rank[py] < rank[px]) {
            parent[py] = px;
        } else {
            parent[py] = px;
            rank[px]++;
        }
        return true;
    }
    
    // Count unique parents (connected components)
    int countComponents() {
        int count = 0;
        for (int i = 0; i < (int)parent.size(); ++i) {
            if (parent[i] == i) count++;
        }
        return count;
    }
};

class Solution {
public:
    int maxNumEdgesToRemove(int n, vector<vector<int>>& edges) {
        DSU dsuAlice(n), dsuBob(n);
        int usedEdges = 0;
        
        // Process type 3 edges first (shared)
        for (auto& e : edges) {
            if (e[0] == 3) {
                bool unitedAlice = dsuAlice.unite(e[1]-1, e[2]-1);
                bool unitedBob = dsuBob.unite(e[1]-1, e[2]-1);
                if (unitedAlice || unitedBob) {
                    usedEdges++;
                }
            }
        }
        
        // Process type 1 edges for Alice
        for (auto& e : edges) {
            if (e[0] == 1) {
                if (dsuAlice.unite(e[1]-1, e[2]-1)) {
                    usedEdges++;
                }
            }
        }
        
        // Process type 2 edges for Bob
        for (auto& e : edges) {
            if (e[0] == 2) {
                if (dsuBob.unite(e[1]-1, e[2]-1)) {
                    usedEdges++;
                }
            }
        }
        
        // Check if both graphs are fully traversable (only 1 connected component)
        if (dsuAlice.countComponents() != 1 || dsuBob.countComponents() != 1) {
            return -1;  // impossible
        }
        
        return (int)edges.size() - usedEdges;  // max removable edges
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/fcb2315d-5a77-4cba-b0ae-b0c4c015d5ee" width="500" />

<img src="https://github.com/user-attachments/assets/17a1b07e-5abe-4bd3-873d-b54aa5b94057" width="500" />


<img src="https://github.com/user-attachments/assets/3c7468ef-b2cd-44f2-8c9c-c5ad9c23bec7" width="500" />

## Pitfalls and edge cases

- Shared edges must be processed first to maximize reuse. Both DSUs must end with one connected component; otherwise return -1.

## Active-recall questions

- [ ] Why process type-3 edges first?
- [ ] When is an edge redundant for both users?
- [ ] What final connectivity check is required?

## Related notes

- [Number of Operations to Make Network Connected](#note-number-of-operations-to-make-network-connected)
- [Redundant Connection](#note-redundant-connection)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="topic-05-connectivity-and-low-link"></a>
## Connectivity & Low-Link Algorithms

Strong connectivity, mother vertices, articulation points, and bridges.

<a id="note-articulation-points"></a>
<details>
<summary><strong>Articulation Points</strong> <span>— Low-link DFS · vertex connectivity</span></summary>

> **Pattern:** Low-link DFS · vertex connectivity  
> **Section:** [Connectivity & Low-Link Algorithms](#topic-05-connectivity-and-low-link)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an undirected connected graph with V vertices and adjacency list adj. You are required to find all the vertices removing which (and edges through it) disconnects the graph into 2 or more components and return it in sorted manner.
Note: Indexing is zero-based i.e nodes numbering from (0 to V-1). There might be loops present in the graph.

## Core idea

Use discovery times and low-link values. A non-root vertex is an articulation point when a DFS child cannot reach an ancestor (`low[child] >= disc[u]`); the DFS root needs at least two DFS children.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <set>
#include <algorithm>

using namespace std;

class Solution {
public:
    void dfs(int u, int parent, vector<vector<int>>& adj, vector<int>& disc, vector<int>& low,
             vector<bool>& visited, set<int>& articulationPoints, int& time) {
        visited[u] = true;
        disc[u] = low[u] = time++;
        int children = 0;

        for (int v : adj[u]) {
            if (v == parent) continue; // Ignore the edge to parent

            if (!visited[v]) {
                children++;
                dfs(v, u, adj, disc, low, visited, articulationPoints, time);
                low[u] = min(low[u], low[v]);

                // Articulation point case for non-root
                if (parent != -1 && low[v] >= disc[u]) {
                    articulationPoints.insert(u);
                }
            } else {
                // Back edge
                low[u] = min(low[u], disc[v]);
            }
        }

        // Special case for root
        if (parent == -1 && children > 1) {
            articulationPoints.insert(u);
        }
    }

    vector<int> articulationPoints(int V, vector<vector<int>>& adj) {
        vector<bool> visited(V, false);
        vector<int> disc(V, -1), low(V, -1);
        set<int> articulationPoints; // Avoid duplicates
        int time = 0;

    // Run DFS from every node to cover disconnected graph components
    for (int i = 0; i < V; i++) {
        if (!visited[i]) {
            dfs(i, -1, adj, disc, low, visited, articulationPoints, time);
        }
    }

    vector<int> result(articulationPoints.begin(), articulationPoints.end());
    sort(result.begin(), result.end());

    // If no articulation points found, return {-1}
    if (result.empty()) {
        return {-1};
    }
    return result;
  }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/8e79eb69-f3a4-4bc9-a239-fe09c83354bd" width="500" />

## Pitfalls and edge cases

- The root rule is different from the non-root rule. Handle disconnected graphs and avoid confusing the parent tree edge with a back edge.

## Active-recall questions

- [ ] Define `disc[u]` and `low[u]`.
- [ ] What is the root-specific condition?
- [ ] Why does `low[child] >= disc[u]` make u critical?

## Related notes


## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-critical-connections-in-a-network-bridges"></a>
<details>
<summary><strong>Critical Connections in a Network (Bridges)</strong> <span>— Low-link DFS · bridge detection</span></summary>

> **Pattern:** Low-link DFS · bridge detection  
> **Section:** [Connectivity & Low-Link Algorithms](#topic-05-connectivity-and-low-link)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are n servers numbered from 0 to n - 1 connected by undirected server-to-server connections forming a network where connections[i] = [ai, bi] represents a connection between servers ai and bi. Any server can reach other servers directly or indirectly through the network.

A critical connection is a connection that, if removed, will make some servers unable to reach some other server.

Return all critical connections in the network in any order.

## Core idea

An undirected edge `(u,v)` is a bridge when `low[v] > disc[u]` for the DFS tree edge from u to v. Low-link values summarize back-edge reachability.

## Complexity

```text
Time Complexity: O(N + E)
       Space Complexity: O(N + E)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <algorithm>

using namespace std;

class Solution {
public:
    vector<vector<int>> criticalConnections(int n, vector<vector<int>>& connections) {
        // Create adjacency list
        vector<vector<int>> graph(n);
        for (const auto& conn : connections) {
            graph[conn[0]].push_back(conn[1]);
            graph[conn[1]].push_back(conn[0]);
        }

        // Initialize variables for DFS
        vector<int> disc(n, -1);  // discovery times of visited vertices
        vector<int> low(n, -1);   // earliest visited vertex reachable
        vector<vector<int>> result;  // To store the critical connections
        int time = 0;  // Global time counter

        // Helper DFS function
        function<void(int, int)> dfs = [&](int u, int parent) {
            disc[u] = low[u] = time++;
            for (int v : graph[u]) {
                if (disc[v] == -1) {  // If v is not visited
                    dfs(v, u);
                    low[u] = min(low[u], low[v]);  // Update low[u] after recursion
                    // If the lowest vertex reachable from v is higher than u's discovery time
                    if (low[v] > disc[u]) {
                        result.push_back({u, v});
                    }
                } else if (v != parent) {  // Back edge (v is already visited and not the parent)
                    low[u] = min(low[u], disc[v]);
                }
            }
        };

        // Call DFS for each unvisited node
        for (int i = 0; i < n; ++i) {
            if (disc[i] == -1) {
                dfs(i, -1);
            }
        }

        return result;
    }
};
```

## Examples and test cases

![Screenshot 2025-05-20 155739](https://github.com/user-attachments/assets/ee27a738-6629-4d49-90f3-d42474870c8d)

## Pitfalls and edge cases

- Use strict `>` for bridges; articulation points use `>=`. For multigraphs, track parent edge IDs rather than only the parent vertex.

## Active-recall questions

- [ ] What is the bridge condition?
- [ ] How does it differ from articulation points?
- [ ] Why does equality mean the edge is not a bridge?

## Related notes

- [Articulation Points](#note-articulation-points)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-mother-vertex"></a>
<details>
<summary><strong>Mother Vertex</strong> <span>— Directed reachability · candidate verification</span></summary>

> **Pattern:** Directed reachability · candidate verification  
> **Section:** [Connectivity & Low-Link Algorithms](#topic-05-connectivity-and-low-link)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given a Directed Graph, find a Mother Vertex in the Graph (if present). 
A Mother Vertex is a vertex through which we can reach all the other vertices of the Graph.

## Core idea

The last vertex whose DFS finishes in a full DFS forest is a candidate mother vertex. Run one more DFS from it to verify that every vertex is reachable.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <functional>

using namespace std;

// Function to perform DFS and mark visited nodes
void dfs(int node, const vector<vector<int>>& adj, vector<bool>& visited) {
    visited[node] = true;
    for (int neighbor : adj[node]) {
        if (!visited[neighbor]) {
            dfs(neighbor, adj, visited);
        }
    }
}

// Main function to find a Mother Vertex
int findMotherVertex(int V, const vector<vector<int>>& adj) {
    vector<bool> visited(V, false);
    int candidate = -1;

    // Step 1: Find candidate for Mother Vertex
    for (int i = 0; i < V; ++i) {
        if (!visited[i]) {
            dfs(i, adj, visited);
            candidate = i; // Potential Mother Vertex
        }
    }

    // Step 2: Verify candidate
    fill(visited.begin(), visited.end(), false);
    dfs(candidate, adj, visited);

    for (bool v : visited) {
        if (!v) return -1; // Not all nodes reachable
    }

    return candidate;
}
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/75bbbc87-f732-4b1a-8863-2fee010aeac1" width="500" />



<img src="https://github.com/user-attachments/assets/e4003ceb-f2cc-43a6-bd49-1c2139540397" width="500" />

## Pitfalls and edge cases

- The candidate pass alone is not proof. Verify reachability from the candidate and handle the empty-graph case if allowed.

## Active-recall questions

- [ ] Why does the last DFS start produce a candidate?
- [ ] Why is a second DFS mandatory?
- [ ] What does it mean for a vertex to reach all others?

## Related notes

- [DFS Traversal](#note-dfs-traversal)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-number-of-provinces"></a>
<details>
<summary><strong>Number of Provinces</strong> <span>— Connected components · adjacency matrix DFS</span></summary>

> **Pattern:** Connected components · adjacency matrix DFS  
> **Section:** [Connectivity & Low-Link Algorithms](#topic-05-connectivity-and-low-link)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

There are n cities. Some of them are connected, while some are not. If city a is connected directly with city b, and city b is connected directly with city c, then city a is connected indirectly with city c.

A province is a group of directly or indirectly connected cities and no other cities outside of the group.

You are given an n x n matrix isConnected where isConnected[i][j] = 1 if the ith city and the jth city are directly connected, and isConnected[i][j] = 0 otherwise.

Return the total number of provinces.

## Core idea

Each unvisited city starts a new province. DFS over the adjacency matrix marks all cities connected directly or indirectly to it.

## Complexity

```text
Time Complexity: O(n^2)
       Space Complexity: O(n)
```

## C++ implementation

```cpp
#include <vector>
#include <iostream>

using namespace std;

// Helper function to perform DFS traversal
void dfs(int city, const vector<vector<int>>& isConnected, vector<bool>& visited) {
    // Mark the current city as visited
    visited[city] = true;
    
    // Visit all directly connected cities
    for (int i = 0; i < isConnected.size(); i++) {
        if (isConnected[city][i] == 1 && !visited[i]) {
            dfs(i, isConnected, visited);
        }
    }
}

int findProvinces(const vector<vector<int>>& isConnected) {
    int n = isConnected.size();
    vector<bool> visited(n, false);
    int provinceCount = 0;

    // Iterate over all cities
    for (int i = 0; i < n; i++) {
        // If the city is not visited, it's the start of a new province
        if (!visited[i]) {
            dfs(i, isConnected, visited); // Explore all connected cities
            provinceCount++; // Increment the province count
        }
    }

    return provinceCount;
}
```

## Examples and test cases

![Screenshot 2025-05-19 191746](https://github.com/user-attachments/assets/533d6e68-80de-4e41-89dc-bf7f85f88d02)

## Pitfalls and edge cases

- The input is an adjacency matrix, not an adjacency list. The graph is undirected in the standard formulation, so connectivity is symmetric.

## Active-recall questions

- [ ] What is one province in graph terms?
- [ ] How does an adjacency matrix change neighbor iteration?
- [ ] Why does each new DFS root increment the answer?

## Related notes

- [Number of Islands](#note-number-of-islands)
- [Number of Operations to Make Network Connected](#note-number-of-operations-to-make-network-connected)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-strongly-connected-components-kosaraju"></a>
<details>
<summary><strong>Strongly Connected Components (Kosaraju)</strong> <span>— Directed connectivity · two-pass DFS</span></summary>

> **Pattern:** Directed connectivity · two-pass DFS  
> **Section:** [Connectivity & Low-Link Algorithms](#topic-05-connectivity-and-low-link)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Problem

Given an adjacency list, adj of Directed Graph, Find the number of strongly connected components in the graph.

## Core idea

Run DFS to record finishing order, transpose every edge, then DFS the transpose in reverse finishing order. Each second-pass DFS tree is one strongly connected component.

## Complexity

```text
Time Complexity: O(V + E)
       Space Complexity: O(V + E)
```

## C++ implementation

```cpp
#include <iostream>
#include <vector>
#include <stack>
#include <algorithm>

using namespace std;

// Kosaraju's Algorithm to find number of Strongly Connected Components
class Solution {
public:
    int kosaraju(int V, const vector<vector<int>>& adj) {
        vector<bool> visited(V, false);
        stack<int> finishStack;

        // Step 1: First DFS to store finishing times
        for (int i = 0; i < V; ++i) {
            if (!visited[i])
                dfs1(i, adj, visited, finishStack);
        }

        // Step 2: Transpose the graph
        vector<vector<int>> revAdj(V);
        for (int u = 0; u < V; ++u) {
            for (int v : adj[u]) {
                revAdj[v].push_back(u); // reverse the edge
            }
        }

        // Step 3: DFS on reversed graph in order of finishing time
        fill(visited.begin(), visited.end(), false);
        int sccCount = 0;
        while (!finishStack.empty()) {
            int node = finishStack.top();
            finishStack.pop();

            if (!visited[node]) {
                dfs2(node, revAdj, visited);
                ++sccCount;
            }
        }

        return sccCount;
    }

private:
    void dfs1(int node, const vector<vector<int>>& adj, vector<bool>& visited, stack<int>& finishStack) {
        visited[node] = true;
        for (int neighbor : adj[node]) {
            if (!visited[neighbor])
                dfs1(neighbor, adj, visited, finishStack);
        }
        finishStack.push(node); // record finishing order
    }

    void dfs2(int node, const vector<vector<int>>& revAdj, vector<bool>& visited) {
        visited[node] = true;
        for (int neighbor : revAdj[node]) {
            if (!visited[neighbor])
                dfs2(neighbor, revAdj, visited);
        }
    }
};
```

## Examples and test cases

<img src="https://github.com/user-attachments/assets/6ee6f9f8-5d36-4f86-a6bb-ca1ab4f04625" width="500" />



<img src="https://github.com/user-attachments/assets/5b17f1a3-db80-49a7-a6c4-ba01344824c6" width="500" />



```
Input: adj[][] = [[1], []]
Output: 2
```

## Pitfalls and edge cases

- The transpose is essential. Do not use the original graph in the second pass; the order must be decreasing finish time.

## Active-recall questions

- [ ] Why record finishing order?
- [ ] What does reversing all edges achieve?
- [ ] Why does each second-pass DFS find one SCC?

## Related notes

- [Mother Vertex](#note-mother-vertex)
- [Articulation Points](#note-articulation-points)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="topic-06-backtracking-and-tree-related"></a>
## Backtracking & Tree-Related Notes

Constraint search on graphs and the small set of BST reference notes.

<a id="note-bst-fundamentals-placeholder"></a>
<details>
<summary><strong>BST Notes (Placeholder)</strong> <span>— Binary search tree · incomplete note</span></summary>

> **Pattern:** Binary search tree · incomplete note  
> **Section:** [Backtracking & Tree-Related Notes](#topic-06-backtracking-and-tree-related)  
> **Status:** Incomplete placeholder — no solution was present in the uploaded repository.

## Concept

This file was an empty placeholder in the source repository. It is retained as an explicit reminder to add BST fundamentals rather than presenting an empty code block as a finished solution.

## Implementation

No implementation or explanation was present in the original note. Use the problem template when adding this material.

## Complexity

For a complete note, record time and auxiliary-space complexity beside the implementation. Include the assumptions that make the bound valid.

## Pitfalls and edge cases

- No implementation was present in the uploaded repository. Add node definition, insert/search/delete, traversal, and complexity only after choosing the conventions used by the rest of the notes.

## Active-recall questions

- [ ] What ordering invariant defines a BST?
- [ ] What are search and insertion costs in balanced vs skewed trees?
- [ ] What is the in-order traversal property?

## Related notes


## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-m-coloring-a-graph"></a>
<details>
<summary><strong>M-Coloring a Graph</strong> <span>— Backtracking · constraint satisfaction</span></summary>

> **Pattern:** Backtracking · constraint satisfaction  
> **Section:** [Backtracking & Tree-Related Notes](#topic-06-backtracking-and-tree-related)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Assign one of M colors to each vertex so adjacent vertices never share a color. Try a color, check constraints against already colored neighbors, and backtrack on conflict.

## Complexity

```text
Worst-case time: O(M^V × V) for this adjacency-matrix implementation, since each color check scans a row.
Auxiliary space: O(V) for the color array and recursion depth.
```

## C++ implementation

```cpp
/*
        Time Complexity - O(M ^ V)
        Space Complexity - O(V)

        where V is the number of vertices in the graph
        and M is the maximum number of colors allowed
*/

bool isCorrect(vector<vector<int>> &mat, int cur, vector<int> &color, int col)
{
	// Check if there any adjacent node with same color.
	for (int i = 0; i < mat.size(); ++i)
	{
		if (mat[cur][i] && color[i] == col)
		{
			return false;
		}
	}

	return true;
}

bool graphCol(vector<vector<int>> &mat, int m, int cur, vector<int> &color)
{
	if (cur == mat.size())
	{
		return true;
	}

	// Try to color from 1 to 'm'.
	for (int j = 1; j <= m; ++j)
	{
		if (isCorrect(mat, cur, color, j))
		{
			// Color current vertex with 'j' and try to color
			// rest of the graph.
			color[cur] = j;
			if (graphCol(mat, m, cur + 1, color))
			{
				return true;
			}

			// Return the color from the vertex.
			color[cur] = 0;
		}
	}

	return false;
}

string graphColoring(vector<vector<int>> &mat, int m)
{
	int v = mat.size();

	// An array to maintain the color of any mode.
	vector<int> color(v, 0);

	// If graph can be colored using atmost 'm' color,
	// return true, else return false.
	if (graphCol(mat, m, 0, color))
	{
		return "YES";
	}
	else
	{
		return "NO";
	}
}
```

## Pitfalls and edge cases

- The problem is exponential in the worst case. Check only adjacent vertices, and ensure every vertex receives a color before returning success.

## Active-recall questions

- [ ] What constraint must each edge satisfy?
- [ ] What causes backtracking?
- [ ] Why is this not a greedy coloring guarantee?

## Related notes

- [Detect Cycle in an Undirected Graph (DFS)](#note-detect-cycle-in-an-undirected-graph-dfs)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>

<a id="note-search-in-a-binary-search-tree"></a>
<details>
<summary><strong>Search in a Binary Search Tree</strong> <span>— BST · ordered search</span></summary>

> **Pattern:** BST · ordered search  
> **Section:** [Backtracking & Tree-Related Notes](#topic-06-backtracking-and-tree-related)  
> **Status:** Existing solution preserved, with only the corrections documented in the repository audit.

## Concept

Compare the target with the current node. Move left when the target is smaller and right when it is larger; stop when found or when the pointer becomes null.

## Complexity

```text
Time: O(h), where h is the tree height (O(N) worst case, O(log N) when balanced).
Auxiliary space: O(1) for the iterative search.
```

## C++ implementation

```cpp
bool search(Node* root, int x) {

    while (root != nullptr) {

        if (root->data == x)

            return true;

        else if (root->data < x)

            root = root->right;

        else

            root = root->left;

    }

    return false;

}
```

## Pitfalls and edge cases

- The loop relies on the BST ordering invariant. Worst-case time is O(h), which can be O(N) for a skewed tree; it is O(log N) only when balanced.

## Active-recall questions

- [ ] What does the BST invariant guarantee?
- [ ] Why can one branch be discarded at each step?
- [ ] What is the worst-case height?

## Related notes

- [BST Notes (Placeholder)](#note-bst-fundamentals-placeholder)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay

</details>
