#pragma once
#include <vector>

struct Road { int from, to, cost; };
struct Forest {
    std::vector<Road> roads;
    long long cost = 0;
};

Forest prim(int cities, const std::vector<Road>& roads);
Forest kruskal(int cities, std::vector<Road> roads, bool useDsu);
std::vector<std::vector<int>> components(int cities, const Forest& forest);
