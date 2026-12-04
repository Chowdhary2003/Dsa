#pragma once

#include <array>
#include <string>
#include <vector>

namespace trie_notes::complete_string {

class Trie {
private:
    struct Node {
        std::array<int, 26> next{};
        bool is_word_end = false;

        Node() { next.fill(-1); }
    };

    std::vector<Node> nodes_{1};  // Node 0 is the root.

    static int indexOf(char ch) noexcept {
        return (ch >= 'a' && ch <= 'z') ? ch - 'a' : -1;
    }

public:
    void insert(const std::string& word) {
        for (char ch : word) {
            if (indexOf(ch) < 0) {
                return;  // Ignore the entire word; do not leave partial paths.
            }
        }

        int node = 0;
        for (char ch : word) {
            const int index = indexOf(ch);
            if (nodes_[node].next[index] == -1) {
                nodes_[node].next[index] = static_cast<int>(nodes_.size());
                nodes_.emplace_back();
            }
            node = nodes_[node].next[index];
        }

        nodes_[node].is_word_end = true;
    }

    bool hasEveryNonEmptyPrefix(const std::string& word) const {
        int node = 0;

        for (char ch : word) {
            const int index = indexOf(ch);
            if (index < 0 || nodes_[node].next[index] == -1) {
                return false;
            }

            node = nodes_[node].next[index];
            if (!nodes_[node].is_word_end) {
                return false;
            }
        }

        return !word.empty();
    }
};

inline std::string longestCompleteString(const std::vector<std::string>& words) {
    Trie trie;
    for (const std::string& word : words) {
        trie.insert(word);
    }

    std::string answer;
    for (const std::string& word : words) {
        if (!trie.hasEveryNonEmptyPrefix(word)) {
            continue;
        }

        if (word.size() > answer.size() ||
            (word.size() == answer.size() && (answer.empty() || word < answer))) {
            answer = word;
        }
    }

    return answer.empty() ? "None" : answer;
}

}  // namespace trie_notes::complete_string
