// Problem: Maximum Profit in Job Scheduling
// Extracted from the final C++ implementation block in problem-notes/08-adjacent-greedy-graph-and-parsing/maximum-profit-in-job-scheduling.md.
// This is a judge-style snippet: add a main() or platform wrapper when running locally.

#include <algorithm>
#include <array>
#include <cmath>
#include <climits>
#include <cstddef>
#include <cstdint>
#include <deque>
#include <functional>
#include <iomanip>
#include <iostream>
#include <limits>
#include <map>
#include <numeric>
#include <queue>
#include <set>
#include <stack>
#include <string>
#include <tuple>
#include <unordered_map>
#include <unordered_set>
#include <utility>
#include <vector>

using namespace std;

#include <vector>
#include <algorithm>
#include <tuple>
using namespace std;

int jobScheduling(vector<int>& startTime, vector<int>& endTime, vector<int>& profit) {
    int n = startTime.size();
    
    // Combine all job info into a single vector of tuples and sort by endTime
    vector<tuple<int, int, int>> jobs(n);
    for (int i = 0; i < n; ++i)
        jobs[i] = {endTime[i], startTime[i], profit[i]};
    
    sort(jobs.begin(), jobs.end());

    // dp[i]: {endTime, maxProfit up to this job}
    vector<pair<int, int>> dp = {{0, 0}};  // Base case: 0 profit at time 0

    for (const auto& [e, s, p] : jobs) {
        // Binary search to find the last job that ends ≤ current start time
        auto it = upper_bound(dp.begin(), dp.end(), pair{s, INT_MAX});
        int prevProfit = (--it)->second;
        int currentProfit = prevProfit + p;
        
        // If including this job gives better profit, update dp
        if (currentProfit > dp.back().second)
            dp.emplace_back(e, currentProfit);
    }

    return dp.back().second;
}
