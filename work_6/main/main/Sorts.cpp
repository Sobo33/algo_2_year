#include "Sorts.h"
#include <utility>

void bubbleSort(std::vector<int>& values) {
    for (int end = static_cast<int>(values.size()) - 1; end > 0; --end) {
        bool swapped = false;
        for (int i = 0; i < end; ++i) {
            if (values[i] > values[i + 1]) {
                std::swap(values[i], values[i + 1]);
                swapped = true;
            }
        }
        if (!swapped) break;
    }
}

void insertionSort(std::vector<int>& values) {
    for (int i = 1; i < static_cast<int>(values.size()); ++i) {
        int key = values[i];
        int j = i;
        while (j > 0 && values[j - 1] > key) {
            values[j] = values[j - 1];
            --j;
        }
        values[j] = key;
    }
}

static void selectMinimum(std::vector<int>& values, int first) {
    int smallest = first;
    for (int i = first + 1; i < static_cast<int>(values.size()); ++i) {
        if (values[i] < values[smallest]) smallest = i;
    }
    if (smallest != first) std::swap(values[first], values[smallest]);
}

void selectionSort(std::vector<int>& values) {
    for (int first = 0; first + 1 < static_cast<int>(values.size()); ++first) {
        selectMinimum(values, first);
    }
}

static void selectRest(std::vector<int>& values, int first) {
    if (first + 1 >= static_cast<int>(values.size())) return;
    selectMinimum(values, first);
    selectRest(values, first + 1);
}

void recursiveSelectionSort(std::vector<int>& values) {
    selectRest(values, 0);
}
