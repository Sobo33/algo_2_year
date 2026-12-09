#include "Mst.h"
#include <algorithm>
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>
#include <string>

using namespace std;
using Clock = chrono::steady_clock;

double micros(Clock::time_point start) {
    return chrono::duration<double, micro>(Clock::now() - start).count();
}

void compare(int n, bool dense, mt19937& random) {
    vector<Road> roads;
    uniform_int_distribution<int> price(1, 99), chance(0, n - 1);
    for (int a = 0; a < n; ++a)
        for (int b = a + 1; b < n; ++b)
            if (b == a + 1 || chance(random) < (dense ? n / 2 : 3))
                roads.push_back({a, b, price(random)});
    auto start = Clock::now();
    Forest p = prim(n, roads);
    double t1 = micros(start);
    start = Clock::now();
    Forest k = kruskal(n, roads, false);
    double t2 = micros(start);
    start = Clock::now();
    Forest d = kruskal(n, roads, true);
    double t3 = micros(start);
    if (p.cost != k.cost || k.cost != d.cost) throw logic_error("Costs disagree");
    cout << n << ' ' << (dense ? "dense" : "sparse") << ' ' << roads.size() << ' '
         << t1 << ' ' << t2 << ' ' << t3 << ' ' << p.cost << '\n';
}

int main() {
    int n, m;
    cout << "Number of cities and roads: ";
    if (!(cin >> n >> m) || n < 1 || m < 0) { cout << "Invalid size\n"; return 1; }
    vector<string> names;
    cout << "Enter unique city names (one word each):\n";
    for (int i = 0; i < n; ++i) {
        string name;
        if (!(cin >> name) || find(names.begin(), names.end(), name) != names.end()) {
            cout << "Invalid or duplicate city\n"; return 1;
        }
        names.push_back(name);
    }
    vector<Road> roads;
    cout << "Roads: first city, second city, cost\n";
    for (int i = 0; i < m; ++i) {
        string a, b; int cost;
        if (!(cin >> a >> b >> cost)) return 1;
        auto from = find(names.begin(), names.end(), a), to = find(names.begin(), names.end(), b);
        if (from == names.end() || to == names.end()) { cout << "Unknown city\n"; return 1; }
        roads.push_back({static_cast<int>(from - names.begin()), static_cast<int>(to - names.begin()), cost});
    }
    Forest forest = kruskal(n, roads, false);
    auto groups = components(n, forest);
    cout << (groups.size() == 1 ? "Minimum network cost: " : "Disconnected, minimum forest cost: ")
         << forest.cost << '\n';
    for (Road e : forest.roads) cout << names[e.from] << '-' << names[e.to] << ' ' << e.cost << '\n';
    for (const auto& group : groups) {
        cout << "Component:";
        for (int city : group) cout << ' ' << names[city];
        cout << '\n';
    }
    if (prim(n, roads).cost != forest.cost) return 1;
    cout << "V Density E Prim_us Kruskal_us DSU_us Cost\n" << fixed << setprecision(2);
    mt19937 random(13);
    for (int size : {50, 200, 500}) {
        compare(size, false, random);
        compare(size, true, random);
    }
}
