// Problem: Assign Cookies
// Extracted from the final C++ implementation block in problem-notes/08-adjacent-greedy-graph-and-parsing/assign-cookies.md.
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

class Solution {
public:
    int findContentChildren(vector<int>& g, vector<int>& s) {
        sort(g.begin(), g.end()); // Sort greed factors
        sort(s.begin(), s.end()); // Sort cookie sizes

        int child = 0, cookie = 0;
        int n = g.size(), m = s.size();

        while (child < n && cookie < m) {
            if (s[cookie] >= g[child]) {
                ++child; // Child is content
            }
            ++cookie; // Try next cookie
        }

        return child; // Number of content children
    }
};
