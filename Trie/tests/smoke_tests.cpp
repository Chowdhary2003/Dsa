#include <cassert>
#include <iostream>
#include <limits>
#include <algorithm>
#include <random>
#include <stdexcept>
#include <string>
#include <vector>

#include "trie-fundamentals/implement_trie.hpp"
#include "trie-fundamentals/complete_string.hpp"
#include "trie-applications/distinct_substrings.hpp"
#include "trie-applications/spell_checking.hpp"
#include "bitwise-trie/maximum_xor_pair.hpp"
#include "bitwise-trie/maximum_xor_with_limit.hpp"
#include "backtracking/power_set.hpp"

int main() {
    using namespace trie_notes;

    // Trie fundamentals.
    {
        implement_trie::Trie trie;
        trie.insert("apple");
        assert(trie.search("apple"));
        assert(!trie.search("app"));
        assert(trie.startsWith("app"));
        trie.insert("app");
        assert(trie.search("app"));
        assert(trie.startsWith(""));
        assert(!trie.search("Apple"));

        implement_trie::Trie empty_word_trie;
        empty_word_trie.insert("");
        assert(empty_word_trie.search(""));
        assert(empty_word_trie.startsWith(""));

        bool threw = false;
        try {
            trie.insert("Bad");
        } catch (const std::invalid_argument&) {
            threw = true;
        }
        assert(threw);
    }

    // Longest complete string and lexicographic tie-break.
    {
        assert(complete_string::longestCompleteString(
                   {"n", "ni", "nin", "ninj", "ninja", "ninga"}) == "ninja");
        assert(complete_string::longestCompleteString(
                   {"a", "ap", "app", "appl", "apple", "apply"}) == "apple");
        assert(complete_string::longestCompleteString({"abc", "bc"}) == "None");
        assert(complete_string::longestCompleteString({}) == "None");
    }

    // Distinct substrings: Trie and hash-set implementations must agree.
    {
        using distinct_substrings::countWithSuffixTrie;
        using distinct_substrings::countWithHashSet;
        assert(countWithSuffixTrie("") == 0);
        assert(countWithSuffixTrie("a") == 1);
        assert(countWithSuffixTrie("aaa") == 3);
        assert(countWithSuffixTrie("aba") == 5);
        assert(countWithSuffixTrie("ababa") == 9);
        for (const std::string text : {"", "a", "aa", "aba", "ababa", "abcabc"}) {
            assert(countWithSuffixTrie(text) == countWithHashSet(text));
        }
    }

    // Prefix-based spell suggestions, including terminal + longer descendants.
    {
        const std::vector<std::string> dictionary{"cat", "car", "cart", "dog", "cat"};
        assert((spell_checking::spellChecker(dictionary, "cat") ==
                std::vector<std::string>{}));
        assert((spell_checking::spellChecker(dictionary, "ca") ==
                std::vector<std::string>{"car", "cart", "cat"}));
        assert((spell_checking::spellChecker(dictionary, "can") ==
                std::vector<std::string>{"car", "cart", "cat"}));
        assert((spell_checking::spellChecker(dictionary, "z") ==
                std::vector<std::string>{"car", "cart", "cat", "dog"}));
        assert((spell_checking::spellChecker({}, "anything") ==
                std::vector<std::string>{}));
    }

    // Greedy prefix-set maximum XOR.
    {
        assert(maximum_xor_pair::findMaximumXOR({3, 10, 5, 25, 2, 8}) == 28);
        assert(maximum_xor_pair::findMaximumXOR({14, 70, 53, 83, 49, 91, 36, 80, 92, 51, 66, 70}) == 127);
        assert(maximum_xor_pair::findMaximumXOR({7}) == 0);
        assert(maximum_xor_pair::findMaximumXOR({}) == 0);
        assert(maximum_xor_pair::findMaximumXOR(
                   {0, std::numeric_limits<int>::max()}) ==
               std::numeric_limits<int>::max());
    }

    // Binary Trie + offline threshold queries.
    {
        using maximum_xor_with_limit::maximizeXor;
        assert((maximizeXor({0, 1, 2, 3, 4}, {{3, 1}, {1, 3}, {5, 6}}) ==
                std::vector<int>{3, 3, 7}));
        assert((maximizeXor({5, 2, 4, 6, 6, 3}, {{12, 4}, {8, 1}, {6, 3}}) ==
                std::vector<int>{15, -1, 5}));
        assert((maximizeXor({}, {{2, 10}}) == std::vector<int>{-1}));
        assert((maximizeXor({8, 9}, {}) == std::vector<int>{}));
        assert((maximizeXor({0, std::numeric_limits<int>::max()},
                            {{0, std::numeric_limits<int>::max()}}) ==
                std::vector<int>{std::numeric_limits<int>::max()}));
    }

    // Power set, including empty input and positional duplicate behavior.
    {
        assert((power_set::powerSet({}) ==
                std::vector<std::vector<int>>{{}}));
        assert((power_set::powerSet({1, 2}) ==
                std::vector<std::vector<int>>{{}, {1}, {1, 2}, {2}}));
        assert(power_set::powerSet({1, 1}).size() == 4);
    }


    // Deterministic property checks against brute-force references.
    {
        // All binary-alphabet strings up to length 6.
        for (int length = 0; length <= 6; ++length) {
            const int count = 1 << length;
            for (int mask = 0; mask < count; ++mask) {
                std::string text;
                for (int bit = length - 1; bit >= 0; --bit) {
                    text.push_back(((mask >> bit) & 1) ? 'b' : 'a');
                }
                assert(distinct_substrings::countWithSuffixTrie(text) ==
                       distinct_substrings::countWithHashSet(text));
            }
        }

        std::mt19937 rng(20261204);
        std::uniform_int_distribution<int> length_dist(0, 8);
        std::uniform_int_distribution<int> value_dist(0, 1023);

        for (int trial = 0; trial < 200; ++trial) {
            const int n = length_dist(rng);
            std::vector<int> nums(n);
            for (int& value : nums) value = value_dist(rng);

            int brute_pair = 0;
            for (int x : nums) {
                for (int y : nums) brute_pair = std::max(brute_pair, x ^ y);
            }
            assert(maximum_xor_pair::findMaximumXOR(nums) == brute_pair);

            std::vector<std::vector<int>> queries;
            for (int q = 0, qn = length_dist(rng); q < qn; ++q) {
                queries.push_back({value_dist(rng), value_dist(rng)});
            }
            const std::vector<int> got =
                maximum_xor_with_limit::maximizeXor(nums, queries);

            for (std::size_t q = 0; q < queries.size(); ++q) {
                int brute = -1;
                for (int value : nums) {
                    if (value <= queries[q][1]) {
                        brute = std::max(brute, value ^ queries[q][0]);
                    }
                }
                assert(got[q] == brute);
            }
        }
    }

    std::cout << "All Trie repository smoke tests passed.\n";
    return 0;
}
