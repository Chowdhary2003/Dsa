#pragma once
#include <cstdint>
#include <limits>
#include <stdexcept>

namespace dsa::divide_two_integers {
// Truncates toward zero and clamps to the 32-bit signed-int range.
// The implementation does not use multiplication, division, or modulo.
inline int divide(int dividend, int divisor) {
    if (divisor == 0) throw std::invalid_argument("division by zero");
    if (dividend == std::numeric_limits<int>::min() && divisor == -1) {
        return std::numeric_limits<int>::max();
    }

    const bool negative = (dividend < 0) != (divisor < 0);
    std::uint64_t remainder = dividend < 0
        ? static_cast<std::uint64_t>(-static_cast<std::int64_t>(dividend))
        : static_cast<std::uint64_t>(dividend);
    const std::uint64_t denominator = divisor < 0
        ? static_cast<std::uint64_t>(-static_cast<std::int64_t>(divisor))
        : static_cast<std::uint64_t>(divisor);

    std::uint64_t quotient = 0u;
    for (int shift = 31; shift >= 0; --shift) {
        if ((remainder >> shift) >= denominator) {
            remainder -= (denominator << shift);
            quotient |= (std::uint64_t{1} << shift);
        }
    }

    const std::int64_t signed_quotient = negative
        ? -static_cast<std::int64_t>(quotient)
        : static_cast<std::int64_t>(quotient);
    if (signed_quotient > std::numeric_limits<int>::max())
        return std::numeric_limits<int>::max();
    if (signed_quotient < std::numeric_limits<int>::min())
        return std::numeric_limits<int>::min();
    return static_cast<int>(signed_quotient);
}
}  // namespace dsa::divide_two_integers
