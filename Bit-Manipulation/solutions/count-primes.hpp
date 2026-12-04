#pragma once
#include <cstddef>
#include <vector>

namespace dsa::count_primes {
// Counts primes strictly less than n (Sieve of Eratosthenes).
inline int count(int n) {
    if (n <= 2) return 0;
    std::vector<bool> is_prime(static_cast<std::size_t>(n), true);
    is_prime[0] = false;
    is_prime[1] = false;

    for (int prime = 2; 1LL * prime * prime < n; ++prime) {
        if (!is_prime[prime]) continue;
        for (long long multiple = 1LL * prime * prime;
             multiple < n; multiple += prime) {
            is_prime[static_cast<std::size_t>(multiple)] = false;
        }
    }

    int total = 0;
    for (int value = 2; value < n; ++value) {
        if (is_prime[static_cast<std::size_t>(value)]) ++total;
    }
    return total;
}
}  // namespace dsa::count_primes
