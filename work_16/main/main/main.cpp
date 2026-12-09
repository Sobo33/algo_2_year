#include "Console.h"
#include "Warehouse.h"
#include <limits>

using namespace std;

int main() {
    Warehouse warehouse;
    for (;;) {
        try {
            cout << "\n1 Add product  2 Receive  3 Ship  4 Stock  5 History  6 Save  7 Load  0 Exit\n";
            int choice = readNumber("Choice: ", 0, 7);
            if (choice == 0) return 0;
            if (choice == 1) {
                string id = readText("SKU: ");
                warehouse.add(id, readText("Name: "));
                cout << "Product added\n";
            } else if (choice == 2 || choice == 3) {
                string id = readText("SKU: ");
                int qty = readNumber("Quantity: ", 1, numeric_limits<int>::max());
                warehouse.post(choice == 2 ? 'R' : 'S', id, qty);
                cout << "Movement recorded\n";
            } else if (choice == 4) warehouse.printStock();
            else if (choice == 5) warehouse.printHistory();
            else if (choice == 6) { warehouse.save(readText("File: ")); cout << "Saved\n"; }
            else { warehouse.load(readText("File: ")); cout << "Loaded\n"; }
        } catch (const exception& error) {
            if (!cin) return 0;
            cout << "Error: " << error.what() << '\n';
        }
    }
}
