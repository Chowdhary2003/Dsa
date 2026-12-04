# Kahn's Algorithm

> **Pattern:** Topological sort · indegree queue  
> **Section:** [Directed Graphs & Topological Ordering](../02-directed-graphs-and-topological-sort/README.md)  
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

- [Topological Sort](../02-directed-graphs-and-topological-sort/topological-sort.md)
- [Course Schedule II](../02-directed-graphs-and-topological-sort/course-schedule-ii.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
