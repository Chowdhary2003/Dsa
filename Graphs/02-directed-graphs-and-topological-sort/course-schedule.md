# Course Schedule

> **Pattern:** Directed cycle detection · DFS states  
> **Section:** [Directed Graphs & Topological Ordering](../02-directed-graphs-and-topological-sort/README.md)  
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

- [Detect Cycle in a Directed Graph](../02-directed-graphs-and-topological-sort/detect-cycle-in-a-directed-graph.md)
- [Course Schedule II](../02-directed-graphs-and-topological-sort/course-schedule-ii.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
