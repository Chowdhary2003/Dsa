#pragma once
#include <cstdint>
#include <vector>

namespace dsa::maximum_and_value {
// Returns max(values[i] & values[j]) for distinct indices i and j.
// Uses the full 32-bit unsigned domain and O(1) auxiliary space.
inline std::uint32_t find(const std::vector<std::uint32_t>& values) {
    std::uint32_t answer = 0u;
    for (int bit = 31; bit >= 0; --bit) {
        const std::uint32_t candidate = answer | (std::uint32_t{1} << bit);
        int supporting_values = 0;
        for (std::uint32_t value : values) {
            if ((value & candidate) == candidate) ++supporting_values;
            if (supporting_values == 2) break;
        }
        if (supporting_values >= 2) answer = candidate;
    }
    return answer;
}
}  // namespace dsa::maximum_and_value
