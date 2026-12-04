// Problem: Rod cutting
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/rod-cutting.md.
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

// Function to solve the unbounded knapsack problem
int unboundedKnapsack(int n, int W, vector<int>& val, vector<int>& wt) {
    // Create a vector to store the current DP state
    vector<int> cur(W + 1, 0);

    // Base Condition
    for (int i = wt[0]; i <= W; i++) {
        cur[i] = (i / wt[0]) * val[0]; // Calculate the maximum value for the first item
    }

    // Iterate over each item
    for (int ind = 1; ind < n; ind++) {
        // Iterate over each capacity from 0 to W
        for (int cap = 0; cap <= W; cap++) {
            // Calculate the maximum value without taking the current item
            int notTaken = cur[cap];

            // Calculate the maximum value by taking the current item
            int taken = INT_MIN;
            if (wt[ind] <= cap)
                taken = val[ind] + cur[cap - wt[ind]];

            // Store the maximum value in the current DP state
            cur[cap] = max(notTaken, taken);
        }
    }

    // Return the maximum value considering all items and the knapsack capacity
    return cur[W];
}
