#pragma once

#include <array>
#include <memory>
#include <stdexcept>
#include <string>

namespace trie_notes::implement_trie {

class Trie {
private:
    struct Node {
        std::array<std::unique_ptr<Node>, 26> children{};
        bool is_word_end = false;
    };

    std::unique_ptr<Node> root_ = std::make_unique<Node>();

    static int indexOf(char ch) noexcept {
        return (ch >= 'a' && ch <= 'z') ? ch - 'a' : -1;
    }

    const Node* findNode(const std::string& text) const noexcept {
        const Node* node = root_.get();

        for (char ch : text) {
            const int index = indexOf(ch);
            if (index < 0 || !node->children[index]) {
                return nullptr;
            }
            node = node->children[index].get();
        }

        return node;
    }

public:
    // This implementation intentionally supports lowercase English letters only.
    // Invalid input is rejected before the structure is modified.
    void insert(const std::string& word) {
        for (char ch : word) {
            if (indexOf(ch) < 0) {
                throw std::invalid_argument("Trie accepts lowercase a-z only");
            }
        }

        Node* node = root_.get();
        for (char ch : word) {
            const int index = indexOf(ch);
            if (!node->children[index]) {
                node->children[index] = std::make_unique<Node>();
            }
            node = node->children[index].get();
        }
        node->is_word_end = true;
    }

    bool search(const std::string& word) const noexcept {
        const Node* node = findNode(word);
        return node != nullptr && node->is_word_end;
    }

    bool startsWith(const std::string& prefix) const noexcept {
        return findNode(prefix) != nullptr;
    }
};

}  // namespace trie_notes::implement_trie
