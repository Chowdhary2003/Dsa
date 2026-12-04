#pragma once
#include <algorithm>

namespace dsa::count_total_set_bits {
// Counts 1-bits in the binary representations of every value in [0, n].
// The input is a non-negative int; long long stores the aggregate count.
inline long long count(int n) {
    if (n <= 0) return 0;
    const long long limit = static_cast<long long>(n) + 1;
    long long total = 0;
    for (long long bit = 1; bit <= n; bit <<= 1) {
        const long long cycle = bit << 1;
        const long long complete_cycles = limit / cycle;
        const long long remainder = limit % cycle;
        total += complete_cycles * bit + std::max(0LL, remainder - bit);
    }
    return total;
}
}  // namespace dsa::count_total_set_bits
