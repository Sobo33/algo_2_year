#include "MergeSort.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;

double timeSort(const vector<int>& input, void sortValues(vector<int>&)) {
    double total = 0;
    for (int repeat = 0; repeat < 5; ++repeat) {
        vector<int> values = input;
        auto start = chrono::steady_clock::now();
        sortValues(values);
        total += chrono::duration<double, micro>(chrono::steady_clock::now() - start).count();
        if (!is_sorted(values.begin(), values.end())) cout << "Sorting error\n";
    }
    return total / 5;
}

void compare(const char* order, const vector<int>& values) {
    cout << values.size() << ' ' << order << ' ' << timeSort(values, mergeSort)
         << ' ' << timeSort(values, naturalMergeSort) << '\n';
}

int main() {
    vector<int> values = {2, 5, 8, 1, 3, 7, 0, 4, 6};
    cout << "Input:";
    for (int value : values) cout << ' ' << value;
    naturalMergeSort(values);
    cout << "\nNatural merge sort:";
    for (int value : values) cout << ' ' << value;
    cout << "\n\nMean time in microseconds (5 runs)\n"
         << "N Order Merge NaturalMerge\n" << fixed << setprecision(2);

    mt19937 generator(13);
    for (int n : {1000, 5000, 10000}) {
        vector<int> data(n);
        iota(data.begin(), data.end(), 0);
        compare("sorted", data);
        for (int i = 0; i + 1 < n; i += 100) swap(data[i], data[i + 1]);
        compare("almost-sorted", data);
        iota(data.rbegin(), data.rend(), 0);
        compare("reverse", data);
        shuffle(data.begin(), data.end(), generator);
        compare("random", data);
    }
}
