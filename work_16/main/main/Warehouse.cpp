#include "Warehouse.h"
#include "TextFile.h"
#include <iomanip>
#include <iostream>
#include <limits>
#include <utility>

using namespace std;

Movement::Movement(string id, int qty) : amount(qty), sku(std::move(id)) {
    if (amount <= 0) throw invalid_argument("Quantity must be positive");
}

int Receipt::stockAfter(int before) const {
    if (amount > numeric_limits<int>::max() - before) throw overflow_error("Stock too large");
    return before + amount;
}

int Shipment::stockAfter(int before) const {
    if (amount > before) throw invalid_argument("Insufficient stock");
    return before - amount;
}

unique_ptr<Movement> Movement::create(char type, const string& id, int qty) {
    if (type == 'R') return make_unique<Receipt>(id, qty);
    if (type == 'S') return make_unique<Shipment>(id, qty);
    throw invalid_argument("Unknown movement type");
}

void Warehouse::add(const string& id, const string& name) {
    if (id.find_first_not_of(" \t") == string::npos || name.find_first_not_of(" \t") == string::npos)
        throw invalid_argument("SKU and name are required");
    if (!goods.emplace(id, Product{name}).second) throw invalid_argument("Duplicate SKU");
}

void Warehouse::post(char type, const string& id, int amount) {
    auto product = goods.find(id);
    if (product == goods.end()) throw invalid_argument("Unknown SKU");
    auto movement = Movement::create(type, id, amount);
    int after = movement->stockAfter(product->second.stock);
    history.push_back(std::move(movement));
    product->second.stock = after;
}

void Warehouse::printStock() const {
    if (goods.empty()) cout << "No products\n";
    for (const auto& [id, p] : goods) cout << id << " | " << p.name << " | stock " << p.stock << '\n';
}

void Warehouse::printHistory() const {
    if (history.empty()) cout << "No movements\n";
    for (const auto& m : history)
        cout << (m->type() == 'R' ? "Receipt " : "Shipment ") << m->sku << ' ' << m->quantity() << '\n';
}

void Warehouse::save(const string& file) const {
    ostringstream out;
    out << "WAREHOUSE1 " << goods.size() << ' ' << history.size() << '\n';
    for (const auto& [id, p] : goods) out << quoted(id) << ' ' << quoted(p.name) << '\n';
    for (const auto& m : history) out << m->type() << ' ' << quoted(m->sku) << ' ' << m->quantity() << '\n';
    saveText(file, out.str());
}

void Warehouse::load(const string& file) {
    ifstream input(file);
    if (!input) throw runtime_error("Cannot open warehouse file");
    istringstream header(nextLine(input));
    string format; int products, movements;
    if (!(header >> format >> products >> movements) || format != "WAREHOUSE1" || products < 0 || movements < 0)
        throw runtime_error("Invalid warehouse header");
    endOfRecord(header);
    Warehouse loaded;
    for (int i = 0; i < products; ++i) {
        istringstream row(nextLine(input));
        string id, name;
        row >> quoted(id) >> quoted(name);
        endOfRecord(row);
        loaded.add(id, name);
    }
    for (int i = 0; i < movements; ++i) {
        istringstream row(nextLine(input));
        char type; string id; int quantity;
        row >> type >> quoted(id) >> quantity;
        endOfRecord(row);
        loaded.post(type, id, quantity);
    }
    input >> ws;
    if (input.bad() || !input.eof()) throw runtime_error("Unexpected warehouse data");
    goods.swap(loaded.goods);
    history.swap(loaded.history);
}
