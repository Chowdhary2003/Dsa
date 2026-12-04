#pragma once
#include <utility>

namespace dsa::swap_two_numbers {
// XOR swap is included for the exercise; std::swap is preferred in production.
inline std::pair<int, int> without_temporary(int a, int b) {
    a ^= b;
    b ^= a;
    a ^= b;
    return {a, b};
}
}  // namespace dsa::swap_two_numbers
