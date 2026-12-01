#include "Search.h"
#include <algorithm>

int lowerBoundSearch(const std::vector<int>& values, int key) {
    auto position = std::lower_bound(values.begin(), values.end(), key);
    if (position == values.end() || *position != key) return -1;
    return static_cast<int>(position - values.begin());
}

int binarySearch(const std::vector<int>& values, int key) {
    int left = 0;
    int right = static_cast<int>(values.size());
    while (left < right) {
        int middle = left + (right - left) / 2;
        if (values[middle] < key) left = middle + 1;
        else right = middle;
    }
    if (left < static_cast<int>(values.size()) && values[left] == key) return left;
    return -1;
}