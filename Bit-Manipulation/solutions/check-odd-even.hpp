#pragma once
#include <string>

namespace dsa::odd_even {
// Remainder works for positive and negative signed integers.
inline std::string label(int value) {
    return (value % 2 == 0) ? "even" : "odd";
}
}  // namespace dsa::odd_even
