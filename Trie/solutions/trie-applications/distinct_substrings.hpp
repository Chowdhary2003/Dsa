#pragma once

#include <array>
#include <cstddef>
#include <stdexcept>
#include <string>
#include <unordered_set>
#include <vector>

namespace trie_notes::distinct_substrings {

// Counts all distinct non-empty substrings using a suffix Trie.
// The alphabet is lowercase English letters (a-z).
inline std::size_t countWithSuffixTrie(const std::string& text) {
    struct Node {
        std::array<int, 26> next;
        Node() { next.fill(-1); }
    };

    for (char ch : text) {
        if (ch < 'a' || ch > 'z') {
            throw std::invalid_argument("Suffix Trie accepts lowercase a-z only");
        }
    }

    std::vector<Node> trie(1);  // Root represents the empty prefix.
    std::size_t distinct_count = 0;

    for (std::size_t start = 0; start < text.size(); ++start) {
        int node = 0;

        for (std::size_t end = start; end < text.size(); ++end) {
            const int index = text[end] - 'a';

            if (trie[node].next[index] == -1) {
                trie[node].next[index] = static_cast<int>(trie.size());
                trie.emplace_back();
                ++distinct_count;
            }

            node = trie[node].next[index];
        }
    }

    return distinct_count;
}

// Simple reference implementation, useful for cross-checking small inputs.
// Expected O(n^3) character work due to hashing/copying all substrings.
inline std::size_t countWithHashSet(const std::string& text) {
    std::unordered_set<std::string> substrings;

    for (std::size_t start = 0; start < text.size(); ++start) {
        std::string current;
        for (std::size_t end = start; end < text.size(); ++end) {
            current.push_back(text[end]);
            substrings.insert(current);
        }
    }

    return substrings.size();
}

}  // namespace trie_notes::distinct_substrings
