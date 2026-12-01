#include "HashTable.h"
#include "Search.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>
#include <vector>

using namespace std;
using Clock = chrono::steady_clock;

double elapsedMs(Clock::time_point start) {
    return chrono::duration<double, milli>(Clock::now() - start).count();
}

void compareSearches(int n, mt19937& generator) {
    vector<int> sorted(n);
    iota(sorted.begin(), sorted.end(), 0);
    HashTable table;
    for (int key : sorted) table.insert(key, key);

    vector<int> queries;
    uniform_int_distribution<int> pick(0, n - 1);
    for (int i = 0; i < 50000; ++i) {
        int key = pick(generator);
        queries.push_back(key);
        queries.push_back(key + n);
    }
    shuffle(queries.begin(), queries.end(), generator);

    int lowerHits = 0;
    auto start = Clock::now();
    for (int key : queries) {
        if (lowerBoundSearch(sorted, key) != -1) ++lowerHits;
    }
    double lowerTime = elapsedMs(start);

    int binaryHits = 0;
    start = Clock::now();
    for (int key : queries) {
        if (binarySearch(sorted, key) != -1) ++binaryHits;
    }
    double binaryTime = elapsedMs(start);

    int hashHits = 0;
    int value = 0;
    start = Clock::now();
    for (int key : queries) {
        if (table.find(key, value)) ++hashHits;
    }
    double hashTime = elapsedMs(start);
    cout << n << ' ' << lowerTime << ' ' << binaryTime << ' ' << hashTime
         << "  hits: " << lowerHits << '/' << binaryHits << '/' << hashHits << '\n';
}

int main() {
    vector<int> values = {-4, 1, 3, 3, 8};
    cout << "Array: -4 1 3 3 8\n";
    for (int key : {-4, 3, 8, 9}) {
        cout << "Key " << key << ": lower_bound = " << lowerBoundSearch(values, key)
             << ", binary = " << binarySearch(values, key) << '\n';
    }

    HashTable table;
    cout << "Buckets before: " << table.capacity() << '\n';
    table.insert(1, 10);
    table.insert(5, 50);
    table.insert(-3, 30);
    table.insert(9, 90);
    table.insert(5, 55);
    int value = 0;
    cout << "Buckets after: " << table.capacity() << '\n';
    for (int key : {1, 5, -3, 9}) {
        if (table.find(key, value)) cout << key << " -> " << value << '\n';
    }
    table.remove(-3);
    cout << "Key -3 after removal: " << (table.find(-3, value) ? "found" : "missing") << '\n';

    cout << "\n100000 searches, milliseconds\nN LowerBound Binary Hash\n"
         << fixed << setprecision(3);
    mt19937 generator(13);
    for (int n : {1000, 10000, 100000}) compareSearches(n, generator);
}