#include <algorithm>
#include <string>

using namespace std;

// C++17 solution snippet. See the paired problem note for assumptions and complexity.

/*

Time Complexity: O(n) 
Space Complexity: O(1)

*/
int maxDepth(const string& s) {
    int ans = 0;
    int opened = 0;

    for (const char c : s)
      if (c == '(')
        ans = max(ans, ++opened);
      else if (c == ')')
        --opened;

    return ans;
  }
