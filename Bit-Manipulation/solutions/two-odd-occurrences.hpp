#pragma once
#include <algorithm>
#include <cstdint>
#include <utility>
#include <vector>

namespace dsa::two_odd_occurrences {
// Exactly two values occur an odd number of times; all others occur an even number.
inline std::pair<long long, long long> find(const std::vector<long long>& values) {
    std::uint64_t combined = 0u;
    for (long long value : values) combined ^= static_cast<std::uint64_t>(value);

    const std::uint64_t distinguishing_bit = combined & (~combined + 1u);
    std::uint64_t first = 0u;
    std::uint64_t second = 0u;
    for (long long value : values) {
        const auto bits = static_cast<std::uint64_t>(value);
        if ((bits & distinguishing_bit) != 0u) first ^= bits;
        else second ^= bits;
    }

    // Convert back to the corresponding signed values in the supported C++17
    // two's-complement platforms used by common DSA judges.
    long long a = static_cast<long long>(first);
    long long b = static_cast<long long>(second);
    if (a < b) std::swap(a, b);  // Preserve the source note's descending order.
    return {a, b};
}
}  // namespace dsa::two_odd_occurrences
