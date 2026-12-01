#include "Recursion.h"
#include "Sorts.h"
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

void compareSorts(const char* order, const vector<int>& values) {
    cout << values.size() << ' ' << order << ' ' << timeSort(values, bubbleSort)
         << ' ' << timeSort(values, insertionSort) << ' ' << timeSort(values, selectionSort)
         << ' ' << timeSort(values, recursiveSelectionSort) << '\n';
}

int main() {
    const int matrix[2][2] = {{3, 4}, {2, 5}};
    cout << "5! = " << factorial(5) << "\nF(8) = " << fibonacci(8)
         << "\nDeterminant [[3,4],[2,5]] = " << determinant(matrix) << '\n';
    int moves = hanoi(3, 'A', 'C', 'B');
    cout << "Hanoi moves: " << moves << '\n';

    vector<int> example = {7, 2, 5, 2, -1};
    recursiveSelectionSort(example);
    cout << "Sorted example:";
    for (int value : example) cout << ' ' << value;
    cout << "\n\nMean time in microseconds (5 runs)\n"
         << "N Order Bubble Insertion Selection RecursiveSelection\n" << fixed << setprecision(2);
    mt19937 generator(13);
    for (int n : {100, 500, 1000}) {
        vector<int> values(n);
        iota(values.begin(), values.end(), 0);
        compareSorts("sorted", values);
        reverse(values.begin(), values.end());
        compareSorts("reverse", values);
        shuffle(values.begin(), values.end(), generator);
        compareSorts("random", values);
    }
}
