#include <cctype>
#include <climits>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

int myAtoi(const string& s) {
    size_t i = 0;
    while (i < s.size() && isspace(static_cast<unsigned char>(s[i]))) ++i;
    if (i == s.size()) return 0;

    int sign = 1;
    if (s[i] == '+' || s[i] == '-') {
        sign = (s[i] == '-') ? -1 : 1;
        ++i;
    }

    const long long limit = sign == 1
        ? static_cast<long long>(INT_MAX)
        : -static_cast<long long>(INT_MIN);
    long long value = 0;

    while (i < s.size() && isdigit(static_cast<unsigned char>(s[i]))) {
        const int digit = s[i++] - '0';
        if (value > (limit - digit) / 10) {
            return sign == 1 ? INT_MAX : INT_MIN;
        }
        value = value * 10 + digit;
    }
    return static_cast<int>(sign * value);
}
