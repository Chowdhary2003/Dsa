#pragma once

namespace dsa::pow_x_n {
// Binary exponentiation; handles INT_MIN by widening before negation.
inline double calculate(double base, int exponent) {
    long long power = exponent;
    if (power < 0) {
        base = 1.0 / base;
        power = -power;
    }

    double result = 1.0;
    while (power > 0) {
        if ((power & 1LL) != 0) result *= base;
        base *= base;
        power >>= 1;
    }
    return result;
}
}  // namespace dsa::pow_x_n
