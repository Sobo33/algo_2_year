#include "Graph.h"
#include <algorithm>
#include <iostream>
#include <queue>
#include <set>
#include <stack>

using namespace std;

Graph::Graph(int size) : neighbors(max(size, 0)) {}

bool Graph::valid(int v) const {
    return v >= 0 && v < static_cast<int>(neighbors.size());
}

bool Graph::addEdge(int a, int b) {
    if (!valid(a) || !valid(b)) return false;
    neighbors[a].push_back(b);
    neighbors[b].push_back(a);
    return true;
}

bool Graph::removeEdge(int a, int b) {
    if (!valid(a) || !valid(b)) return false;
    auto it = find(neighbors[a].begin(), neighbors[a].end(), b);
    if (it == neighbors[a].end()) return false;
    neighbors[a].erase(it);
    auto reverseEdge = find(neighbors[b].begin(), neighbors[b].end(), a);
    neighbors[b].erase(reverseEdge);
    return true;
}

void Graph::print() const {
    for (int v = 0; valid(v); ++v) {
        cout << v << ":";
        for (int u : neighbors[v]) cout << ' ' << u;
        cout << '\n';
    }
}

void Graph::visit(int v, vector<bool>& seen, vector<int>& order) const {
    seen[v] = true;
    order.push_back(v);
    for (int u : neighbors[v]) {
        if (!seen[u]) visit(u, seen, order);
    }
}

vector<int> Graph::dfs(int start) const {
    vector<int> order;
    vector<bool> seen(neighbors.size());
    if (valid(start)) visit(start, seen, order);
    return order;
}

vector<int> Graph::iterativeDfs(int start) const {
    vector<int> order;
    if (!valid(start)) return order;
    vector<bool> seen(neighbors.size());
    stack<int> pending;
    pending.push(start);
    while (!pending.empty()) {
        int v = pending.top();
        pending.pop();
        if (seen[v]) continue;
        seen[v] = true;
        order.push_back(v);
        for (auto it = neighbors[v].rbegin(); it != neighbors[v].rend(); ++it) {
            if (!seen[*it]) pending.push(*it);
        }
    }
    return order;
}

vector<int> Graph::breadthFirst(int start, vector<int>& parent) const {
    vector<int> order;
    if (!valid(start)) return order;
    queue<int> pending;
    pending.push(start);
    parent[start] = start;
    while (!pending.empty()) {
        int v = pending.front();
        pending.pop();
        order.push_back(v);
        for (int u : neighbors[v]) {
            if (parent[u] != -1) continue;
            parent[u] = v;
            pending.push(u);
        }
    }
    return order;
}

vector<int> Graph::bfs(int start) const {
    vector<int> parent(neighbors.size(), -1);
    return breadthFirst(start, parent);
}

vector<vector<int>> Graph::components() const {
    vector<vector<int>> groups;
    vector<bool> seen(neighbors.size());
    for (int v = 0; valid(v); ++v) {
        if (!seen[v]) {
            groups.emplace_back();
            visit(v, seen, groups.back());
        }
    }
    return groups;
}

vector<int> Graph::shortestPath(int from, int to) const {
    if (!valid(from) || !valid(to)) return {};
    vector<int> parent(neighbors.size(), -1);
    breadthFirst(from, parent);
    if (parent[to] == -1) return {};
    vector<int> path;
    for (int v = to; v != from; v = parent[v]) path.push_back(v);
    path.push_back(from);
    reverse(path.begin(), path.end());
    return path;
}

vector<int> Graph::eulerPath() const {
    if (neighbors.empty()) return {};
    vector<multiset<int>> edges;
    vector<int> odd;
    size_t ends = 0;
    int start = 0;
    for (int v = 0; valid(v); ++v) {
        edges.emplace_back(neighbors[v].begin(), neighbors[v].end());
        ends += neighbors[v].size();
        if (!neighbors[v].empty()) start = v;
        if (neighbors[v].size() % 2 == 1) odd.push_back(v);
    }
    if (odd.size() != 0 && odd.size() != 2) return {};
    if (!odd.empty()) start = odd.front();
    vector<int> pending{start}, path;
    while (!pending.empty()) {
        int v = pending.back();
        if (edges[v].empty()) {
            path.push_back(v);
            pending.pop_back();
        } else {
            int u = *edges[v].begin();
            edges[v].erase(edges[v].begin());
            edges[u].erase(edges[u].find(v));
            pending.push_back(u);
        }
    }
    if (path.size() != ends / 2 + 1) return {};
    reverse(path.begin(), path.end());
    return path;
}