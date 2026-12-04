#include <algorithm>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

vector<int> calculateZArray(const string& s) {
    vector<int> values;
    values.reserve(s.size());
    for (unsigned char c : s) values.push_back(c);

    vector<int> z(values.size(), 0);
    size_t left = 0, right = 0;
    for (size_t i = 1; i < values.size(); ++i) {
        if (i <= right) {
            z[i] = min(static_cast<int>(right - i + 1), z[i - left]);
        }
        while (i + static_cast<size_t>(z[i]) < values.size() &&
               values[static_cast<size_t>(z[i])] == values[i + static_cast<size_t>(z[i])]) {
            ++z[i];
        }
        if (i + static_cast<size_t>(z[i]) > 0 &&
            i + static_cast<size_t>(z[i]) - 1 > right) {
            left = i;
            right = i + static_cast<size_t>(z[i]) - 1;
        }
    }
    return z;
}

int countPatternOccurrences(const string& text, const string& pattern) {
    if (pattern.empty()) return static_cast<int>(text.size()) + 1;
    if (pattern.size() > text.size()) return 0;

    vector<int> values;
    values.reserve(pattern.size() + 1 + text.size());
    for (unsigned char c : pattern) values.push_back(c);
    values.push_back(256); // Separator outside the byte range.
    for (unsigned char c : text) values.push_back(c);

    vector<int> z(values.size(), 0);
    size_t left = 0, right = 0;
    for (size_t i = 1; i < values.size(); ++i) {
        if (i <= right) z[i] = min(static_cast<int>(right - i + 1), z[i - left]);
        while (i + static_cast<size_t>(z[i]) < values.size() &&
               values[static_cast<size_t>(z[i])] == values[i + static_cast<size_t>(z[i])]) {
            ++z[i];
        }
        if (i + static_cast<size_t>(z[i]) > 0 &&
            i + static_cast<size_t>(z[i]) - 1 > right) {
            left = i;
            right = i + static_cast<size_t>(z[i]) - 1;
        }
    }

    int count = 0;
    for (size_t i = pattern.size() + 1; i < values.size(); ++i) {
        if (z[i] >= static_cast<int>(pattern.size())) ++count;
    }
    return count;
}
