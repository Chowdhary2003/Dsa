#include <algorithm>
#include <sstream>
#include <string>
#include <vector>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

#include <iostream>
#include <string>
#include <sstream>
#include <vector>
#include <algorithm>

// Reverse words in a string using clean STL-based approach
string reverseWords(const string& input) {
    istringstream iss(input);
    vector<string> words;
    string word;

    // Extract words from the stream
    while (iss >> word) {
        words.push_back(word);
    }

    // Reverse the order of words
    reverse(words.begin(), words.end());

    // Join words back into a single string
    std::ostringstream oss;
    for (size_t i = 0; i < words.size(); ++i) {
        if (i > 0) oss << ' ';
        oss << words[i];
    }

    return oss.str();
}
