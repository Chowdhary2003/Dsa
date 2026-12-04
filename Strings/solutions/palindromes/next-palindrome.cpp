#include <algorithm>
#include <stdexcept>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

bool isPalindrome(const string& s) {
    return equal(s.begin(), s.begin() + s.size() / 2, s.rbegin());
}

string nextPalindrome(const string& s) {
    if (s.empty()) return "";
    if (!all_of(s.begin(), s.end(), [](unsigned char c) { return c >= '0' && c <= '9'; })) {
        throw invalid_argument("nextPalindrome expects a decimal digit string");
    }

    const size_t n = s.size();
    if (all_of(s.begin(), s.end(), [](char c) { return c == '9'; })) {
        return "1" + string(n - 1, '0') + "1";
    }

    auto mirror = [n](const string& prefix) {
        string result = prefix;
        const size_t mirroredStart = n % 2 == 0 ? prefix.size() : prefix.size() - 1;
        for (size_t i = mirroredStart; i > 0; --i) {
            result.push_back(prefix[i - 1]);
        }
        return result;
    };

    const size_t prefixLength = (n + 1) / 2;
    string prefix = s.substr(0, prefixLength);
    string candidate = mirror(prefix);
    if (candidate > s) return candidate;

    // Increment the leading half (including the middle digit for odd lengths).
    for (size_t i = prefix.size(); i > 0; --i) {
        if (prefix[i - 1] != '9') {
            ++prefix[i - 1];
            return mirror(prefix);
        }
        prefix[i - 1] = '0';
    }

    // The all-9 case is handled above; this is a defensive fallback.
    return "1" + string(n - 1, '0') + "1";
}
