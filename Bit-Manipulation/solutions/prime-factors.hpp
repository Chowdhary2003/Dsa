#pragma once
#include <vector>

namespace dsa::prime_factors {
// Returns each distinct prime factor once, in ascending order. n < 2 -> empty.
inline std::vector<int> distinct(int n) {
    std::vector<int> factors;
    if (n < 2) return factors;

    for (int factor = 2; factor <= n / factor; ++factor) {
        if (n % factor != 0) continue;
        factors.push_back(factor);
        while (n % factor == 0) n /= factor;
    }
    if (n > 1) factors.push_back(n);
    return factors;
}
}  // namespace dsa::prime_factors
