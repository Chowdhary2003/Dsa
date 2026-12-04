#pragma once

#include <algorithm>
#include <array>
#include <stdexcept>
#include <tuple>
#include <vector>

namespace trie_notes::maximum_xor_with_limit {

class BinaryTrie {
private:
    struct Node {
        std::array<int, 2> child{{-1, -1}};
    };

    std::vector<Node> nodes_{1};

public:
    void insert(int value) {
        if (value < 0) {
            throw std::invalid_argument("Binary Trie expects non-negative integers");
        }

        int node = 0;
        for (int bit = 30; bit >= 0; --bit) {
            const int current_bit = (value >> bit) & 1;

            if (nodes_[node].child[current_bit] == -1) {
                const int new_node = static_cast<int>(nodes_.size());
                nodes_[node].child[current_bit] = new_node;
                nodes_.emplace_back();
            }

            node = nodes_[node].child[current_bit];
        }
    }

    bool empty() const noexcept {
        return nodes_.size() == 1 &&
               nodes_[0].child[0] == -1 &&
               nodes_[0].child[1] == -1;
    }

    int maxXOR(int value) const {
        if (value < 0) {
            throw std::invalid_argument("Binary Trie expects non-negative integers");
        }
        if (empty()) {
            return -1;
        }

        int node = 0;
        int answer = 0;

        for (int bit = 30; bit >= 0; --bit) {
            const int current_bit = (value >> bit) & 1;
            const int preferred = 1 - current_bit;

            if (nodes_[node].child[preferred] != -1) {
                answer |= (1 << bit);
                node = nodes_[node].child[preferred];
            } else {
                node = nodes_[node].child[current_bit];
            }
        }

        return answer;
    }
};

// queries[i] must be {xi, mi}. The input nums is passed by value so sorting
// does not mutate the caller's vector.
inline std::vector<int> maximizeXor(
    std::vector<int> nums,
    const std::vector<std::vector<int>>& queries) {

    for (int value : nums) {
        if (value < 0) {
            throw std::invalid_argument("nums must contain non-negative integers");
        }
    }

    struct Query {
        int limit;
        int value;
        int original_index;
    };

    std::vector<Query> ordered;
    ordered.reserve(queries.size());

    for (std::size_t i = 0; i < queries.size(); ++i) {
        if (queries[i].size() != 2) {
            throw std::invalid_argument("Each query must contain exactly {xi, mi}");
        }
        const int x = queries[i][0];
        const int limit = queries[i][1];
        if (x < 0 || limit < 0) {
            throw std::invalid_argument("Query values must be non-negative");
        }
        ordered.push_back({limit, x, static_cast<int>(i)});
    }

    std::sort(nums.begin(), nums.end());
    std::sort(ordered.begin(), ordered.end(),
              [](const Query& a, const Query& b) {
                  if (a.limit != b.limit) return a.limit < b.limit;
                  return a.original_index < b.original_index;
              });

    BinaryTrie trie;
    std::vector<int> answer(queries.size(), -1);
    std::size_t inserted = 0;

    for (const Query& query : ordered) {
        while (inserted < nums.size() && nums[inserted] <= query.limit) {
            trie.insert(nums[inserted]);
            ++inserted;
        }

        answer[query.original_index] = trie.maxXOR(query.value);
    }

    return answer;
}

}  // namespace trie_notes::maximum_xor_with_limit
