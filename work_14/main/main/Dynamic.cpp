#include "Dynamic.h"
#include <algorithm>
#include <cmath>
#include <stdexcept>
#include <utility>

using namespace std;
FractionalBag::FractionalBag(vector<Item> items, double capacity)
    : order(std::move(items)), memo(order.size() + 1) {
    if (!isfinite(capacity) || capacity < 0) throw invalid_argument("Invalid capacity");
    for (Item item : order) {
        if (!isfinite(item.weight) || !isfinite(item.value) || item.weight <= 0 || item.value < 0)
            throw invalid_argument("Weights must be positive and values nonnegative");
    }
    stable_sort(order.begin(), order.end(), [](Item a, Item b) {
        return a.value / a.weight > b.value / b.weight;
    });
    memo[0] = {capacity, 0, 0};
}

BagRow FractionalBag::bestPrefix(int count) {
    BagRow& row = memo.at(count);
    if (row.space >= 0) return row;
    BagRow before = bestPrefix(count - 1);
    const Item& current = order[count - 1];
    double taken = current.value > 0 ? min(before.space, current.weight) : 0;
    row = {before.space - taken, before.value + (taken / current.weight) * current.value, taken};
    return row;
}

LcsResult lcs(const vector<string>& x, const vector<string>& y) {
    int m = static_cast<int>(x.size()), n = static_cast<int>(y.size());
    LcsResult result{vector<vector<int>>(m + 1, vector<int>(n + 1)), {}};
    auto& table = result.table;
    for (int i = 1; i <= m; ++i) {
        for (int j = 1; j <= n; ++j) {
            if (x[i - 1] == y[j - 1]) table[i][j] = 1 + table[i - 1][j - 1];
            else table[i][j] = max(table[i - 1][j], table[i][j - 1]);
        }
    }
    while (m > 0 && n > 0) {
        if (x[m - 1] == y[n - 1]) {
            result.sequence.push_back(x[m - 1]);
            --m; --n;
        } else if (table[m - 1][n] >= table[m][n - 1]) --m;
        else --n;
    }
    reverse(result.sequence.begin(), result.sequence.end());
    return result;
}