// Problem: Job sequencing
// Extracted from the final C++ implementation block in problem-notes/08-adjacent-greedy-graph-and-parsing/job-sequencing.md.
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

bool compare(vector<int> &job1, vector<int> &job2) {

    return job1[1] > job2[1]; // Sort by profit in descending order

}

int jobScheduling(vector<vector<int>> &jobs) {

    sort(jobs.begin(), jobs.end(), compare);

    int maxProfit = 0;

    set<int, greater<int>> slots;

    for (int i = 1; i <= jobs.size(); i++) {

        slots.insert(i); // Initialize set with all slots

    }

    for (int i = 0; i < jobs.size(); i++) {

        auto it = slots.lower_bound(jobs[i][0]); // Find a slot equal to or greater than the job's deadline

        if (it != slots.end()) {

            maxProfit += jobs[i][1];

            slots.erase(it); // Remove the used slot from the set

        }

    }

    return maxProfit;

}
