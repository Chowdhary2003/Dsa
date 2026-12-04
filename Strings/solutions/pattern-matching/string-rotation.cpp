#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

bool canBeShifted(const string& s, const string& goal) {
    // Check if the strings have the same length
    if (s.length() != goal.length()) {
        return false;
    }

    // Concatenate s with itself and check if goal is a substring
    return (s + s).find(goal) != string::npos;
}
