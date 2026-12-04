#pragma once
#include <vector>

namespace dsa::all_divisors {
// Returns positive divisors in ascending order. Non-positive input -> empty.
inline std::vector<int> find(int n) {
    if (n <= 0) return {};
    std::vector<int> small;
    std::vector<int> large;
    for (int divisor = 1; divisor <= n / divisor; ++divisor) {
        if (n % divisor == 0) {
            small.push_back(divisor);
            const int paired = n / divisor;
            if (paired != divisor) large.push_back(paired);
        }
    }
    for (auto it = large.rbegin(); it != large.rend(); ++it) {
        small.push_back(*it);
    }
    return small;
}
}  // namespace dsa::all_divisors
