#pragma once
#include <vector>

struct Node {
    int key;
    Node* left = nullptr;
    Node* right = nullptr;
};

class BinaryTree {
protected:
    Node* root;

public:
    explicit BinaryTree(Node* first = nullptr) : root(first) {}
    virtual ~BinaryTree();
    BinaryTree(const BinaryTree&) = delete;
    BinaryTree& operator=(const BinaryTree&) = delete;

    std::vector<int> preOrder() const;
    std::vector<int> inOrder() const;
    std::vector<int> postOrder() const;
    std::vector<int> levelOrder() const;
    long long maxLevelSum() const;
    int height() const;
    void print() const;
};
