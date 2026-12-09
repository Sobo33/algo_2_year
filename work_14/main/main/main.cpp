#include "Dynamic.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <sstream>
#include <stdexcept>

using namespace std;

vector<string> tokens(const string& line, int mode) {
    vector<string> result;
    if (mode == 1) {
        for (char ch : line) result.emplace_back(1, ch);
    } else {
        istringstream words(line);
        string word;
        while (words >> word) result.push_back(word);
    }
    return result;
}

int main() {
    int count; double capacity;
    cout << "Item count and capacity: ";
    if (!(cin >> count >> capacity) || count < 0) { cout << "Invalid size\n"; return 1; }
    vector<Item> items;
    cout << "Enter weight and value for each item:\n";
    for (int i = 0; i < count; ++i) {
        Item item{0, 0, i};
        if (!(cin >> item.weight >> item.value)) { cout << "Invalid item\n"; return 1; }
        items.push_back(item);
    }
    try {
        FractionalBag bag(items, capacity);
        BagRow best = bag.bestPrefix(count);
        cout << fixed << setprecision(3) << "Prefix Item WeightTaken Fraction SpaceLeft BestValue\n"
             << "0 - 0 0 " << capacity << " 0\n";
        for (int i = 0; i < count; ++i) {
            Item item = bag.item(i);
            BagRow row = bag.bestPrefix(i + 1);
            cout << i + 1 << ' ' << item.id << ' ' << row.taken << ' ' << row.taken / item.weight
                 << ' ' << row.space << ' ' << row.value << '\n';
        }
        cout << "Maximum value: " << best.value << '\n';
    } catch (const invalid_argument& error) { cout << error.what() << '\n'; return 1; }

    int mode;
    cout << "LCS: 1 - characters, 2 - words: ";
    if (!(cin >> mode) || (mode != 1 && mode != 2)) { cout << "Invalid mode\n"; return 1; }
    cin.ignore(numeric_limits<streamsize>::max(), '\n');
    string first, second;
    cout << "First line: "; if (!getline(cin, first)) return 1;
    cout << "Second line: "; if (!getline(cin, second)) return 1;
    auto x = tokens(first, mode), y = tokens(second, mode);
    auto result = lcs(x, y);
    cout << "LCS table (rows: first sequence, columns: second):\n";
    for (const auto& row : result.table) {
        for (int value : row) cout << value << ' ';
        cout << '\n';
    }
    cout << "LCS length: " << result.sequence.size() << "\nLCS: ";
    for (size_t i = 0; i < result.sequence.size(); ++i) {
        if (i && mode == 2) cout << ' ';
        cout << result.sequence[i];
    }
    cout << '\n';
}