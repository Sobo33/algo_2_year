#include "AvlTree.h"
#include "PlainBst.h"
#include "RadixTree.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <numeric>
#include <random>

using namespace std;
using Clock = chrono::steady_clock;

double elapsedMs(Clock::time_point start) {
    return chrono::duration<double, milli>(Clock::now() - start).count();
}

void compareTrees(const char* order, const vector<int>& keys, const vector<int>& queries) {
    PlainBst bst;
    auto start = Clock::now();
    for (int key : keys) bst.insert(key);
    double bstInsert = elapsedMs(start);

    AvlTree avl;
    start = Clock::now();
    for (int key : keys) avl.insert(key);
    double avlInsert = elapsedMs(start);

    int bstHits = 0;
    start = Clock::now();
    for (int key : queries) {
        if (bst.search(key)) ++bstHits;
    }
    double bstSearch = elapsedMs(start);

    int avlHits = 0;
    start = Clock::now();
    for (int key : queries) {
        if (avl.search(key)) ++avlHits;
    }
    double avlSearch = elapsedMs(start);
    cout << keys.size() << ' ' << order << ' ' << bstInsert << ' ' << avlInsert
         << ' ' << bstSearch << ' ' << avlSearch << "  hits: " << bstHits << '/' << avlHits << '\n';
}

int main() {
    AvlTree first;
    for (int key : {30, 20, 10, 25}) first.insert(key);
    AvlTree second;
    for (int key : {20, 35, 40}) second.insert(key);
    first.merge(second);
    cout << "Merged AVL (right branches above the root):\n";
    first.print();
    cout << boolalpha << "Contains 20: " << first.search(20) << '\n';
    first.remove(20);
    cout << "After removing 20:\n";
    first.print();
    cout << "Contains 20: " << first.search(20) << '\n';

    RadixTree words;
    for (const char* word : {"cart", "car", "carbon", "dog", "dove"}) words.insert(word);
    cout << "\nRadix edges (* ends a word):\n";
    words.print();
    cout << "Contains car: " << words.search("car") << "\nContains ca: " << words.search("ca") << '\n';
    for (const char* prefix : {"ca", "do", "z"}) {
        cout << "Words with prefix " << prefix << ':';
        auto matches = words.withPrefix(prefix);
        if (matches.empty()) cout << " none";
        for (const string& word : matches) cout << ' ' << word;
        cout << '\n';
    }

    cout << "\nMilliseconds for N insertions and N searches\n"
         << "N Order BST-insert AVL-insert BST-search AVL-search\n" << fixed << setprecision(3);
    mt19937 generator(13);
    for (int n : {1000, 5000, 10000}) {
        vector<int> sorted(n);
        iota(sorted.begin(), sorted.end(), 0);
        vector<int> random = sorted;
        shuffle(random.begin(), random.end(), generator);
        compareTrees("random", random, random);
        compareTrees("sorted", sorted, random);
    }
}