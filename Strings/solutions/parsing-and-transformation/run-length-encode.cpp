#include <sstream>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <iostream>
#include <sstream>
#include <string>

// Run-Length Encoding function
string runLengthEncode(const string& input) {
    if (input.empty()) return "";

    ostringstream encoded;
    int count = 1;

    for (size_t i = 1; i <= input.size(); ++i) {
        // Check if the current char is different from the previous
        if (i == input.size() || input[i] != input[i - 1]) {
            encoded << input[i - 1] << count;
            count = 1; // reset count for the next char
        } else {
            ++count; // same character, increase count
        }
    }

    return encoded.str();
}
