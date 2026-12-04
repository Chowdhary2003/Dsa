#pragma once

#include <cstddef>
#include <vector>

namespace trie_notes::power_set {

inline void generate(const std::vector<int>& nums,
                     std::size_t index,
                     std::vector<int>& current,
                     std::vector<std::vector<int>>& result) {
    result.push_back(current);

    for (std::size_t i = index; i < nums.size(); ++i) {
        current.push_back(nums[i]);
        generate(nums, i + 1, current, result);
        current.pop_back();
    }
}

// Treats equal values at different indices as distinct choices.
// Thus input {1, 1} produces four index-based subsets, including two {1}s.
inline std::vector<std::vector<int>> powerSet(const std::vector<int>& nums) {
    std::vector<std::vector<int>> result;
    std::vector<int> current;
    generate(nums, 0, current, result);
    return result;
}

}  // namespace trie_notes::power_set
