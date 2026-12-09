#pragma once
#include <string>
#include <vector>

struct Item { double weight, value; int id; };
struct BagRow {
    double space = -1;
    double value = 0;
    double taken = 0;
};
class FractionalBag {
    std::vector<Item> order;
    std::vector<BagRow> memo;

public:
    FractionalBag(std::vector<Item> items, double capacity);
    const Item& item(int position) const { return order.at(position); }
    BagRow bestPrefix(int count);
};

struct LcsResult {
    std::vector<std::vector<int>> table;
    std::vector<std::string> sequence;
};

LcsResult lcs(const std::vector<std::string>& x, const std::vector<std::string>& y);