// Problem: Max product subarray
// Extracted from the final C++ implementation block in problem-notes/01-one-dimensional-dp/max-product-subarray.md.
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

int maximumProduct(vector<int>& nums) {

    int n = nums.size();

    int maxProduct = nums[0]; // Initialize the maximum product with the first element

    int currMax = nums[0]; // Initialize the current maximum product with the first element

    int currMin = nums[0]; // Initialize the current minimum product with the first element

    for (int i = 1; i < n; i++) {

        // Multiply the current element with the current maximum and minimum products

        int tempMax = max({nums[i], currMax * nums[i], currMin * nums[i]});

        int tempMin = min({nums[i], currMax * nums[i], currMin * nums[i]});

        

        // Update the current maximum and minimum products

        currMax = tempMax;

        currMin = tempMin;

        // Update the maximum product if necessary

        maxProduct = max(maxProduct, currMax);

    }

    return maxProduct;

}
