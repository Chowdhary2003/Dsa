#include <algorithm>
#include <array>
#include <vector>

// Assumes every task is an uppercase English letter ('A' through 'Z')
// and cooldown is non-negative.
int leastInterval(const std::vector<char>& tasks, int cooldown) {
    if (tasks.empty()) {
        return 0;
    }

    std::array<int, 26> frequency{};
    for (char task : tasks) {
        ++frequency[task - 'A'];
    }

    const int maxFrequency =
        *std::max_element(frequency.begin(), frequency.end());
    const int countAtMax =
        static_cast<int>(std::count(frequency.begin(), frequency.end(), maxFrequency));

    const int frameLength = (maxFrequency - 1) * (cooldown + 1) + countAtMax;
    return std::max(static_cast<int>(tasks.size()), frameLength);
}

#ifdef RUN_EXAMPLE
#include <cassert>

int main() {
    assert(leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 2) == 8);
    assert(leastInterval({'A', 'C', 'A', 'B', 'D', 'B'}, 1) == 6);
    assert(leastInterval({'A', 'A', 'A', 'B', 'B', 'B'}, 3) == 10);
    assert(leastInterval({}, 3) == 0);
    assert(leastInterval({'A'}, 0) == 1);
}
#endif
