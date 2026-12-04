#pragma once
#include <cstdint>

namespace dsa::set_rightmost_unset_bit {
// In a fixed 32-bit unsigned domain, UINT32_MAX has no unset bit.
inline std::uint32_t set(std::uint32_t value) {
    return value | (value + 1u);
}
}  // namespace dsa::set_rightmost_unset_bit
