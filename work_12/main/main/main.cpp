#include "Paths.h"
#include <chrono>
#include <iomanip>
#include <iostream>
#include <random>
#include <stdexcept>

using namespace std;
using Clock = chrono::steady_clock;

Matrix randomGraph(int n, mt19937& random) {
    Matrix graph = emptyGraph(n);
    uniform_int_distribution<int> weight(1, 30), chance(0, 9);
    for (int i = 0; i < n; ++i)
        for (int j = i + 1; j < n; ++j)
            if (j == i + 1 || chance(random) == 0) addRoad(graph, i, j, weight(random));
    return graph;
}

void showPath(const char* label, const vector<int>& path) {
    cout << label;
    if (path.empty()) cout << " unreachable";
    for (int v : path) cout << ' ' << v;
    cout << '\n';
}

void compareTimes(int n, mt19937& random) {
    Matrix graph = randomGraph(n, random);
    double oneTime = 0, allTime = 0;
    for (int repeat = 0; repeat < 10; ++repeat) {
        auto start = Clock::now();
        auto one = dijkstra(graph, 0);
        oneTime += chrono::duration<double, micro>(Clock::now() - start).count();
        start = Clock::now();
        auto all = floydWarshall(graph);
        allTime += chrono::duration<double, micro>(Clock::now() - start).count();
        if (one.distance != all.distance[0]) throw logic_error("Distances disagree");
    }
    cout << n << ' ' << oneTime / 10 << ' ' << allTime / 10 << '\n';
}

int main() {
    Matrix example = emptyGraph(5);
    addRoad(example, 0, 1, 4); addRoad(example, 1, 2, 2);
    addRoad(example, 0, 2, 9); addRoad(example, 2, 3, 1);
    auto one = dijkstra(example, 0);
    auto all = floydWarshall(example);
    cout << "Distance 0 to 3: " << one.distance[3] << '\n';
    showPath("Dijkstra:", one.pathTo(3));
    showPath("Floyd:", all.path(0, 3));
    showPath("Path to 4:", all.path(0, 4));
    cout << "Reachability (including each vertex itself):\n";
    for (const auto& row : all.closure()) {
        for (int value : row) cout << value << ' ';
        cout << '\n';
    }

    mt19937 random(13);
    Matrix graph = randomGraph(20, random);
    int start = uniform_int_distribution<int>(0, 19)(random);
    one = dijkstra(graph, start);
    all = floydWarshall(graph);
    cout << "20 vertices, start " << start << "\nVertex Dijkstra Floyd\n";
    for (int v = 0; v < 20; ++v)
        cout << v << ' ' << one.distance[v] << ' ' << all.distance[start][v] << '\n';
    if (one.distance != all.distance[start]) return 1;

    Matrix large = randomGraph(1000, random);
    cout << "1000 vertices, distance 0 to 999: " << dijkstra(large, 0).distance[999] << '\n';
    cout << "Mean microseconds (10 runs)\nV Dijkstra Floyd\n" << fixed << setprecision(2);
    for (int n : {10, 20, 50, 100}) compareTimes(n, random);
}