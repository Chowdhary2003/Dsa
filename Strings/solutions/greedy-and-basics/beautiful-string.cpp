#include <algorithm>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <iostream>
#include <string>
#include <algorithm> // for std::min

int minOperationsToMakeBeautiful(const string& str) {
    int countStartWith0 = 0;
    int countStartWith1 = 0;

    for (size_t i = 0; i < str.size(); ++i) {
        char expected0 = (i % 2 == 0) ? '0' : '1'; // Beautiful string starting with '0'
        char expected1 = (i % 2 == 0) ? '1' : '0'; // Beautiful string starting with '1'

        if (str[i] != expected0) {
            ++countStartWith0;
        }

        if (str[i] != expected1) {
            ++countStartWith1;
        }
    }

    return min(countStartWith0, countStartWith1);
}
