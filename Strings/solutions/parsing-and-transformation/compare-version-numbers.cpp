#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

int compareVersion(const string& version1, const string& version2) {
    size_t i = 0, j = 0;

    while (i < version1.size() || j < version2.size()) {
        size_t end1 = i, end2 = j;
        while (end1 < version1.size() && version1[end1] != '.') ++end1;
        while (end2 < version2.size() && version2[end2] != '.') ++end2;

        size_t start1 = i, start2 = j;
        while (start1 < end1 && version1[start1] == '0') ++start1;
        while (start2 < end2 && version2[start2] == '0') ++start2;

        const size_t len1 = end1 - start1;
        const size_t len2 = end2 - start2;
        if (len1 < len2) return -1;
        if (len1 > len2) return 1;

        const int cmp = version1.compare(start1, len1, version2, start2, len2);
        if (cmp < 0) return -1;
        if (cmp > 0) return 1;

        i = end1 < version1.size() ? end1 + 1 : version1.size();
        j = end2 < version2.size() ? end2 + 1 : version2.size();
    }
    return 0;
}
