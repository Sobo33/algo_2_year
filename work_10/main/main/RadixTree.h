#pragma once
#include <string>
#include <vector>

struct RadixNode {
    std::string edge;
    bool wordEnd = false;
    std::vector<RadixNode> children;
};

class RadixTree {
    RadixNode root;

public:
    void insert(const std::string& word);
    bool search(const std::string& word) const;
    std::vector<std::string> withPrefix(const std::string& prefix) const;
    void print() const;
};