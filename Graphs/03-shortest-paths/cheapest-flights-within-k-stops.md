# Cheapest Flights Within K Stops

> **Pattern:** Bounded-edge shortest path · Bellman–Ford variant  
> **Section:** [Shortest-Path Algorithms](../03-shortest-paths/README.md)  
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

- [Bellman–Ford Algorithm](../03-shortest-paths/bellman-ford-algorithm.md)

## Revision status

- [ ] Explain the approach without looking at the code
- [ ] Rebuild the implementation from memory
- [ ] Recheck complexity and edge cases
- [ ] Revisit after a delay
