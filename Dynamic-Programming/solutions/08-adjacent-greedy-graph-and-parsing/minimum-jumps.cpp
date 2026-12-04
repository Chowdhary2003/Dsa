// Problem: Minimum Jumps
// Extracted from the final C++ implementation block in problem-notes/08-adjacent-greedy-graph-and-parsing/minimum-jumps.md.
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

/*
    Time Complexity: O(N)
    Space complexity: O(1)
    
    Where N is the number of shops.
*/


int minimumJumps(vector<int> &arr, int n)
{
    if (n == 1)
    {
        return 0;
    }
    if (arr[0] == 0)
    {
        // we cannot jump from this shop
        return -1;
    }

    int jumpsTaken = 1;
    int maxReach = arr[0];
    int stepsLeft = arr[0];

    for (int i = 1; i <= (n - 2); i++)
    {
        maxReach = max(maxReach, i + arr[i]);
        // we took a step to reach current index
        stepsLeft--;
        if (stepsLeft == 0)
        {
            jumpsTaken++;
            if (i >= maxReach)
            {
                // Impossible to reach the last shop
                return -1;
            }
            stepsLeft = maxReach - i;
        }
    }
    return jumpsTaken;
}
