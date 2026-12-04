# Detect Cycle in a Directed Graph

> **Pattern:** Directed cycle detection · recursion stack  
> **Section:** [Directed Graphs & Topological Ordering](../02-directed-graphs-and-topological-sort/README.md)  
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

- [Course Schedule](../02-directed-graphs-and-topological-sort/course-schedule.md)
- [Find Eventual Safe States](../02-directed-graphs-and-topological-sort/find-eventual-safe-states.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
