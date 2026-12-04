# Assign Cookies

> **Pattern:** Two pointers after sorting

## Problem / source context

Assume you are an awesome parent and want to give your children some cookies. But, you should give each child at most one cookie.

Each child i has a greed factor g[i], which is the minimum size of a cookie that the child will be content with; and each cookie j has a size s[j]. If s[j] >= g[i], we can assign the cookie j to the child i, and the child i will be content. Your goal is to maximize the number of your content children and output the maximum number.

## Core idea

Sort children by greed and cookies by size. Give the smallest cookie that satisfies the least-greedy remaining child; discard any cookie that is too small.

## Greedy choice and correctness

Giving a child a larger cookie when a smaller sufficient cookie exists cannot help satisfy more children. Matching the least-greedy child to the smallest sufficient cookie preserves larger cookies for children with higher requirements.

## Complexity

Time O(n log n + m log m); auxiliary space depends on the standard-library sort implementation (typically O(log n + log m) stack).

## Pitfalls and assumptions

The implementation sorts both input vectors in place. Use copies or pass by value if callers must retain original order. Each child and each cookie is used at most once.

## C++17 implementation

```cpp
#include <algorithm>
#include <vector>

// Sorts g and s in place.
int findContentChildren(std::vector<int>& g, std::vector<int>& s) {
    std::sort(g.begin(), g.end());
    std::sort(s.begin(), s.end());

    std::size_t child = 0;
    std::size_t cookie = 0;

    while (child < g.size() && cookie < s.size()) {
        if (s[cookie] >= g[child]) {
            ++child; // This child receives the current cookie.
        }
        ++cookie; // Every cookie can be used at most once.
    }

    return static_cast<int>(child);
}
```

## Original examples

```
Input: g = [1,2,3], s = [1,1]
Output: 1
Explanation: You have 3 children and 2 cookies. The greed factors of 3 children are 1, 2, 3. 
And even though you have 2 cookies, since their size is both 1, you could only make the child whose greed factor is 1 content.
You need to output 1.
```

```
Input: g = [1,2], s = [1,2,3]
Output: 2
Explanation: You have 2 children and 3 cookies. The greed factors of 2 children are 1, 2. 
You have 3 cookies and their sizes are big enough to gratify all of the children, 
You need to output 2.
```

## Edge cases to rehearse

No children; no cookies; all cookies too small; extra cookies; duplicate greed values; exact-size matches.

## Active recall

- Why process the least-greedy child first? What do you do when the current cookie is too small?
- State the invariant before looking at the code.
- Re-implement the solution from memory, then compare complexity and boundary conditions.

## Revision status

- [ ] Understand the pattern without reading the code
- [ ] Reconstruct the implementation from memory
- [ ] Explain the correctness argument
- [ ] Test the edge cases above
- [ ] Revisit after 1, 3, 7, 14, and 30 days
