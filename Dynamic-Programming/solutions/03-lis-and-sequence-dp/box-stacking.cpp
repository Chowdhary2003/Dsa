// Problem: Box Stacking
// Extracted from the final C++ implementation block in problem-notes/03-lis-and-sequence-dp/box-stacking.md.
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

class Solution {
public:
    struct Box {
        int length, width, height;
        
        Box(int l, int w, int h) {
            length = std::max(l, w);
            width = std::min(l, w);
            height = h;
        }

        int baseArea() const {
            return length * width;
        }
    };

    static bool compare(const Box& a, const Box& b) {
        return a.baseArea() > b.baseArea();
    }

    int maxHeight(vector<int> &height, vector<int> &width, vector<int> &length) {
        int n = height.size();
        vector<Box> allRotations;

        // Step 1: Generate all 3 valid rotations for each box
        for (int i = 0; i < n; ++i) {
            int h = height[i], w = width[i], l = length[i];

            // 3 rotations: choose one as height, others as base
            allRotations.emplace_back(l, w, h);
            allRotations.emplace_back(h, l, w);
            allRotations.emplace_back(w, h, l);
        }

        // Step 2: Sort boxes by base area (descending)
        sort(allRotations.begin(), allRotations.end(), compare);

        int m = allRotations.size();
        vector<int> dp(m);

        // Step 3: Apply DP to find max stack height ending at each box
        for (int i = 0; i < m; ++i) {
            dp[i] = allRotations[i].height; // height if used alone
            for (int j = 0; j < i; ++j) {
                if (allRotations[j].length > allRotations[i].length &&
                    allRotations[j].width > allRotations[i].width) {
                    dp[i] = std::max(dp[i], dp[j] + allRotations[i].height);
                }
            }
        }

        return *max_element(dp.begin(), dp.end());
    }
};
