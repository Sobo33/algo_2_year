#include "Paths.h"
#include <algorithm>

#include <stdexcept>

using namespace std;

Matrix emptyGraph(int n) {
    Matrix graph(n, vector<Distance>(n, INF));
    for (int v = 0; v < n; ++v) graph[v][v] = 0;
    return graph;
}

void addRoad(Matrix& graph, int a, int b, int weight) {
    graph.at(a).at(b) = min(graph.at(a).at(b), static_cast<Distance>(weight));
    graph.at(b).at(a) = graph[a][b];
}

SingleSource dijkstra(const Matrix& graph, int start) {
    int n = static_cast<int>(graph.size());
    if (start < 0 || start >= n) throw out_of_range("Invalid start vertex");
    for (const auto& row : graph) {
        for (Distance weight : row) {
            if (weight < 0) throw invalid_argument("Dijkstra requires nonnegative weights");
        }
    }
    SingleSource result{vector<Distance>(n, INF), vector<int>(n, -1)};
    vector<bool> used(n);
    result.distance[start] = 0;
    for (int step = 0; step < n; ++step) {
        int v = -1;
        for (int u = 0; u < n; ++u) {
            if (!used[u] && (v == -1 || result.distance[u] < result.distance[v])) v = u;
        }
        if (v == -1 || result.distance[v] == INF) break;
        used[v] = true;
        for (int u = 0; u < n; ++u) {
            if (graph[v][u] != INF && result.distance[v] + graph[v][u] < result.distance[u]) {
                result.distance[u] = result.distance[v] + graph[v][u];
                result.parent[u] = v;
            }
        }
    }
    return result;
}

vector<int> SingleSource::pathTo(int target) const {
    if (target < 0 || target >= static_cast<int>(distance.size()) || distance[target] == INF) return {};
    vector<int> path;
    for (int v = target; v != -1; v = parent[v]) path.push_back(v);
    reverse(path.begin(), path.end());
    return path;
}

AllPairs floydWarshall(const Matrix& graph) {
    int n = static_cast<int>(graph.size());
    AllPairs result{graph, vector<vector<int>>(n, vector<int>(n, -1))};
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j)
            if (graph[i][j] != INF) result.next[i][j] = j;

    for (int k = 0; k < n; ++k) {
        for (int i = 0; i < n; ++i) {
            if (result.distance[i][k] == INF) continue;
            for (int j = 0; j < n; ++j) {
                if (result.distance[k][j] == INF) continue;
                Distance via = max(-INF, result.distance[i][k] + result.distance[k][j]);
                if (via < result.distance[i][j]) {
                    result.distance[i][j] = via;
                    result.next[i][j] = result.next[i][k];
                }
            }
        }
    }
    return result;
}

vector<int> AllPairs::path(int from, int to) const {
    int n = static_cast<int>(distance.size());
    if (from < 0 || to < 0 || from >= n || to >= n || next[from][to] == -1) return {};
    for (int k = 0; k < n; ++k) {
        if (distance[from][k] != INF && distance[k][k] < 0 && distance[k][to] != INF)
            throw domain_error("Path affected by a negative cycle");
    }
    vector<int> route{from};
    while (from != to) {
        from = next[from][to];
        route.push_back(from);
    }
    return route;
}

vector<vector<int>> AllPairs::closure() const {
    int n = static_cast<int>(distance.size());
    vector<vector<int>> reachable(n, vector<int>(n));
    for (int i = 0; i < n; ++i)
        for (int j = 0; j < n; ++j) reachable[i][j] = distance[i][j] != INF;
    return reachable;
}