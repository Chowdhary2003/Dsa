// Problem: Partition Array Into Two Arrays to Minimize Sum Difference
// Extracted from the final C++ implementation block in problem-notes/02-knapsack-and-partition/partition-array-into-two-arrays-to-minimize-sum-difference.md.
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

using namespace std;

class Solution {
public:
    int minimumDifference(vector<int>& nums) {
        int n = nums.size() / 2;
        vector<int> left(nums.begin(), nums.begin() + n);
        vector<int> right(nums.begin() + n, nums.end());

        auto getSubsetSums = [](const vector<int>& arr) {
            int n = arr.size();
            unordered_map<int, vector<int>> sumByCount;
            for (int mask = 0; mask < (1 << n); ++mask) {
                int sum = 0, cnt = 0;
                for (int i = 0; i < n; ++i) {
                    if (mask & (1 << i)) {
                        sum += arr[i];
                        ++cnt;
                    }
                }
                sumByCount[cnt].push_back(sum);
            }
            return sumByCount;
        };

        auto leftSums = getSubsetSums(left);
        auto rightSums = getSubsetSums(right);

        int totalSum = accumulate(nums.begin(), nums.end(), 0);
        int result = abs(totalSum - 2 * accumulate(left.begin(), left.end(), 0)); // worst-case init

        for (int k = 0; k <= n; ++k) {
            vector<int>& l = leftSums[k];
            vector<int>& r = rightSums[n - k];
            sort(r.begin(), r.end());  // sort for binary search

            for (int sumL : l) {
                int target = totalSum / 2 - sumL;

                // Find closest sum in r to 'target' using lower_bound
                auto it = lower_bound(r.begin(), r.end(), target);
                if (it != r.end()) {
                    int sum = sumL + *it;
                    result = min(result, abs(totalSum - 2 * sum));
                }
                if (it != r.begin()) {
                    --it;
                    int sum = sumL + *it;
                    result = min(result, abs(totalSum - 2 * sum));
                }
            }
        }

        return result;
    }
};
