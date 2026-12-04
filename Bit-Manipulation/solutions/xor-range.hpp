#pragma once
#include <cstdint>
#include <stdexcept>

namespace dsa::xor_range {
inline std::uint32_t prefix(std::uint32_t n) {
    switch (n & 3u) {
        case 0u: return n;
        case 1u: return 1u;
        case 2u: return n + 1u;
        default: return 0u;
    }
}

// Inclusive XOR over [left, right]. Requires 0 <= left <= right.
inline std::uint32_t find(std::uint32_t left, std::uint32_t right) {
    if (left > right) throw std::invalid_argument("left must not exceed right");
    return prefix(right) ^ (left == 0u ? 0u : prefix(left - 1u));
}
}  // namespace dsa::xor_range
