#pragma once
#include <algorithm>
#include <cstdint>
#include <vector>

namespace dsa::single_number_iii {
// Exactly two values occur once; every other value occurs twice.
inline std::vector<int> find(const std::vector<int>& values) {
    std::uint32_t combined = 0u;
    for (int value : values) combined ^= static_cast<std::uint32_t>(value);

    // The two unique values differ in at least one bit because combined != 0.
    const std::uint32_t distinguishing_bit = combined & (~combined + 1u);
    int first = 0;
    int second = 0;
    for (int value : values) {
        if ((static_cast<std::uint32_t>(value) & distinguishing_bit) != 0u) {
            first ^= value;
        } else {
            second ^= value;
        }
    }
    std::vector<int> answer{first, second};
    std::sort(answer.begin(), answer.end());  // Deterministic order for revision/tests.
    return answer;
}
}  // namespace dsa::single_number_iii
