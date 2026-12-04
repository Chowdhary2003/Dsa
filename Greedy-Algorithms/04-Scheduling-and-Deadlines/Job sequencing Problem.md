# Job Sequencing with Deadlines

> **Pattern:** Greedy by profit + Disjoint Set Union for latest free slot

## Problem / source context

Given an 2D array Jobs of size Nx3, where Jobs[i][0] represents JobID , Jobs[i][1] represents Deadline , Jobs[i][2] represents Profit associated with that job. Each Job takes 1 unit of time to complete and only one job can be scheduled at a time.

The profit associated with a job is earned only if it is completed by its deadline. Find the number of jobs and maximum profit.

## Core idea

Sort jobs by descending profit. For each job, use a disjoint-set structure to find the latest still-free slot no later than its deadline; schedule it there if a slot exists.

## Greedy choice and correctness

For a fixed job set considered in descending profit order, placing a selected job in its latest available slot preserves earlier slots for jobs with tighter deadlines. The DSU only accelerates the search for that latest slot; it does not change the greedy choice.

## Complexity

Time O(n log n + n α(n)) after capping the schedule horizon at n; space O(n).

## Pitfalls and assumptions

Each job takes one unit of time and profits are assumed positive, as in the usual formulation. At most n jobs can be scheduled, so deadlines larger than n can be capped. The source implementation scanned backward over slots and could take O(nD) time and O(D) memory for maximum deadline D.

## C++17 implementation

```cpp
#include <algorithm>
#include <numeric>
#include <vector>

class Solution {
public:
    // Jobs[i] = {jobId, deadline, profit}; each job takes one time unit.
    // Assumes the standard formulation with positive job profits.
    std::vector<int> JobScheduling(std::vector<std::vector<int>>& Jobs) {
        struct Job {
            int id;
            int deadline;
            int profit;
        };

        std::vector<Job> jobs;
        jobs.reserve(Jobs.size());

        int maxDeadline = 0;
        for (const auto& row : Jobs) {
            if (row.size() < 3) return {0, 0};
            jobs.push_back({row[0], row[1], row[2]});
            maxDeadline = std::max(maxDeadline, row[1]);
        }

        if (jobs.empty() || maxDeadline <= 0) return {0, 0};

        std::sort(jobs.begin(), jobs.end(),
                  [](const Job& a, const Job& b) {
                      if (a.profit != b.profit) return a.profit > b.profit;
                      return a.deadline < b.deadline;
                  });

        // No more than N unit-time jobs can be scheduled.
        const int limit = std::min(maxDeadline, static_cast<int>(jobs.size()));
        std::vector<int> parent(limit + 1);
        std::iota(parent.begin(), parent.end(), 0);

        // Returns the latest free slot <= x, or 0 if none exists.
        auto findSlot = [&parent](int x) {
            int root = x;
            while (parent[root] != root) root = parent[root];

            while (parent[x] != x) {
                const int next = parent[x];
                parent[x] = root;
                x = next;
            }
            return root;
        };

        int countJobs = 0;
        int totalProfit = 0;

        for (const Job& job : jobs) {
            if (job.profit <= 0 || job.deadline <= 0) continue;

            const int slot = findSlot(std::min(job.deadline, limit));
            if (slot == 0) continue;

            ++countJobs;
            totalProfit += job.profit;
            parent[slot] = findSlot(slot - 1); // Mark this slot as occupied.
        }

        return {countJobs, totalProfit};
    }
};
```

## Original examples

```
Input : Jobs = [ [1, 4, 20] , [2, 1, 10] , [3, 1, 40] , [4, 1, 30] ]
Output : 2 60
Explanation : Job with JobID 3 can be performed at time t=1 giving a profit of 40.
Job with JobID 1 can be performed at time t=2 giving a profit of 20.
No more jobs can be scheduled, So total Profit = 40 + 20 => 60.
Total number of jobs completed are two, JobID 1, JobID 3.
So answer is 2 60.
```

```
Input : Jobs = [ [1, 2, 100] , [2, 1, 19] , [3, 2, 27] , [4, 1, 25] , [5, 1, 15] ]
Output : 2 127
Explanation : Job with JobID 1 can be performed at time time t=1 giving a profit of 100.
Job with JobID 3 can be performed at time t=2 giving a profit of 27.
No more jobs can be scheduled, So total Profit = 100 + 27 => 127.
Total number of jobs completed are two, JobID 1, JobID 3.
So answer is 2 127.
```

## Edge cases to rehearse

No jobs; deadlines <= 0; every job has deadline 1; deadlines much larger than n; equal profits; no available slot.

## Active recall

- Why schedule at the latest free slot? What does DSU parent[x] represent after a slot is occupied?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
