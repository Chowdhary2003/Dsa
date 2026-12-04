#pragma once
#include <vector>

namespace dsa::single_number_ii {
// Exactly one value occurs once; every other value occurs three times.
inline int find(const std::vector<int>& values) {
    int ones = 0;
    int twos = 0;
    for (int value : values) {
        ones = (ones ^ value) & ~twos;
        twos = (twos ^ value) & ~ones;
    }
    return ones;
}
}  // namespace dsa::single_number_ii
