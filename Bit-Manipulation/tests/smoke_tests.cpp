#include <algorithm>
#include <cassert>
#include <cstdint>
#include <iostream>
#include <limits>
#include <stdexcept>
#include <string>
#include <vector>

#include "solutions/all-divisors.hpp"
#include "solutions/check-odd-even.hpp"
#include "solutions/count-primes.hpp"
#include "solutions/count-total-set-bits.hpp"
#include "solutions/divide-two-integers.hpp"
#include "solutions/kth-bit.hpp"
#include "solutions/maximum-and-value.hpp"
#include "solutions/minimum-bit-flips.hpp"
#include "solutions/pow-x-n.hpp"
#include "solutions/power-of-two.hpp"
#include "solutions/prime-factors.hpp"
#include "solutions/set-rightmost-unset-bit.hpp"
#include "solutions/single-number-ii.hpp"
#include "solutions/single-number-iii.hpp"
#include "solutions/single-number.hpp"
#include "solutions/subsets.hpp"
#include "solutions/swap-two-numbers.hpp"
#include "solutions/two-odd-occurrences.hpp"
#include "solutions/xor-range.hpp"

int main() {
    using namespace std;

    assert(dsa::odd_even::label(0) == "even");
    assert(dsa::odd_even::label(-3) == "odd");

    assert(dsa::kth_bit::is_set_zero_based(10u, 1));
    assert(!dsa::kth_bit::is_set_zero_based(10u, 0));
    assert(dsa::kth_bit::is_set_one_based(10u, 2));

    assert(dsa::power_of_two::check(1));
    assert(dsa::power_of_two::check(16));
    assert(!dsa::power_of_two::check(0));
    assert(!dsa::power_of_two::check(-8));

    assert(dsa::set_rightmost_unset_bit::set(5u) == 7u);
    assert(dsa::set_rightmost_unset_bit::set(0u) == 1u);
    assert(dsa::set_rightmost_unset_bit::set(numeric_limits<uint32_t>::max()) == numeric_limits<uint32_t>::max());

    assert(dsa::minimum_bit_flips::count(10u, 7u) == 3);
    assert(dsa::minimum_bit_flips::count(3u, 4u) == 3);

    assert(dsa::single_number::find({4, 1, 2, 1, 2}) == 4);
    assert(dsa::single_number_ii::find({2, 2, 3, 2}) == 3);
    assert(dsa::single_number_ii::find({0, 1, 0, 1, 0, 1, 99}) == 99);
    assert((dsa::single_number_iii::find({1, 2, 1, 3, 2, 5}) == vector<int>{3, 5}));
    assert((dsa::single_number_iii::find({-1, 0}) == vector<int>{-1, 0}));
    assert((dsa::two_odd_occurrences::find({1, 2, 1, 3, 2, 5}) == pair<long long, long long>{5, 3}));

    assert(dsa::xor_range::find(0u, 3u) == 0u);
    assert(dsa::xor_range::find(3u, 3u) == 3u);
    assert(dsa::xor_range::find(4u, 6u) == (4u ^ 5u ^ 6u));

    assert(dsa::subsets::generate({0}).size() == 2u);
    assert(dsa::subsets::generate({1, 2, 3}).size() == 8u);
    assert(dsa::subsets::generate({}).size() == 1u);

    assert(dsa::maximum_and_value::find({4u, 8u, 12u, 16u}) == 8u);
    assert(dsa::maximum_and_value::find({4u, 8u, 16u, 2u}) == 0u);
    assert(dsa::maximum_and_value::find({7u, 7u}) == 7u);

    assert(dsa::divide_two_integers::divide(10, 3) == 3);
    assert(dsa::divide_two_integers::divide(7, -3) == -2);
    assert(dsa::divide_two_integers::divide(numeric_limits<int>::min(), -1) == numeric_limits<int>::max());
    assert(dsa::divide_two_integers::divide(numeric_limits<int>::min(), 1) == numeric_limits<int>::min());
    bool zero_divisor_threw = false;
    try { (void)dsa::divide_two_integers::divide(1, 0); }
    catch (const invalid_argument&) { zero_divisor_threw = true; }
    assert(zero_divisor_threw);

    assert((dsa::swap_two_numbers::without_temporary(2, 3) == pair<int, int>{3, 2}));
    assert((dsa::swap_two_numbers::without_temporary(7, 7) == pair<int, int>{7, 7}));
    assert(dsa::pow_x_n::calculate(2.0, 10) == 1024.0);
    assert(dsa::pow_x_n::calculate(2.0, -2) == 0.25);
    assert(dsa::pow_x_n::calculate(1.0, numeric_limits<int>::min()) == 1.0);

    assert((dsa::all_divisors::find(36) == vector<int>{1, 2, 3, 4, 6, 9, 12, 18, 36}));
    assert(dsa::all_divisors::find(0).empty());
    assert(dsa::count_primes::count(10) == 4);
    assert(dsa::count_primes::count(2) == 0);
    assert(dsa::count_total_set_bits::count(3) == 4);
    assert(dsa::count_total_set_bits::count(4) == 5);
    assert((dsa::prime_factors::distinct(60) == vector<int>{2, 3, 5}));
    assert((dsa::prime_factors::distinct(97) == vector<int>{97}));
    assert(dsa::prime_factors::distinct(1).empty());

    // Bounded property checks against simple reference implementations.
    for (int n = 0; n <= 200; ++n) {
        int expected_prime_count = 0;
        for (int candidate = 2; candidate < n; ++candidate) {
            bool prime = true;
            for (int factor = 2; factor * factor <= candidate; ++factor) {
                if (candidate % factor == 0) { prime = false; break; }
            }
            if (prime) ++expected_prime_count;
        }
        assert(dsa::count_primes::count(n) == expected_prime_count);

        long long expected_bit_total = 0;
        for (int value = 0; value <= n; ++value) {
            unsigned int bits = static_cast<unsigned int>(value);
            while (bits != 0u) { expected_bit_total += bits & 1u; bits >>= 1u; }
        }
        assert(dsa::count_total_set_bits::count(n) == expected_bit_total);

        vector<int> expected_divisors;
        if (n > 0) {
            for (int divisor = 1; divisor <= n; ++divisor)
                if (n % divisor == 0) expected_divisors.push_back(divisor);
        }
        assert(dsa::all_divisors::find(n) == expected_divisors);
    }

    for (uint32_t left = 0; left <= 30; ++left) {
        uint32_t expected_xor = 0u;
        for (uint32_t right = left; right <= 30; ++right) {
            expected_xor ^= right;
            assert(dsa::xor_range::find(left, right) == expected_xor);
        }
    }

    for (int dividend = -100; dividend <= 100; ++dividend) {
        for (int divisor = -20; divisor <= 20; ++divisor) {
            if (divisor == 0) continue;
            assert(dsa::divide_two_integers::divide(dividend, divisor) == dividend / divisor);
        }
    }

    for (uint32_t a = 0; a < 16; ++a) {
        for (uint32_t b = 0; b < 16; ++b) {
            for (uint32_t c = 0; c < 16; ++c) {
                const vector<uint32_t> values{a, b, c};
                const uint32_t expected = max({a & b, a & c, b & c});
                assert(dsa::maximum_and_value::find(values) == expected);
            }
        }
    }

    cout << "All 19 reference solutions and bounded property checks passed.\n";
    return 0;
}
