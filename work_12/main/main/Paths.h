#pragma once
#include <vector>

using Distance = long long;
using Matrix = std::vector<std::vector<Distance>>;
constexpr Distance INF = 1LL << 55;

struct SingleSource {
    std::vector<Distance> distance;
    std::vector<int> parent;
    std::vector<int> pathTo(int target) const;
};

struct AllPairs {
    Matrix distance;
    std::vector<std::vector<int>> next;
    std::vector<int> path(int from, int to) const;
    std::vector<std::vector<int>> closure() const;
};

Matrix emptyGraph(int n);
void addRoad(Matrix& graph, int a, int b, int weight);
SingleSource dijkstra(const Matrix& graph, int start);
AllPairs floydWarshall(const Matrix& graph);