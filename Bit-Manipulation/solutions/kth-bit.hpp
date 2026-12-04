#pragma once
#include <cstdint>
#include <stdexcept>

namespace dsa::kth_bit {
// k is zero-based: k == 0 means the least-significant bit.
inline bool is_set_zero_based(std::uint32_t value, unsigned k) {
    if (k >= 32) throw std::out_of_range("bit index must be in [0, 31]");
    return ((value >> k) & 1u) != 0u;
}

// k is one-based: k == 1 means the least-significant bit.
inline bool is_set_one_based(std::uint32_t value, unsigned k) {
    if (k == 0 || k > 32) throw std::out_of_range("bit index must be in [1, 32]");
    return is_set_zero_based(value, k - 1);
}
}  // namespace dsa::kth_bit
