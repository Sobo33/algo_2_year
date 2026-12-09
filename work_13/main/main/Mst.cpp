#include "Mst.h"
#include <algorithm>
#include <limits>
#include <numeric>

using namespace std;

class Dsu {
    vector<int> parent, size;
public:
    explicit Dsu(int n) : parent(n), size(n, 1) { iota(parent.begin(), parent.end(), 0); }
    int find(int v) {
        if (parent[v] != v) parent[v] = find(parent[v]);
        return parent[v];
    }
    bool unite(int a, int b) {
        a = find(a); b = find(b);
        if (a == b) return false;
        if (size[a] < size[b]) swap(a, b);
        parent[b] = a;
        size[a] += size[b];
        return true;
    }
};

Forest prim(int n, const vector<Road>& roads) {
    const long long absent = numeric_limits<long long>::max();
    vector<vector<long long>> weight(n, vector<long long>(n, absent));
    for (Road e : roads) {
        weight[e.from][e.to] = min(weight[e.from][e.to], static_cast<long long>(e.cost));
        weight[e.to][e.from] = weight[e.from][e.to];
    }
    Forest result;
    vector<bool> used(n);
    vector<long long> best(n, absent);
    vector<int> parent(n, -1);
    for (int pass = 0; pass < n; ++pass) {
        int v = -1;
        for (int u = 0; u < n; ++u)
            if (!used[u] && (v == -1 || best[u] < best[v])) v = u;
        used[v] = true;
        if (parent[v] != -1) {
            result.roads.push_back({parent[v], v, static_cast<int>(best[v])});
            result.cost += best[v];
        }
        for (int u = 0; u < n; ++u) {
            if (!used[u] && weight[v][u] < best[u]) {
                best[u] = weight[v][u];
                parent[u] = v;
            }
        }
    }
    return result;
}

Forest kruskal(int n, vector<Road> roads, bool useDsu) {
    sort(roads.begin(), roads.end(), [](Road a, Road b) { return a.cost < b.cost; });
    Forest forest;
    vector<int> group(n);
    iota(group.begin(), group.end(), 0);
    Dsu sets(n);
    for (Road e : roads) {
        if (useDsu) {
            if (!sets.unite(e.from, e.to)) continue;
        } else {
            int oldGroup = group[e.to], newGroup = group[e.from];
            if (oldGroup == newGroup) continue;
            for (int& id : group) if (id == oldGroup) id = newGroup;
        }
        forest.roads.push_back(e);
        forest.cost += e.cost;
    }
    return forest;
}

vector<vector<int>> components(int n, const Forest& forest) {
    Dsu sets(n);
    for (Road e : forest.roads) sets.unite(e.from, e.to);
    vector<vector<int>> groups(n);
    for (int v = 0; v < n; ++v) groups[sets.find(v)].push_back(v);
    vector<vector<int>> result;
    for (const auto& group : groups) if (!group.empty()) result.push_back(group);
    return result;
}
