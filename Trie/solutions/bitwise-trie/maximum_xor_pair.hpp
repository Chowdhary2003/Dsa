#pragma once

#include <cstdint>
#include <stdexcept>
#include <unordered_set>
#include <vector>

namespace trie_notes::maximum_xor_pair {

// Greedily fixes the answer from the most significant bit to the least.
// Inputs are non-negative signed 32-bit integers, so bits 30..0 are used.
inline int findMaximumXOR(const std::vector<int>& nums) {
    for (int value : nums) {
        if (value < 0) {
            throw std::invalid_argument("Maximum XOR expects non-negative integers");
        }
    }

    std::uint32_t best = 0;
    std::uint32_t mask = 0;

    for (int bit = 30; bit >= 0; --bit) {
        const std::uint32_t bit_mask = (std::uint32_t{1} << bit);
        mask |= bit_mask;

        std::unordered_set<std::uint32_t> prefixes;
        prefixes.reserve(nums.size() * 2 + 1);

        for (int value : nums) {
            prefixes.insert(static_cast<std::uint32_t>(value) & mask);
        }

        const std::uint32_t candidate = best | bit_mask;
        bool possible = false;

        for (std::uint32_t prefix : prefixes) {
            if (prefixes.count(prefix ^ candidate) != 0) {
                possible = true;
                break;
            }
        }

        if (possible) {
            best = candidate;
        }
    }

    return static_cast<int>(best);
}

}  // namespace trie_notes::maximum_xor_pair
