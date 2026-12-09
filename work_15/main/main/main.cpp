#include "Kmp.h"
#include <algorithm>
#include <iostream>
#include <list>
#include <sstream>

using namespace std;

bool readList(list<int>& values) {
    string line;
    if (!getline(cin, line)) return false;
    istringstream input(line);
    string token;
    while (input >> token) {
        istringstream number(token);
        int value; char extra;
        if (!(number >> value) || (number >> extra)) return false;
        values.push_back(value);
    }
    return is_sorted(values.begin(), values.end());
}

int main() {
    string text, pattern;
    cout << "Text: "; if (!getline(cin, text)) return 1;
    cout << "Pattern: "; if (!getline(cin, pattern)) return 1;
    cout << "Prefix function:";
    for (int value : prefixFunction(pattern)) cout << ' ' << value;
    auto matches = kmp(text, pattern);
    cout << "\nMatch positions (zero-based):";
    if (matches.positions.empty()) cout << " none";
    for (int pos : matches.positions) cout << ' ' << pos;
    cout << "\nLongest pattern suffix found in text: [" << longestPatternSuffix(text, pattern)
         << "]\nText ending matching a pattern prefix: [" << pattern.substr(0, matches.atEnd) << "]\n";

    list<int> first, second;
    cout << "Two sorted integer lists, one per line (empty line is an empty list):\n";
    if (!readList(first) || !readList(second)) { cout << "Expected sorted integers\n"; return 1; }
    first.merge(second);
    cout << "Merged:";
    for (int value : first) cout << ' ' << value;
    cout << '\n';
}