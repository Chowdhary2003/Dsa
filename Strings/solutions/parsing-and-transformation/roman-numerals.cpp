#include <stdexcept>
#include <string>
#include <unordered_map>
#include <utility>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

int romanToInt(const string& s) {
    static const unordered_map<char, int> value = {
        {'I', 1}, {'V', 5}, {'X', 10}, {'L', 50},
        {'C', 100}, {'D', 500}, {'M', 1000}
    };

    int total = 0;
    for (size_t i = 0; i < s.size(); ++i) {
        auto current = value.find(s[i]);
        if (current == value.end()) throw invalid_argument("Invalid Roman numeral symbol");

        int currentValue = current->second;
        int nextValue = 0;
        if (i + 1 < s.size()) {
            auto next = value.find(s[i + 1]);
            if (next == value.end()) throw invalid_argument("Invalid Roman numeral symbol");
            nextValue = next->second;
        }
        total += currentValue < nextValue ? -currentValue : currentValue;
    }
    return total;
}

string intToRoman(int number) {
    if (number < 1 || number > 3999) {
        throw out_of_range("intToRoman supports values from 1 through 3999");
    }

    static const vector<pair<int, string>> values = {
        {1000, "M"}, {900, "CM"}, {500, "D"}, {400, "CD"},
        {100, "C"}, {90, "XC"}, {50, "L"}, {40, "XL"},
        {10, "X"}, {9, "IX"}, {5, "V"}, {4, "IV"}, {1, "I"}
    };

    string result;
    for (const auto& [value, symbol] : values) {
        while (number >= value) {
            result += symbol;
            number -= value;
        }
    }
    return result;
}
