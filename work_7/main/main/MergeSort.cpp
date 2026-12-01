#include "MergeSort.h"

using namespace std;

static void mergeRanges(vector<int>& values, vector<int>& buffer, int first, int middle, int end) {
    int left = first;
    int right = middle;
    int next = first;
    while (left < middle && right < end) {
        if (values[left] <= values[right]) buffer[next++] = values[left++];
        else buffer[next++] = values[right++];
    }
    while (left < middle) buffer[next++] = values[left++];
    while (right < end) buffer[next++] = values[right++];
    for (int i = first; i < end; ++i) values[i] = buffer[i];
}

static void sortRange(vector<int>& values, vector<int>& buffer, int first, int end) {
    if (end - first < 2) return;
    int middle = first + (end - first) / 2;
    sortRange(values, buffer, first, middle);
    sortRange(values, buffer, middle, end);
    mergeRanges(values, buffer, first, middle, end);
}

void mergeSort(vector<int>& values) {
    vector<int> buffer(values.size());
    sortRange(values, buffer, 0, static_cast<int>(values.size()));
}

static int runEnd(const vector<int>& values, int first) {
    int end = first + 1;
    while (end < static_cast<int>(values.size()) && values[end - 1] <= values[end]) ++end;
    return end;
}

void naturalMergeSort(vector<int>& values) {
    int size = static_cast<int>(values.size());
    vector<int> buffer(size);
    bool merged = true;
    while (merged) {
        merged = false;
        int first = 0;
        while (first < size) {
            int middle = runEnd(values, first);
            if (middle == size) break;
            int end = runEnd(values, middle);
            mergeRanges(values, buffer, first, middle, end);
            merged = true;
            first = end;
        }
    }
}
