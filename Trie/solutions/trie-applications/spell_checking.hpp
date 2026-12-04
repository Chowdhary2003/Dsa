#pragma once

#include <array>
#include <string>
#include <vector>

namespace trie_notes::spell_checking {

// Behavior preserved from the supplied note and made explicit:
// 1. If query is an exact dictionary word, return no suggestions.
// 2. Otherwise, find the longest prefix of query that exists as a Trie path.
// 3. Return every dictionary word below that node, in lexicographic order.
// Duplicate dictionary entries produce one suggestion.
class SpellChecker {
private:
    struct Node {
        std::array<int, 26> next{};
        bool is_word_end = false;

        Node() { next.fill(-1); }
    };

    std::vector<Node> nodes_{1};

    static int indexOf(char ch) noexcept {
        return (ch >= 'a' && ch <= 'z') ? ch - 'a' : -1;
    }

    void collect(int node, std::string& current,
                 std::vector<std::string>& output) const {
        if (nodes_[node].is_word_end) {
            output.push_back(current);
        }

        for (int index = 0; index < 26; ++index) {
            const int child = nodes_[node].next[index];
            if (child == -1) {
                continue;
            }

            current.push_back(static_cast<char>('a' + index));
            collect(child, current, output);
            current.pop_back();
        }
    }

public:
    explicit SpellChecker(const std::vector<std::string>& dictionary) {
        for (const std::string& word : dictionary) {
            insert(word);
        }
    }

    void insert(const std::string& word) {
        for (char ch : word) {
            if (indexOf(ch) < 0) {
                return;  // Ignore invalid dictionary entries consistently.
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

    std::vector<std::string> suggestions(const std::string& query) const {
        int node = 0;
        std::string matched_prefix;

        for (char ch : query) {
            const int index = indexOf(ch);
            if (index < 0) {
                return {};
            }

            const int child = nodes_[node].next[index];
            if (child == -1) {
                break;
            }

            node = child;
            matched_prefix.push_back(ch);
        }

        // If the complete query is a dictionary word, it is already correct.
        if (matched_prefix.size() == query.size() &&
            nodes_[node].is_word_end) {
            return {};
        }

        std::vector<std::string> result;
        collect(node, matched_prefix, result);
        return result;
    }
};

inline std::vector<std::string> spellChecker(
    const std::vector<std::string>& dictionary,
    const std::string& query) {
    return SpellChecker(dictionary).suggestions(query);
}

}  // namespace trie_notes::spell_checking
