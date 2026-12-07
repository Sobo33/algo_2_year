#pragma once
#include <vector>

class Graph {
    std::vector<std::vector<int>> neighbors;
    void visit(int vertex, std::vector<bool>& seen, std::vector<int>& order) const;
    std::vector<int> breadthFirst(int start, std::vector<int>& parent) const;

public:
    explicit Graph(int size);
    bool valid(int vertex) const;
    bool addEdge(int a, int b);
    bool removeEdge(int a, int b);
    void print() const;
    std::vector<int> dfs(int start) const;
    std::vector<int> iterativeDfs(int start) const;
    std::vector<int> bfs(int start) const;
    std::vector<std::vector<int>> components() const;
    std::vector<int> shortestPath(int from, int to) const;
    std::vector<int> eulerPath() const;
};