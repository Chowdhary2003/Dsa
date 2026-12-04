#include <algorithm>
#include <random>
#include <stdexcept>
#include <vector>

// Returns the value at a zero-based ascending sorted index without sorting
// the entire vector. The three-way partition handles duplicates efficiently.
int quickSelect(std::vector<int>& values, int targetIndex) {
    if (targetIndex < 0 || targetIndex >= static_cast<int>(values.size())) {
        throw std::out_of_range("target index is outside the array");
    }

    static thread_local std::mt19937 generator(std::random_device{}());

    int left = 0;
    int right = static_cast<int>(values.size()) - 1;

    while (left <= right) {
        std::uniform_int_distribution<int> choosePivot(left, right);
        const int pivot = values[choosePivot(generator)];

        // Dutch-national-flag partition:
        // [left, less) < pivot; [less, greater] == pivot; (greater, right] > pivot.
        int less = left;
        int current = left;
        int greater = right;

        while (current <= greater) {
            if (values[current] < pivot) {
                std::swap(values[less], values[current]);
                ++less;
                ++current;
            } else if (values[current] > pivot) {
                std::swap(values[current], values[greater]);
                --greater;
            } else {
                ++current;
            }
        }

        if (targetIndex < less) {
            right = less - 1;
        } else if (targetIndex > greater) {
            left = greater + 1;
        } else {
            return pivot;
        }
    }

    throw std::logic_error("quickSelect ended without selecting a value");
}

// k is one-based. Both helpers modify the input vector by partitioning it.
int kthSmallest(std::vector<int>& values, int k) {
    if (k < 1 || k > static_cast<int>(values.size())) {
        throw std::out_of_range("k must be between 1 and n");
    }
    return quickSelect(values, k - 1);
}

int kthLargest(std::vector<int>& values, int k) {
    if (k < 1 || k > static_cast<int>(values.size())) {
        throw std::out_of_range("k must be between 1 and n");
    }
    return quickSelect(values, static_cast<int>(values.size()) - k);
}

#ifdef RUN_EXAMPLE
#include <cassert>

int main() {
    std::vector<int> values{3, 2, 1, 5, 6, 4};
    assert(kthLargest(values, 2) == 5);

    std::vector<int> duplicates{3, 2, 3, 1, 2, 4, 5, 5, 6};
    assert(kthLargest(duplicates, 4) == 4);

    std::vector<int> withDuplicates{4, 1, 2, 2, 3};
    assert(kthSmallest(withDuplicates, 3) == 2);

    std::vector<int> allEqual{7, 7, 7, 7};
    assert(kthLargest(allEqual, 4) == 7);
}
#endif
