# Mother Vertex

> **Pattern:** Directed reachability · candidate verification  
> **Section:** [Connectivity & Low-Link Algorithms](../05-connectivity-and-low-link/README.md)  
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

- [DFS Traversal](../00-foundations/dfs-traversal.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
