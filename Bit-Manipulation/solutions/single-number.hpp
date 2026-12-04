#pragma once
#include <vector>

namespace dsa::single_number {
// Exactly one value occurs once; every other value occurs twice.
inline int find(const std::vector<int>& values) {
    int answer = 0;
    for (int value : values) answer ^= value;
    return answer;
}
}  // namespace dsa::single_number
