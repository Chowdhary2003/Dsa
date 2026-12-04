#pragma once
#include <cstddef>
#include <vector>

namespace dsa::subsets {
inline void backtrack(const std::vector<int>& values,
                      std::size_t start,
                      std::vector<int>& current,
                      std::vector<std::vector<int>>& result) {
    result.push_back(current);
    for (std::size_t i = start; i < values.size(); ++i) {
        current.push_back(values[i]);
        backtrack(values, i + 1, current, result);
        current.pop_back();
    }
}

// Input values must be unique if duplicate subsets are not desired.
inline std::vector<std::vector<int>> generate(const std::vector<int>& values) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;
    backtrack(values, 0, current, result);
    return result;
}
}  // namespace dsa::subsets
