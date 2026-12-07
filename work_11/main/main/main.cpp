#include "Graph.h"
#include <iostream>

using namespace std;

void show(const char* label, const vector<int>& values) {
    cout << label;
    if (values.empty()) cout << " none";
    for (int v : values) cout << ' ' << v;
    cout << '\n';
}

int main() {
    int n, m;
    cout << "Vertices and edges: ";
    if (!(cin >> n >> m) || n < 0 || m < 0) { cout << "Invalid size\n"; return 1; }
    Graph graph(n);
    cout << "Enter each undirected edge as two vertices (numbered from 0):\n";
    for (int i = 0; i < m; ++i) {
        int a, b;
        if (!(cin >> a >> b) || !graph.addEdge(a, b)) { cout << "Invalid edge\n"; return 1; }
    }
    if (n == 0) { cout << "Empty graph\n"; return 0; }
    int a, b;
    cout << "Edge to remove (-1 -1 to skip): ";
    if (!(cin >> a >> b)) return 1;
    if (a != -1 || b != -1) cout << (graph.removeEdge(a, b) ? "Edge removed\n" : "Edge not found\n");
    graph.print();
    cout << "Start and destination: ";
    if (!(cin >> a >> b) || !graph.valid(a) || !graph.valid(b)) { cout << "Invalid vertex\n"; return 1; }
    show("DFS:", graph.dfs(a));
    show("DFS with stack:", graph.iterativeDfs(a));
    show("BFS:", graph.bfs(a));
    for (const auto& group : graph.components()) show("Component:", group);
    show("Shortest path:", graph.shortestPath(a, b));
    show("Euler trail:", graph.eulerPath());
}