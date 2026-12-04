#pragma once

namespace dsa::power_of_two {
inline bool check(int value) {
    // A positive power of two has exactly one set bit.
    return value > 0 && (value & (value - 1)) == 0;
}
}  // namespace dsa::power_of_two
