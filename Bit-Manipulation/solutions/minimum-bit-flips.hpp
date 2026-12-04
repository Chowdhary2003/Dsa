#pragma once
#include <cstdint>

namespace dsa::minimum_bit_flips {
inline int count(std::uint32_t start, std::uint32_t goal) {
    std::uint32_t differing = start ^ goal;
    int flips = 0;
    while (differing != 0u) {
        differing &= (differing - 1u);  // Clear its lowest set bit.
        ++flips;
    }
    return flips;
}
}  // namespace dsa::minimum_bit_flips
